#!/usr/bin/env python3
"""
File:       test_solenoid_current_host.py
Revision:   20261218-01        Date: 2026-12-18
Supersedes: none (new file)
Test:       Solenoid current test (JF-1039B bench rig)
            (card: system/system_common_components/tests/test_solenoid_current.md,
            rev 20261218-01)
Firmware:   system/test_firmware/test_solenoid_current_main.c (rev 20261218-01)
Needs:      Python 3, pyserial, openpyxl (card build order step 0)

PURPOSE
  Host side of the solenoid current test. Claude Code shows the tester's
  prompts and calls this script for each step. The script:
    - handles the USB serial port (one command line at a time, waits for the
      reply, sends nothing while an output runs and it waits for DONE),
    - saves every command and reply with a timestamp to the session log,
    - writes the tester's answers into a COPY of test_data_log.xlsx in the
      session folder. The original workbook is never written.
  Opening and closing the port does not reset the board or clear settings
  (card, Rules: CDC port), so each call opens and closes the port.

COMMANDS (all but ports need --session DIR, the folder for the log and the
workbook copy, given before the command:  host.py --session DIR run ...)
  ports                                   list serial ports
  send  --port P "<line>" ...             send lines, print replies
  run   --port P --preset NAME [--step N] [--low N]
                                          send the run-map settings for NAME,
                                          then its command; wait for DONE
  run   --port P --set name=value ... --cmd "fire"|"read fire"|"read hold"
                                          same, with explicit settings
  workbook-init                           copy the original workbook
  record-fire-shot  --fire-step N --fire-ms N --supply-v V --seated yes|no [--note T]
  record-hold-trial --hold-step N --hold-ms N --supply-v V --held yes|no [--note T]
  record-run --tab 1|2|3 --run 1|2|3 [values ...]   (settings from the last RUN line)
  record-setup --field LABEL --value TEXT   Setup tab: value beside the label
                                          (e.g. "Plunger start gap", "Date")

PRESETS (card, Test procedure, Run map; all runs count 1, refire_ms 1000)
  fire-search   --step N   coils 1, fire_step N, fire_ms 30, hold_ms 0      fire
  hold-search   --step N   coils 1, fire_step 32, fire_ms 30, hold_ms 5000,
                           hold_step N                                       fire
  c1-min-hold   --step N   as hold-search, hold_step N, hold_ms 60000        fire
  c1-nominal-hold          as hold-search, hold_step 3, hold_ms 60000        fire
  c1-full                  coils 1, fire_step 32, read_ms 2000               read fire
  c2-low / c3-low --low N  coils 2 / 3, fire_step N, read_ms 2000            read fire
  c2-mid / c3-mid --low N  as low, fire_step = (N + 32) / 2 rounded up       read fire
  c2-full / c3-full        coils 2 / 3, fire_step 32, read_ms 2000           read fire
  Settings a run-map row does not state are not sent (they keep the board's
  current value; the RUN line records every value).
"""
import argparse, datetime, math, os, re, shutil, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
ORIGINAL_WORKBOOK = os.path.normpath(os.path.join(
    HERE, "..", "system_common_components", "tests", "test_data_log.xlsx"))
WORKBOOK_COPY_NAME = "test_data_log_session_copy.xlsx"
LOG_NAME = "serial_log.txt"

BAUD = 115200           # ignored by USB CDC; any value works
REPLY_TIMEOUT_S = 3.0   # set / show / ver
RUN_MARGIN_S = 5.0      # added to the computed run time before giving up

TERMINAL = ("OK", "ERR", "DONE", "STOPPED")
SETTING_NAMES = ("coils", "fire_step", "fire_ms", "hold_step", "hold_ms",
                 "read_ms", "count", "refire_ms")

ALL_RUNS = [("count", 1), ("refire_ms", 1000)]

def preset_settings(name, step, low):
    def need(v, what):
        if v is None:
            raise SystemExit("preset %s needs %s" % (name, what))
        return v
    if name == "fire-search":
        return [("coils", 1), ("fire_step", need(step, "--step")), ("fire_ms", 30), ("hold_ms", 0)], "fire"
    hold_base = [("coils", 1), ("fire_step", 32), ("fire_ms", 30)]
    if name == "hold-search":
        return hold_base + [("hold_ms", 5000), ("hold_step", need(step, "--step"))], "fire"
    if name == "c1-min-hold":
        return hold_base + [("hold_ms", 60000), ("hold_step", need(step, "--step"))], "fire"
    if name == "c1-nominal-hold":
        return hold_base + [("hold_ms", 60000), ("hold_step", 3)], "fire"
    if name == "c1-full":
        return [("coils", 1), ("fire_step", 32), ("read_ms", 2000)], "read fire"
    m = re.fullmatch(r"c([23])-(low|mid|full)", name)
    if m:
        coils, level = int(m.group(1)), m.group(2)
        if level == "full":
            fs = 32
        else:
            lo = need(low, "--low")
            fs = lo if level == "low" else math.ceil((lo + 32) / 2)
        return [("coils", coils), ("fire_step", fs), ("read_ms", 2000)], "read fire"
    raise SystemExit("unknown preset " + name)

