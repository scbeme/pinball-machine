#!/usr/bin/env python3
"""Deploy-time checks, status derivation and site assembly for the pinball dashboard.

Run by .github/workflows/pages.yml on every deploy; no dependencies.
  python3 dashboard/scan.py --root . --site _site --sha <commit>

1. Checks: lowercase names (README.md excepted), no spaces, every path in data.json exists,
   no device ID matches two folders. Any error exits 1, so the deploy stops and the live site stays.
2. Derives status from the repository contents (rules in dashboard.md terms):
   item absent = not_started; file carrying a "Status: In Progress" line (md: **Status:** In Progress after the title;
   svg: <!-- Status: In Progress --> in the first lines) = in_progress; present = complete; na stays na.
   File names are static: a draft_ or interim_ prefix is an error.
   A document section holding a "Not assigned" subheading = in_progress.
   A "no_baseline" directory rule (Firmware code) ignores README.md and files with "baseline" in
   the name: a folder holding only open-source baseline references is in_progress, not complete.
   Revision headers: every design .md under system/ and devices/, and every .md directly in .github/, carries a first-occurrence line
   "**Revision:** yyyymmdd-##". With --base <ref> (pull requests) an edited document must raise its ID
   above the base copy, unless the PR carries the label admin-no-bump (--labels) or the change is a pure
   rename (100 % similarity). Legacy test cards without a header are exempt only while unchanged.
3. Assembles the site: dashboard app, the .md/.svg/.png files under system/ and devices/, status.json.
   CAD, print and other files are never published.
"""
import argparse, json, os, re, shutil, subprocess, sys, datetime

PUBLISH = (".md", ".svg", ".png")
TEXT = (".js", ".html", ".json")
SKIP_DIRS = {".git", "_site", "node_modules"}

# Deliverable name -> (kind, name) inside a device (or common_components) folder.
DEVICE_RULES = {
    "Functions, constraints, parameters": ("file", "README.md"),
    "3D CAD model": ("dir", "cad"),
    "3D print files": ("dir", "print"),
    "Fabrication drawings": ("dir", "drawings"),
    "Assembly drawing": ("dir", "drawings"),
    "Schematic": ("file", "schematic.svg"),
    "Schematic (Hall channel)": ("file", "schematic.svg"),
    "Board layout": ("glob", r"(?:board_layout|dc-\d+_[a-z0-9_-]*perf_bd)"),
    "Control logic": ("file", "control_logic.md"),
    "Control logic (per-group rule sets)": ("file", "control_logic.md"),
    "Tests + results table": ("dir", "tests"),
}
# Shared deliverable (data.json "shared" key) -> (folder, rule). "section" = a heading inside a document.
SHARED_RULES = {
    "sw-schematic": ("system/system_common_components", ("file", "schematic.svg")),
    "led-schematic": ("devices/lights/common_components", ("file", "schematic.svg")),
    "hall-schematic": ("devices/drop_targets/common_components", ("file", "hall_board_schematic.svg")),
    "led-cad-recessed": ("devices/lights/common_components", ("dir", "cad")),
    "led-print-recessed": ("devices/lights/common_components", ("dir", "print")),
    "display-audio-map": ("system", ("section", "software_master.md", "Display and audio map")),
    "pwr-shelf": ("devices/controllers_power/common_components", ("dir", "drawings")),
    "pwr-schematic": ("devices/controllers_power/common_components", ("file", "schematic.svg")),
    "pwr-budget": ("system", ("section", "electrical_master.md", "Power budget")),
    "pwr-iomap": ("system", ("section", "electrical_master.md", "I/O map")),
    "pwr-timing": ("system", ("file", "control_timing_table.md")),
}
# System-row deliverable -> rule. "section" = a heading inside a document. None = no rule yet (Not Started).
SYSTEM_ITEMS = {
    "Description (bullet list)": ("section", "system/machine_master.md", "System overview"),
    "Functions, constraints, parameters": ("section", "system/machine_master.md", "Requirements"),
    "Architecture block diagram": ("file", "system/drawings/system_architecture.svg"),
    "UI functional diagram": ("file", "system/drawings/ui_functional_diagram.svg"),
    "UI game timeline": ("file", "system/drawings/ui_game_timeline.svg"),
    "Game rules": ("section", "system/machine_master.md", "Game rules"),
    "Playfield layout with IDs": ("file", "system/drawings/device_registry.svg"),
    "Device registry table": ("section", "system/machine_master.md", "Device Register"),
    "Block diagram": ("file", "system/drawings/electrical_block_diagram.svg"),
    "Schematic": ("file", "system/drawings/system_electrical_schematic.svg"),
    "I/O map": ("section", "system/electrical_master.md", "I/O map"),
    "Cable + harness layout": ("file", "system/interface_harness_list.md"),
    "State machine diagram": ("file", "system/drawings/state_machine_diagram.svg"),
    "Firmware code": ("dir", "system/software", "no_baseline"),
    "Test firmware code": ("dir", "system/test_firmware", "no_baseline"),
    "Drawings": None,
    "Tests + results table": ("dir", "system/tests"),
}
DEVICE_ITEMS_OK = {"readme.md", "schematic.svg", "control_logic.md", "cad", "print", "drawings", "tests",
                   "hall_board_schematic.svg", "bench_stlink_wiring.svg", "bench_usb_power.svg", "bluepill_actual.png"}