# ---------------------------------------------------------------- log ------
class Log:
    def __init__(self, session):
        os.makedirs(session, exist_ok=True)
        self.path = os.path.join(session, LOG_NAME)

    def write(self, tag, text):
        ts = datetime.datetime.now().isoformat(timespec="milliseconds")
        with open(self.path, "a", encoding="utf-8") as f:
            f.write("%s %s %s\n" % (ts, tag, text))

    def last_run_line(self):
        if not os.path.exists(self.path):
            return None
        last = None
        with open(self.path, encoding="utf-8") as f:
            for ln in f:
                parts = ln.rstrip("\n").split(" ", 2)
                if len(parts) == 3 and parts[1] == "<" and parts[2].startswith("RUN "):
                    last = parts[2]
        return last

def parse_run_line(line):
    return dict(re.findall(r"(\w+)=(\w+)", line))

# ------------------------------------------------------------- serial ------
class Port:
    def __init__(self, device, log):
        import serial  # pyserial
        self.log = log
        self.ser = serial.Serial(device, BAUD, timeout=0.05)
        self.buf = b""
        self._pending = []
        log.write("#", "open " + device)
        # Replies left from an earlier session (printed while the port was
        # closed) are logged as stale and not taken as answers.
        end = time.monotonic() + 0.3
        while time.monotonic() < end:
            for ln in self._lines():
                log.write("<stale", ln)

    def close(self):
        try:
            self.ser.close()
        except OSError:
            pass
        self.log.write("#", "close")

    def _lines(self):
        data = self.ser.read(256)
        if data:
            self.buf += data
        out = []
        while b"\n" in self.buf:
            ln, self.buf = self.buf.split(b"\n", 1)
            out.append(ln.decode("ascii", "replace").rstrip("\r"))
        return out

    def readline(self, deadline):
        while time.monotonic() < deadline:
            for ln in self._lines():
                self._pending.append(ln)
            if self._pending:
                ln = self._pending.pop(0)
                self.log.write("<", ln)
                return ln
        return None

    def command(self, line, timeout=REPLY_TIMEOUT_S):
        """Send one line; return all reply lines up to the terminal reply.
        For fire / read the terminal reply is DONE or STOPPED (after RUN)."""
        self.log.write(">", line)
        self.ser.write((line + "\n").encode("ascii"))
        replies = []
        deadline = time.monotonic() + timeout
        while True:
            ln = self.readline(deadline)
            if ln is None:
                self.log.write("#", "timeout waiting for reply to: " + line)
                raise TimeoutError("no reply to %r" % line)
            replies.append(ln)
            if ln.startswith("RUN "):
                # Output started. Wait for DONE / STOPPED, sending nothing.
                v = parse_run_line(ln)
                deadline = time.monotonic() + run_time_s(line, v) + RUN_MARGIN_S
                continue
            if ln.split(" ", 1)[0] in TERMINAL:
                return replies

def run_time_s(cmd, v):
    g = lambda k: int(v.get(k, "0")) if v.get(k, "unset").isdigit() else 0
    if cmd == "fire":
        return g("count") * (g("fire_ms") + g("hold_ms") + g("refire_ms")) / 1000.0
    return (g("read_ms") + g("refire_ms")) / 1000.0

# ----------------------------------------------------------- workbook ------
def workbook_copy_path(session):
    p = os.path.abspath(os.path.join(session, WORKBOOK_COPY_NAME))
    if os.path.exists(ORIGINAL_WORKBOOK) and os.path.exists(p) and os.path.samefile(p, ORIGINAL_WORKBOOK):
        raise SystemExit("refusing: the copy path is the original workbook")
    if os.path.normcase(os.path.realpath(p)) == os.path.normcase(os.path.realpath(ORIGINAL_WORKBOOK)):
        raise SystemExit("refusing: the copy path is the original workbook")
    return p

def workbook_init(session, log):
    dst = workbook_copy_path(session)
    if os.path.exists(dst):
        print("copy exists, kept: " + dst)
        return dst
    os.makedirs(session, exist_ok=True)
    shutil.copy2(ORIGINAL_WORKBOOK, dst)
    log.write("#", "workbook copy " + dst)
    print("copied to " + dst)
    return dst