DEVICE_ITEMS_RE = re.compile(r"board_layout.*|dc-\d+_[a-z0-9_-]*perf_bd(?:_photo[a-z0-9_-]*)?\..+")
STATUS_MD = re.compile(r"^\*\*Status:\*\*\s*In Progress", re.M | re.I)
STATUS_SVG = re.compile(r"<!--\s*Status:\s*In Progress\s*-->", re.I)

def href_for(path, kind, section=None):
    """Dashboard route for a derived item: .md and .svg open in the dashboard viewer; folders and others link to GitHub."""
    if not path or kind == "dir":
        return None
    if path.endswith(".md"):
        return f"#{path}::{slug(section) if section else ''}"
    return f"#{path}::" if path.endswith(".svg") else None


slug = lambda t: re.sub(r" ", "-", re.sub(r"[^\w\s-]", "", t.lower().strip()))

# Pre-migration test cards without a Revision header (github_workflow section 10). Exempt while unchanged;
# a PR that edits one must add the header.
LEGACY_NO_HEADER = {
    "devices/drop_targets/common_components/tests/test_k84_overextension.md",
    "devices/drop_targets/common_components/tests/test_single_blade_hall_sensor.md",
    "devices/drop_targets/common_components/tests/test_us5781_hall_effect_detect_distance.md",
    "devices/drop_targets/dc-06_drop_target_single/tests/test_drop_target_solenoid_voltage.md",
    "devices/drop_targets/dc-07_drop_target_bank_inline/tests/test_drop_target_single_blade_solenoid.md",
    "devices/drop_targets/dc-07_drop_target_bank_inline/tests/test_hall_4x4_magnet_detect.md",
    "system/system_common_components/tests/test_1173n21_modulus.md",
    "system/system_common_components/tests/test_1173n223_resilience.md",
    "system/system_common_components/tests/test_jf1039b_plunger_spring.md",
    "system/system_common_components/tests/test_rubber_band_single_strand.md",
    "system/system_common_components/tests/test_solenoid_heating.md",
}
REV_RE = re.compile(r"^\*\*Revision:\*\* (\d{8})-(\d{2,})", re.M)


def rev_of(text):
    m = REV_RE.search(text)
    return (m.group(1), int(m.group(2))) if m else None


def git(root, *args):
    r = subprocess.run(["git", "-C", root, *args], capture_output=True, text=True)
    return r.returncode, r.stdout