def open_copy(session):
    import openpyxl
    p = workbook_copy_path(session)
    if not os.path.exists(p):
        raise SystemExit("no workbook copy; run workbook-init first")
    return openpyxl.load_workbook(p), p

TAB = {1: "1 Solenoid (Flipper)", 2: "2 Solenoids", 3: "3 Solenoids"}

def header_cols(ws, row):
    return {str(c.value).strip(): c.column for c in ws[row] if c.value is not None}

def col(cols, *names):
    for n in names:
        for h, c in cols.items():
            if h.lower().startswith(n.lower()):
                return c
    raise SystemExit("column not found: " + "/".join(names))

def next_free_row(ws, first, last, key_col):
    for r in range(first, last + 1):
        if ws.cell(r, key_col).value in (None, ""):
            return r
    raise SystemExit("table full (rows %d-%d)" % (first, last))

def yes_no(s):
    s = s.strip().lower()
    if s in ("yes", "y", "seated", "held"):
        return "Yes"
    if s in ("no", "n", "not seated", "dropped"):
        return "No"
    raise SystemExit("expected yes or no, got " + s)

def save(wb, p, log, what):
    wb.save(p)
    log.write("#", "workbook " + what)
    print("written: " + what)

def record_fire_shot(a, log):
    wb, p = open_copy(a.session)
    ws = wb[TAB[1]]
    hc = header_cols(ws, 16)
    r = next_free_row(ws, 17, 76, col(hc, "fire_step"))
    ws.cell(r, col(hc, "fire_step")).value = a.fire_step
    ws.cell(r, col(hc, "fire_ms")).value = a.fire_ms
    ws.cell(r, col(hc, "Supply V")).value = a.supply_v
    ws.cell(r, col(hc, "Seated")).value = yes_no(a.seated)
    if a.note:
        ws.cell(r, col(hc, "Notes")).value = a.note
    save(wb, p, log, "%s fire search row %d" % (TAB[1], r))

def record_hold_trial(a, log):
    wb, p = open_copy(a.session)
    ws = wb[TAB[1]]
    hc = header_cols(ws, 82)
    r = next_free_row(ws, 83, 98, col(hc, "hold_step"))
    ws.cell(r, col(hc, "hold_step")).value = a.hold_step
    ws.cell(r, col(hc, "hold_ms")).value = a.hold_ms
    ws.cell(r, col(hc, "Supply V")).value = a.supply_v
    ws.cell(r, col(hc, "Held")).value = yes_no(a.held)
    if a.note:
        ws.cell(r, col(hc, "Notes")).value = a.note
    save(wb, p, log, "%s hold search row %d" % (TAB[1], r))

def record_run(a, log):
    wb, p = open_copy(a.session)
    ws = wb[TAB[a.tab]]
    hc = header_cols(ws, 4)
    r = 4 + a.run
    run_line = a.run_line or log.last_run_line()
    if not run_line:
        raise SystemExit("no RUN line in the log; give --run-line")
    v = parse_run_line(run_line)
    num = lambda k: int(v[k]) if v.get(k, "unset").isdigit() else None
    for name in ("fire_step", "fire_ms", "hold_step", "hold_ms", "read_ms", "count", "refire_ms"):
        ws.cell(r, col(hc, name)).value = num(name)
    # Card: "PWM step" = hold_step on hold rows, otherwise fire_step;
    # "Duty %" = step / 16 or step / 32 to match.
    hold_row = (a.tab == 1 and a.run in (1, 2))
    step = num("hold_step") if hold_row else num("fire_step")
    if step is not None:
        ws.cell(r, col(hc, "PWM step")).value = step
        # Half rounds up, as Excel ROUND in the workbook's search tables
        ws.cell(r, col(hc, "Duty")).value = math.floor(step * 100 / (16 if hold_row else 32) + 0.5)
    fields = [("supply_v", "Supply V"), ("current_start", "Current @ start"),
              ("current_60s", "Current @ 60"), ("held", "Held full"),
              ("heat", "Heat check"), ("total_a", "Total current"),
              ("per_a", "Per-solenoid"), ("note", "Notes")]
    for attr, head in fields:
        val = getattr(a, attr)
        if val is None:
            continue
        if attr == "held":
            val = yes_no(val)
        ws.cell(r, col(hc, head)).value = val
    save(wb, p, log, "%s row %d (run %d)" % (TAB[a.tab], r, a.run))