def check_revisions(R, root, base, labels, errors):
    design = sorted(f for f in R.files if f.endswith(".md") and (f.startswith(("system/", "devices/")) or (f.startswith(".github/") and f.count("/") == 1)))
    changed = {}  # path -> (status, old path)
    if base:
        rc, out = git(root, "diff", "--name-status", "-M", base + "...HEAD", "--", "system", "devices", ".github")
        if rc != 0:
            errors.append(f"revision check: cannot diff against {base}")
        for line in out.splitlines():
            parts = line.split("\t")
            st = parts[0]
            if st.startswith("R"):
                changed[parts[2]] = ("R100" if st == "R100" else "R", parts[1])
            elif st in ("A", "M"):
                changed[parts[1]] = (st, parts[1])
    for f in design:
        text = open(os.path.join(root, f), encoding="utf-8").read()
        cur = rev_of(text)
        edited = f in changed and changed[f][0] != "R100"
        if cur is None:
            if f in LEGACY_NO_HEADER and not edited:
                continue
            errors.append(f"missing '**Revision:** yyyymmdd-##' header: {f}")
            continue
        if not edited or "admin-no-bump" in labels or changed[f][0] == "A":
            continue
        rc, old = git(root, "show", f"{base}:{changed[f][1]}")
        prev = rev_of(old) if rc == 0 else None
        if prev and not (cur[0], cur[1]) > prev:
            errors.append(f"revision not raised ({prev[0]}-{prev[1]:02d} -> {cur[0]}-{cur[1]:02d}); edited document needs a higher ID, or label the PR admin-no-bump: {f}")