def record_setup(a, log):
    wb, p = open_copy(a.session)
    ws = wb["Setup"]
    for r in range(1, ws.max_row + 1):
        label = ws.cell(r, 1).value
        if isinstance(label, str) and label.lower().startswith(a.field.lower()):
            val = a.value
            try:
                val = float(val) if "." in val else int(val)
            except ValueError:
                pass
            ws.cell(r, 2).value = val
            save(wb, p, log, "Setup %s = %s" % (label, a.value))
            return
    raise SystemExit("Setup label not found: " + a.field)

# --------------------------------------------------------------- main ------
def cmd_ports():
    from serial.tools import list_ports
    for p in list_ports.comports():
        tag = ""
        if p.vid == 0x0483 and p.pid == 0x5740:
            tag = "  <- test_solenoid_current firmware (USB 0483:5740)"
        print("%s  %s%s" % (p.device, p.description, tag))

def cmd_send(a, log):
    port = Port(a.port, log)
    try:
        for line in a.lines:
            for ln in port.command(line):
                print(ln)
    finally:
        port.close()

def cmd_run(a, log):
    if a.preset:
        settings, command = preset_settings(a.preset, a.step, a.low)
        settings = settings + ALL_RUNS
    else:
        if not a.cmd:
            raise SystemExit("give --preset or --cmd")
        settings, command = [], a.cmd
        for s in a.set or []:
            k, _, val = s.partition("=")
            if k not in SETTING_NAMES or not val.isdigit():
                raise SystemExit("bad --set " + s)
            settings.append((k, int(val)))
    port = Port(a.port, log)
    try:
        for k, val in settings:
            rep = port.command("set %s %d" % (k, val))
            if rep[-1] != "OK":
                print("\n".join(rep))
                raise SystemExit("setting refused; run not started")
        rep = port.command(command)
        print("\n".join(rep))
        return 0 if rep[-1] == "DONE" else 1
    finally:
        port.close()

def main():
    ap = argparse.ArgumentParser(description=__doc__.split("PURPOSE")[0])
    ap.add_argument("--session", required=False, help="session folder (log, workbook copy)")
    sub = ap.add_subparsers(dest="what", required=True)
    sub.add_parser("ports")
    s = sub.add_parser("send"); s.add_argument("--port", required=True); s.add_argument("lines", nargs="+")
    s = sub.add_parser("run"); s.add_argument("--port", required=True)
    s.add_argument("--preset"); s.add_argument("--step", type=int); s.add_argument("--low", type=int)
    s.add_argument("--set", action="append"); s.add_argument("--cmd")
    sub.add_parser("workbook-init")
    s = sub.add_parser("record-fire-shot")
    s.add_argument("--fire-step", type=int, required=True); s.add_argument("--fire-ms", type=int, required=True)
    s.add_argument("--supply-v", type=float, required=True); s.add_argument("--seated", required=True)
    s.add_argument("--note")
    s = sub.add_parser("record-hold-trial")
    s.add_argument("--hold-step", type=int, required=True); s.add_argument("--hold-ms", type=int, required=True)
    s.add_argument("--supply-v", type=float, required=True); s.add_argument("--held", required=True)
    s.add_argument("--note")
    s = sub.add_parser("record-run")
    s.add_argument("--tab", type=int, choices=(1, 2, 3), required=True)
    s.add_argument("--run", type=int, choices=(1, 2, 3), required=True)
    s.add_argument("--run-line", help="RUN line to take settings from (default: last in log)")
    for opt in ("--supply-v", "--current-start", "--current-60s", "--total-a", "--per-a"):
        s.add_argument(opt, type=float)
    s.add_argument("--held"); s.add_argument("--heat"); s.add_argument("--note")
    s = sub.add_parser("record-setup")
    s.add_argument("--field", required=True); s.add_argument("--value", required=True)
    a = ap.parse_args()

    if a.what == "ports":
        cmd_ports(); return 0
    if not a.session:
        ap.error("--session is required for " + a.what)
    log = Log(a.session)
    if a.what in ("send", "run"):
        import serial
        try:
            if a.what == "send":
                cmd_send(a, log); return 0
            return cmd_run(a, log)
        except (serial.SerialException, OSError) as e:
            # RESET, the supply switch or a USB unplug during an output ends
            # the port; the board restarts with outputs off and settings cleared.
            log.write("#", "port lost: %s" % e)
            print("port lost (board reset or unplugged): %s" % e)
            return 3
        except TimeoutError as e:
            print(str(e))
            return 4
    if a.what == "workbook-init":
        workbook_init(a.session, log); return 0
    if a.what == "record-fire-shot":
        record_fire_shot(a, log); return 0
    if a.what == "record-hold-trial":
        record_hold_trial(a, log); return 0
    if a.what == "record-run":
        record_run(a, log); return 0
    if a.what == "record-setup":
        record_setup(a, log); return 0
    return 2

if __name__ == "__main__":
    sys.exit(main())