class Repo:
    def __init__(self, root):
        self.root = root
        self.files = set()
        for d, dirs, fs in os.walk(root):
            dirs[:] = [x for x in dirs if x not in SKIP_DIRS]
            for f in fs:
                self.files.add(os.path.relpath(os.path.join(d, f), root).replace(os.sep, "/"))
        self.dirs = {os.path.dirname(f) for f in self.files}
        for d in list(self.dirs):
            while "/" in d:
                d = d.rsplit("/", 1)[0]
                self.dirs.add(d)

    def draft(self, path):
        """True when the file carries a Status: In Progress line (md: first 15 lines; svg: first 800 characters)."""
        if path not in self.files or not path.endswith((".md", ".svg")):
            return False
        with open(os.path.join(self.root, path), encoding="utf-8", errors="replace") as fh:
            head = fh.read(800) if path.endswith(".svg") else "".join(fh.readline() for _ in range(15))
        return bool((STATUS_SVG if path.endswith(".svg") else STATUS_MD).search(head))

    def headings(self, path):
        with open(os.path.join(self.root, path), encoding="utf-8") as fh:
            return {slug(m.group(2)) for l in fh if (m := re.match(r"^(#{1,6})\s+(.*)", l))}

    def section_open(self, path, title):
        """True when the section headed `title` holds a "Not assigned" subheading."""
        level = None  # heading level of the section, once found
        with open(os.path.join(self.root, path), encoding="utf-8") as fh:
            for l in fh:
                m = re.match(r"^(#{1,6})\s+(.*)", l)
                if not m:
                    continue
                n, s = len(m.group(1)), slug(m.group(2))
                if level is None:
                    level = n if s == slug(title) else None
                elif n <= level:
                    return False
                elif s == "not-assigned":
                    return True
        return False

    def children(self, d):
        return sorted({f[len(d) + 1:].split("/")[0] for f in self.files if f.startswith(d + "/")})

    def derive(self, base, rule):
        """Return (status, path, kind) for one expected item under base."""
        kind = rule[0]
        if kind == "file":
            p = f"{base}/{rule[1]}"
            return ("not_started", None, "file") if p not in self.files else ("in_progress" if self.draft(p) else "complete", p, "file")
        if kind == "glob":
            hit = sorted(f for f in self.files if re.fullmatch(rf"{re.escape(base)}/{rule[1]}\.[^/]+", f))
            return ("not_started", None, "file") if not hit else ("in_progress" if self.draft(hit[0]) else "complete", hit[0], "file")
        if kind == "dir":
            pre = f"{base}/{rule[1]}/"
            inside = [f for f in self.files if f.startswith(pre)]
            skip = len(rule) > 2 and rule[2] == "no_baseline"
            isb = lambda f: os.path.basename(f) == "README.md" or "baseline" in os.path.basename(f)
            real = [f for f in inside if not self.draft(f) and not (skip and isb(f))]
            return ("complete", pre[:-1], "dir") if real else ("in_progress", pre[:-1], "dir") if inside else ("not_started", None, "dir")
        if kind == "section":  # a heading inside a document
            p = f"{base}/{rule[1]}"
            if p in self.files and slug(rule[2]) in self.headings(p):
                return ("in_progress" if self.section_open(p, rule[2]) else "complete", p, "section")
            return ("not_started", None, "section")
        raise ValueError(rule)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=".")
    ap.add_argument("--site", help="assemble the site here")
    ap.add_argument("--sha", default="local")
    ap.add_argument("--base", help="base ref for the revision-bump check (pull requests)")
    ap.add_argument("--labels", default="", help="comma-separated PR labels")
    a = ap.parse_args()

    R = Repo(a.root)
    D = json.load(open(os.path.join(a.root, "dashboard/data.json"), encoding="utf-8"))
    errors, warns = [], []

    # 1. Name checks
    for f in sorted(R.files):
        if f != f.lower() and os.path.basename(f) not in ("README.md", "CLAUDE.md"):
            errors.append(f"uppercase in path (only README.md and CLAUDE.md may have capitals): {f}")
        if " " in f:
            errors.append(f"space in path: {f}")
    for f in sorted(R.files):
        if os.path.basename(f).startswith(("draft_", "interim_")):
            errors.append(f"status prefix in file name (names are static; put 'Status: In Progress' inside the file): {f}")
    for d in sorted(R.dirs):
        if d != d.lower():
            errors.append(f"uppercase in folder: {d}")

    # 1b. Revision headers
    check_revisions(R, a.root, a.base, {x.strip() for x in a.labels.split(",") if x.strip()}, errors)

    # 2. Locate folders
    folders, common = {}, {}
    sysc = "system/system_common_components"
    for g in D["groups"]:
        gdir = f"devices/{g['slug'].replace('-', '_')}"
        kids = [c for c in R.children(gdir)] if gdir in R.dirs else []
        for dv in g["devices"]:
            key = f"{g['slug']}/{dv['id']}"
            if dv.get("family"):
                p = f"{gdir}/common_components"
                folders[key] = p if p in R.dirs else None
                continue
            hits = [c for c in kids if c.startswith(dv["id"].lower() + "_") and f"{gdir}/{c}" in R.dirs]
            if len(hits) > 1:
                errors.append(f"{dv['id']} matches more than one folder: {hits}")
            folders[key] = f"{gdir}/{hits[0]}" if hits else None
        known = {dv["id"].lower() for dv in g["devices"]}
        for c in kids:
            if c != "common_components" and not any(c.startswith(i + "_") for i in known):
                warns.append(f"folder not matched to a device in data.json: {gdir}/{c}")
    folders["system"] = sysc if sysc in R.dirs else None

    # unrecognised items inside device folders
    for key, p in folders.items():
        if p and key != "system":
            for c in R.children(p):
                lc = c.lower()
                if lc not in DEVICE_ITEMS_OK and not DEVICE_ITEMS_RE.fullmatch(lc):
                    warns.append(f"unrecognised item in device folder: {p}/{c}")

    # 3. Derive status
    items, shared = {}, {}

    def put(key, it, st, path, kind):
        items[key] = {"status": st, "path": path, "kind": kind, "href": None}

    for ref, (base, rule) in SHARED_RULES.items():
        if ref in D["shared"]:
            st, p, k = R.derive(base, rule)
            shared[ref] = {"status": st, "path": p, "kind": k, "href": None}
    for ref in D["shared"]:
        if ref not in SHARED_RULES:
            warns.append(f"shared item has no rule: {ref}")

    for col, lst in D["system"]["cells"].items():
        for it in lst:
            key = f"system|{col}|{it['name']}"
            if it.get("status") == "na":
                items[key] = {"status": "na", "path": None, "kind": None, "href": None}
                continue
            if it["name"] not in SYSTEM_ITEMS:
                warns.append(f"no rule for system item (shown Not Started): {key}")
            rule = SYSTEM_ITEMS.get(it["name"])
            if not rule:
                items[key] = {"status": "not_started", "path": None, "kind": None, "href": None}
                continue
            if rule[0] == "section":
                base, name = rule[1].rsplit("/", 1)
                st, p, k = R.derive(base, ("section", name, rule[2]))
                sec = rule[2]
            elif rule[0] == "dir":
                base, name = rule[1].rsplit("/", 1)
                st, p, k = R.derive(base, ("dir", name) + tuple(rule[2:]))
                sec = None
            else:
                base, name = rule[1].rsplit("/", 1)
                st, p, k = R.derive(base, ("file", name))
                sec = None
            items[key] = {"status": st, "path": p, "kind": k, "href": href_for(p, k, sec)}

    def device_items(key, base, cells):
        for col, lst in cells.items():
            for it in lst:
                k2 = f"{key}|{col}|{it['name'] if 'name' in it else it['ref']}"
                if "ref" in it:
                    continue  # resolved through the shared table
                if it.get("status") == "na":
                    items[k2] = {"status": "na", "path": None, "kind": None, "href": None}
                    continue
                rule = DEVICE_RULES.get(it["name"])
                if not rule:
                    items[k2] = {"status": "not_started", "path": None, "kind": None, "href": None}
                    continue
                if base is None:
                    items[k2] = {"status": "not_started", "path": None, "kind": rule[0], "href": None}
                    continue
                st, p, kd = R.derive(base, rule)
                put(k2, it, st, p, kd)

    if "family" in D["system"]:
        device_items("system-common", folders["system"], D["system"]["family"]["cells"])
    for g in D["groups"]:
        for dv in g["devices"]:
            device_items(f"{g['slug']}/{dv['id']}", folders[f"{g['slug']}/{dv['id']}"], dv["cells"])

    # 4. Link check: every path or hash link written in data.json must exist
    def walk(o):
        if isinstance(o, dict):
            if o.get("path") and o["path"] not in R.files and o["path"] not in R.dirs:
                errors.append(f"broken path in data.json: {o['path']}")
            h = o.get("href", "")
            if h.startswith("#") and "::" in h and h[1:].split("::")[0] not in R.files:
                errors.append(f"broken link in data.json: {h}")
            for v in o.values():
                walk(v)
        elif isinstance(o, list):
            for v in o:
                walk(v)
    walk(D)

    # 4b. Relative links and images inside published .md files must resolve
    for f in sorted(R.files):
        if (f.split("/")[0] in ("system", "devices") or (f.startswith(".github/") and f.count("/") == 1)) and f.endswith(".md"):
            text = open(os.path.join(a.root, f), encoding="utf-8").read()
            for m in re.finditer(r"!?\[[^\]]*\]\(([^)\s]+)\)", text):
                u = m.group(1).split("#")[0]
                if not u or re.match(r"^(https?:|data:|mailto:)", u):
                    continue
                parts = []
                for seg in (os.path.dirname(f) + "/" + u).split("/"):
                    if seg == "..":
                        parts and parts.pop()
                    elif seg and seg != ".":
                        parts.append(seg)
                t = "/".join(parts)
                if t not in R.files and t not in R.dirs:
                    errors.append(f"broken link in {f}: {u}")

    for w in warns:
        print("WARN:", w)
    for e in sorted(set(errors)):
        print("ERROR:", e)
    if errors:
        print(f"{len(set(errors))} error(s); deploy stopped.")
        sys.exit(1)

    # 5. Assemble site
    if a.site:
        build = a.sha[:7]
        updated = f"{datetime.datetime.now(datetime.timezone.utc):%Y-%m-%d} (build {build})"
        if os.path.exists(a.site):
            shutil.rmtree(a.site)
        os.makedirs(a.site)
        src = os.path.join(a.root, "dashboard")
        for f in os.listdir(src):
            if f == "scan.py":
                continue
            dst = os.path.join(a.site, f)
            if f.endswith(TEXT):
                t = open(os.path.join(src, f), encoding="utf-8").read().replace("__BUILD__", build).replace("__UPDATED__", updated)
                open(dst, "w", encoding="utf-8").write(t)
            else:
                shutil.copy(os.path.join(src, f), dst)
        n = 0
        for f in sorted(R.files):
            if f.split("/")[0] in ("system", "devices") and f.endswith(PUBLISH):
                os.makedirs(os.path.join(a.site, os.path.dirname(f)), exist_ok=True)
                shutil.copy(os.path.join(a.root, f), os.path.join(a.site, f))
                n += 1
        json.dump({"build": build, "updated": updated, "folders": folders, "items": items, "shared": shared,
                   "drafts": sorted(f for f in R.files if R.draft(f))},
                  open(os.path.join(a.site, "status.json"), "w"), indent=1)
        print(f"site assembled: {n} published documents, {len(items)} derived items, build {build}")
    print(f"checks passed ({len(warns)} warning(s))")


if __name__ == "__main__":
    main()
