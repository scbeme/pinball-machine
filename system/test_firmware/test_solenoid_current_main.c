/*
 * ============================================================================
 * File:       test_solenoid_current_main.c
 *             (copy to src/main.c of the Blue Pill PlatformIO project
 *             pio-bluepill; build env bluepill_usb)
 * Revision:   20261218-01        Date: 2026-12-18
 * Supersedes: none (new file). Revised from
 *             devices/lights/common_components/tests/
 *             test_ws2812b_dome_baseline_main.c rev 20261120-01
 * Test:       Solenoid current test (JF-1039B bench rig)
 *             (card: system/system_common_components/tests/
 *             test_solenoid_current.md, rev 20261218-01)
 * Target:     STM32F103C8T6 Blue Pill, STM32Cube HAL + ST USB Device Library
 *             (CDC_ACM virtual COM port), PlatformIO env bluepill_usb
 *             (USB DFU bootloader; application at 0x08002000;
 *             APP_VTOR_OFFSET relocates the vector table)
 *
 * PURPOSE
 *   Solenoid characterization only: fire, hold and read the JF-1039B bench
 *   solenoids on one, two or three driver channels with the OPP PWM pattern,
 *   under USB serial command. No device functional test modules.
 *
 * HARDWARE
 *   Defined by test_solenoid_current_rig_interconnect.png (rev 20261216).
 *   The wiring, parts and net table are in that drawing and are not
 *   repeated here.
 *   Pins used by this code:
 *     PA8   coil channel 1 (driver gate), active high
 *     PA9   coil channel 2, active high
 *     PA10  coil channel 3, active high
 *     PA11  USB D-  (reserved by USB, not an output)
 *     PA12  USB D+  (reserved by USB, not an output)
 *     PC13  onboard LED, active low
 *
 * OPP PWM PATTERN (copied table)
 *   PWM_MASK[32] below is copied verbatim from the Open Pinball Project:
 *     openpinballproject/opp commit c639757,
 *     Stm32Workbench/OppGen3/Src/Common/digital.c, array PWM_MASK[32]
 *     (OPP version constant 3.0.0.1). Copyright 2012-2019 Hugh Spahr.
 *     OPP is licensed under the GNU General Public License v3 (GPLv3).
 *   The pattern repeats every 16 ms as 32 slots of 0.5 ms; slot 0 is the
 *   least significant bit. As in OPP, the slot index runs from a
 *   free-running time base, not from the start of a command.
 *     fire_step N (1-32): PWM_MASK[N - 1], duty N / 32
 *     hold_step N (1-8):  PWM_MASK[2N - 1], duty N / 16
 *
 * COMMANDS (USB serial, LF ends a line, CR ignored)
 *   set <name> <value>   change one setting           -> OK | ERR <reason>
 *   show                 print settings                -> settings line, OK
 *   ver                  name, card revision, build date -> ver line, OK
 *   fire                 fire then hold, count times   -> RUN ... DONE|STOPPED
 *   read fire|read hold  output that step for read_ms  -> RUN ... DONE|STOPPED
 *   Any character except CR or LF while busy stops: outputs off, repeats
 *   cancelled; STOPPED follows after the cooldown.
 *
 * PC13 INDICATIONS
 *   On during Fire, Hold and Read. Blinks at 4 Hz in the last 5 s of a
 *   hold; a hold of 5 s or less blinks for the whole hold. Off in Idle and
 *   Cooldown. Fast continuous flashing = CPU fault (HardFault); the 100 ms
 *   watchdog then resets the board.
 *
 * FUNCTIONAL NOTES
 *   1. PA8, PA9, PA10 are driven low at the first statement of main(),
 *      before the vector table, HAL, clock or USB are touched.
 *   2. TIM2 gives a free-running 0.5 ms interrupt. Outputs, the LED and all
 *      time limits are handled in that interrupt; the main loop only parses
 *      commands and prints.
 *   3. IWDG 100 ms (LSI nominal 40 kHz) starts after clock, USB CDC and timer
 *      init and is refreshed by the main loop only when the 0.5 ms tick
 *      count has advanced. Serial printing never blocks: output goes to a
 *      ring buffer drained by the main loop; when the buffer is full the
 *      new text is dropped.
 *   4. Opening or closing the virtual COM port does not reset the board or
 *      clear settings. Only RESET, watchdog or USB power loss clears them.
 *   5. Upload this firmware before every test run (test card Step 0). The
 *      chip has no version string and its flash cannot be read back.
 *
 * BUILD NOTE
 *   The PlatformIO stm32cube framework does not compile the ST USB Device
 *   Library. The bench project carries it in lib/ (USB Device Core + CDC
 *   class copied from framework-stm32cubef1, plus usbd_conf.h). The USB
 *   low-level glue (usbd_conf.c), descriptors (usbd_desc.c) and CDC
 *   interface (usbd_cdc_if.c) are in this file.
 *
 * REVISION HISTORY
 *   20261218-01  First version, revised from the WS2812B dome baseline
 *                firmware rev 20261120-01 (clock, GPIO/PC13 pattern,
 *                fault and tick handlers kept; SPI/WS2812B/SW1 removed).
 * ============================================================================
 */

#include "stm32f1xx_hal.h"
#include "usbd_core.h"
#include "usbd_cdc.h"
#include <stdint.h>

/* ---------------------------------------------------------------------------
 * Identity
 * ------------------------------------------------------------------------- */
#define FW_NAME        "test_solenoid_current"
#define CARD_REVISION  "20261218-01"

/* ---------------------------------------------------------------------------
 * Pins
 * ------------------------------------------------------------------------- */
#define COIL_PIN_1     GPIO_PIN_8
#define COIL_PIN_2     GPIO_PIN_9
#define COIL_PIN_3     GPIO_PIN_10
#define COIL_PINS_ALL  (COIL_PIN_1 | COIL_PIN_2 | COIL_PIN_3)

/* ---------------------------------------------------------------------------
 * OPP PWM pattern. Copied verbatim from openpinballproject/opp commit
 * c639757, Stm32Workbench/OppGen3/Src/Common/digital.c, PWM_MASK[32].
 * Copyright 2012-2019 Hugh Spahr, GPLv3. Bit k = slot k (0.5 ms each).
 * ------------------------------------------------------------------------- */
static const uint32_t PWM_MASK[32] =
{
   0x00000001, 0x00100001, 0x01004001, 0x41002001,
   0x08120201, 0x14240201, 0x41084481, 0x22A21081,
   0x608A2121, 0x32A28421, 0x62259421, 0x5125CA11,
   0x6296C451, 0x63B28A91, 0x6ADA3911, 0xABA92E51,
   0x7763A4A9, 0x76AEB239, 0x75DC96B9, 0x77AC5B75,
   0x7BD65BB9, 0x7BDEBAB3, 0x7B7BAEF9, 0x7EF7BABB,
   0x7EDDEF7D, 0x7FBFDBD7, 0x7FBFB7EF, 0x7FFBFF7D,
   0x7FFDFF7F, 0x7FFFF7FF, 0x7FFFFFFF, 0xFFFFFFFF,
};

/* Card mapping: fire_step N (1-32) -> PWM_MASK[N-1]; hold_step N (1-8) ->
   PWM_MASK[2N-1]. */
static uint32_t fire_mask(uint32_t step) { return PWM_MASK[step - 1u]; }
static uint32_t hold_mask(uint32_t step) { return PWM_MASK[2u * step - 1u]; }

/* ---------------------------------------------------------------------------
 * Settings (card table "Settings"). A setting marked "Must be set" starts
 * unset after reset; the others start at their card value.
 * ------------------------------------------------------------------------- */
enum { S_COILS, S_FIRE_STEP, S_FIRE_MS, S_HOLD_STEP, S_HOLD_MS, S_READ_MS,
       S_COUNT, S_REFIRE_MS, S_NUM };

typedef struct {
  const char *name;
  uint32_t lo, hi;
  uint8_t  must_set;      /* 1 = unset after reset */
  uint32_t reset_value;   /* used when must_set == 0 */
} setting_def_t;

static const setting_def_t SETTING[S_NUM] = {
  { "coils",     1,     3, 1,    0 },
  { "fire_step", 1,    32, 1,    0 },
  { "fire_ms",   1,   255, 1,    0 },
  { "hold_step", 1,     8, 1,    0 },   /* must be set if used */
  { "hold_ms",   0, 60000, 0,    0 },   /* 0 = no hold */
  { "read_ms",   1,  2000, 0, 1000 },
  { "count",     1,    10, 0,    1 },
  { "refire_ms", 1000, 60000, 0, 1000 },
};

static uint32_t set_val[S_NUM];
static uint8_t  set_ok[S_NUM];        /* 1 = has a value */

static void settings_reset(void) {
  for (int i = 0; i < S_NUM; i++) {
    set_val[i] = SETTING[i].reset_value;
    set_ok[i]  = (uint8_t)(SETTING[i].must_set ? 0u : 1u);
  }
}

/* ---------------------------------------------------------------------------
 * Output state machine (card state machine drawing). Runs in TIM2 IRQ.
 * ------------------------------------------------------------------------- */
enum { ST_IDLE = 0, ST_FIRE, ST_HOLD, ST_READ, ST_COOL };

#define TICKS_PER_MS     2u          /* 0.5 ms tick */
#define BLINK_WINDOW     (5000u * TICKS_PER_MS)   /* last 5 s of a hold */
#define BLINK_PERIOD     (250u * TICKS_PER_MS)    /* 4 Hz */
#define BLINK_ON         (BLINK_PERIOD / 2u)

static volatile uint32_t g_ticks;     /* free-running 0.5 ms count */
static volatile uint8_t  g_state = ST_IDLE;
static volatile uint8_t  g_busy;      /* main sets at launch, ISR clears */
static volatile uint8_t  g_stop_req;  /* set by USB RX or main, ISR acts */
static volatile uint8_t  g_ev_done, g_ev_stopped;
static volatile uint8_t  g_ev_run;    /* count of repeat RUN lines to print */

/* Run parameters: written by main only while g_state == ST_IDLE and
   g_busy == 0, read by the ISR. */
static volatile uint32_t r_coil_bits;
static volatile uint32_t r_fire_mask, r_hold_mask, r_read_mask;
static volatile uint32_t r_fire_ticks, r_hold_ticks, r_read_ticks;
static volatile uint32_t r_cool_ticks;
static volatile uint32_t r_repeats;   /* fire repeats left after this one */
static volatile uint32_t r_left;      /* ticks left in the current state */
static volatile uint8_t  r_stopped;

static inline void coils_off(void) { GPIOA->BSRR = (uint32_t)COIL_PINS_ALL << 16; }
static inline void led_on(void)    { GPIOC->BSRR = GPIO_BSRR_BR13; }  /* active low */
static inline void led_off(void)   { GPIOC->BSRR = GPIO_BSRR_BS13; }

void TIM2_IRQHandler(void) {
  TIM2->SR = ~TIM_SR_UIF;
  uint32_t slot = g_ticks & 31u;
  g_ticks = g_ticks + 1u;

  uint8_t st = g_state;
  if (st == ST_IDLE) { coils_off(); led_off(); return; }

  if (g_stop_req) {                          /* stop: outputs off, cancel repeats */
    g_stop_req = 0;
    r_repeats = 0;
    r_stopped = 1;
    if (st != ST_COOL) { st = ST_COOL; r_left = r_cool_ticks; }
  }

  uint32_t mask = 0;
  uint32_t left = r_left;
  switch (st) {
    case ST_FIRE: mask = r_fire_mask; led_on(); break;
    case ST_READ: mask = r_read_mask; led_on(); break;
    case ST_HOLD: {
      mask = r_hold_mask;
      if (left <= BLINK_WINDOW) {
        uint32_t span = (r_hold_ticks < BLINK_WINDOW) ? r_hold_ticks : BLINK_WINDOW;
        uint32_t e = span - left;            /* ticks since blinking began */
        if ((e % BLINK_PERIOD) < BLINK_ON) led_on(); else led_off();
      } else {
        led_on();
      }
      break;
    }
    default: mask = 0; led_off(); break;     /* ST_COOL */
  }

  if ((mask >> slot) & 1u) GPIOA->BSRR = r_coil_bits;
  else                     coils_off();

  if (--left == 0u) {
    switch (st) {
      case ST_FIRE:
        if (r_hold_ticks) { st = ST_HOLD; left = r_hold_ticks; }
        else              { st = ST_COOL; left = r_cool_ticks; }
        break;
      case ST_HOLD:
      case ST_READ:
        st = ST_COOL; left = r_cool_ticks;
        break;
      default:                               /* ST_COOL ends */
        if (r_repeats) {
          r_repeats = r_repeats - 1u;
          st = ST_FIRE; left = r_fire_ticks;
          g_ev_run = (uint8_t)(g_ev_run + 1u);
        } else {
          st = ST_IDLE;
          if (r_stopped) g_ev_stopped = 1; else g_ev_done = 1;
          g_busy = 0;
        }
        break;
    }
  }
  r_left = left;
  g_state = st;
}

/* ---------------------------------------------------------------------------
 * Serial ring buffers (never block)
 * ------------------------------------------------------------------------- */
#define TXBUF_SIZE 1024u
#define RXBUF_SIZE 256u
static uint8_t  txbuf[TXBUF_SIZE];
static uint32_t tx_head, tx_tail;               /* main loop only */
static uint8_t  rxbuf[RXBUF_SIZE];
static volatile uint32_t rx_head, rx_tail;      /* head: USB IRQ, tail: main */
static volatile uint8_t  rx_overflow;

static void tx_putc(char c) {
  uint32_t n = (tx_head + 1u) % TXBUF_SIZE;
  if (n == tx_tail) return;                      /* full: drop, never block */
  txbuf[tx_head] = (uint8_t)c;
  tx_head = n;
}
static void tx_puts(const char *s) { while (*s) tx_putc(*s++); }
static void tx_putu(uint32_t v) {
  char b[11]; int i = 0;
  do { b[i++] = (char)('0' + v % 10u); v /= 10u; } while (v && i < 10);
  while (i) tx_putc(b[--i]);
}
static void tx_line(const char *s) { tx_puts(s); tx_putc('\n'); }

/* ---------------------------------------------------------------------------
 * USB device: handle, PCD, low-level glue (usbd_conf.c equivalent)
 * ------------------------------------------------------------------------- */
static USBD_HandleTypeDef hUsbDeviceFS;
static PCD_HandleTypeDef  hpcd_USB_FS;

/* Static allocation for the CDC class handle (USBD_malloc in usbd_conf.h) */
static uint32_t usbd_cdc_mem[(sizeof(USBD_CDC_HandleTypeDef) / 4u) + 1u];
void *USBD_static_malloc(uint32_t size) { (void)size; return usbd_cdc_mem; }
void  USBD_static_free(void *p) { (void)p; }

void HAL_PCD_MspInit(PCD_HandleTypeDef *hpcd) {
  if (hpcd->Instance == USB) {
    __HAL_RCC_USB_CLK_ENABLE();
    HAL_NVIC_SetPriority(USB_LP_CAN1_RX0_IRQn, 1, 0);   /* below TIM2 */
    HAL_NVIC_EnableIRQ(USB_LP_CAN1_RX0_IRQn);
  }
}

void USB_LP_CAN1_RX0_IRQHandler(void) { HAL_PCD_IRQHandler(&hpcd_USB_FS); }

void HAL_PCD_SetupStageCallback(PCD_HandleTypeDef *hpcd) {
  USBD_LL_SetupStage((USBD_HandleTypeDef *)hpcd->pData, (uint8_t *)hpcd->Setup);
}
void HAL_PCD_DataOutStageCallback(PCD_HandleTypeDef *hpcd, uint8_t epnum) {
  USBD_LL_DataOutStage((USBD_HandleTypeDef *)hpcd->pData, epnum, hpcd->OUT_ep[epnum].xfer_buff);
}
void HAL_PCD_DataInStageCallback(PCD_HandleTypeDef *hpcd, uint8_t epnum) {
  USBD_LL_DataInStage((USBD_HandleTypeDef *)hpcd->pData, epnum, hpcd->IN_ep[epnum].xfer_buff);
}
void HAL_PCD_SOFCallback(PCD_HandleTypeDef *hpcd) {
  USBD_LL_SOF((USBD_HandleTypeDef *)hpcd->pData);
}
void HAL_PCD_ResetCallback(PCD_HandleTypeDef *hpcd) {
  USBD_LL_SetSpeed((USBD_HandleTypeDef *)hpcd->pData, USBD_SPEED_FULL);
  USBD_LL_Reset((USBD_HandleTypeDef *)hpcd->pData);
}
void HAL_PCD_SuspendCallback(PCD_HandleTypeDef *hpcd) {
  USBD_LL_Suspend((USBD_HandleTypeDef *)hpcd->pData);
}
void HAL_PCD_ResumeCallback(PCD_HandleTypeDef *hpcd) {
  USBD_LL_Resume((USBD_HandleTypeDef *)hpcd->pData);
}
void HAL_PCD_ISOOUTIncompleteCallback(PCD_HandleTypeDef *hpcd, uint8_t epnum) {
  USBD_LL_IsoOUTIncomplete((USBD_HandleTypeDef *)hpcd->pData, epnum);
}
void HAL_PCD_ISOINIncompleteCallback(PCD_HandleTypeDef *hpcd, uint8_t epnum) {
  USBD_LL_IsoINIncomplete((USBD_HandleTypeDef *)hpcd->pData, epnum);
}
void HAL_PCD_ConnectCallback(PCD_HandleTypeDef *hpcd) {
  USBD_LL_DevConnected((USBD_HandleTypeDef *)hpcd->pData);
}
void HAL_PCD_DisconnectCallback(PCD_HandleTypeDef *hpcd) {
  USBD_LL_DevDisconnected((USBD_HandleTypeDef *)hpcd->pData);
}

static USBD_StatusTypeDef hal_to_usbd(HAL_StatusTypeDef s) {
  switch (s) {
    case HAL_OK:   return USBD_OK;
    case HAL_BUSY: return USBD_BUSY;
    default:       return USBD_FAIL;
  }
}

USBD_StatusTypeDef USBD_LL_Init(USBD_HandleTypeDef *pdev) {
  hpcd_USB_FS.pData = pdev;
  pdev->pData = &hpcd_USB_FS;
  hpcd_USB_FS.Instance = USB;
  hpcd_USB_FS.Init.dev_endpoints = 8;
  hpcd_USB_FS.Init.speed = PCD_SPEED_FULL;
  hpcd_USB_FS.Init.low_power_enable = DISABLE;
  hpcd_USB_FS.Init.lpm_enable = DISABLE;
  hpcd_USB_FS.Init.battery_charging_enable = DISABLE;
  if (HAL_PCD_Init(&hpcd_USB_FS) != HAL_OK) return USBD_FAIL;
  /* Packet memory layout as in ST's STM32F1 CDC example */
  HAL_PCDEx_PMAConfig(&hpcd_USB_FS, 0x00, PCD_SNG_BUF, 0x18);
  HAL_PCDEx_PMAConfig(&hpcd_USB_FS, 0x80, PCD_SNG_BUF, 0x58);
  HAL_PCDEx_PMAConfig(&hpcd_USB_FS, CDC_IN_EP, PCD_SNG_BUF, 0xC0);
  HAL_PCDEx_PMAConfig(&hpcd_USB_FS, CDC_OUT_EP, PCD_SNG_BUF, 0x110);
  HAL_PCDEx_PMAConfig(&hpcd_USB_FS, CDC_CMD_EP, PCD_SNG_BUF, 0x100);
  return USBD_OK;
}
USBD_StatusTypeDef USBD_LL_DeInit(USBD_HandleTypeDef *pdev) {
  return hal_to_usbd(HAL_PCD_DeInit((PCD_HandleTypeDef *)pdev->pData));
}
USBD_StatusTypeDef USBD_LL_Start(USBD_HandleTypeDef *pdev) {
  return hal_to_usbd(HAL_PCD_Start((PCD_HandleTypeDef *)pdev->pData));
}
USBD_StatusTypeDef USBD_LL_Stop(USBD_HandleTypeDef *pdev) {
  return hal_to_usbd(HAL_PCD_Stop((PCD_HandleTypeDef *)pdev->pData));
}
USBD_StatusTypeDef USBD_LL_OpenEP(USBD_HandleTypeDef *pdev, uint8_t ep_addr,
                                  uint8_t ep_type, uint16_t ep_mps) {
  return hal_to_usbd(HAL_PCD_EP_Open((PCD_HandleTypeDef *)pdev->pData, ep_addr, ep_mps, ep_type));
}
USBD_StatusTypeDef USBD_LL_CloseEP(USBD_HandleTypeDef *pdev, uint8_t ep_addr) {
  return hal_to_usbd(HAL_PCD_EP_Close((PCD_HandleTypeDef *)pdev->pData, ep_addr));
}
USBD_StatusTypeDef USBD_LL_FlushEP(USBD_HandleTypeDef *pdev, uint8_t ep_addr) {
  return hal_to_usbd(HAL_PCD_EP_Flush((PCD_HandleTypeDef *)pdev->pData, ep_addr));
}
USBD_StatusTypeDef USBD_LL_StallEP(USBD_HandleTypeDef *pdev, uint8_t ep_addr) {
  return hal_to_usbd(HAL_PCD_EP_SetStall((PCD_HandleTypeDef *)pdev->pData, ep_addr));
}
USBD_StatusTypeDef USBD_LL_ClearStallEP(USBD_HandleTypeDef *pdev, uint8_t ep_addr) {
  return hal_to_usbd(HAL_PCD_EP_ClrStall((PCD_HandleTypeDef *)pdev->pData, ep_addr));
}
uint8_t USBD_LL_IsStallEP(USBD_HandleTypeDef *pdev, uint8_t ep_addr) {
  PCD_HandleTypeDef *h = (PCD_HandleTypeDef *)pdev->pData;
  if (ep_addr & 0x80u) return h->IN_ep[ep_addr & 0x7Fu].is_stall;
  return h->OUT_ep[ep_addr & 0x7Fu].is_stall;
}
USBD_StatusTypeDef USBD_LL_SetUSBAddress(USBD_HandleTypeDef *pdev, uint8_t dev_addr) {
  return hal_to_usbd(HAL_PCD_SetAddress((PCD_HandleTypeDef *)pdev->pData, dev_addr));
}
USBD_StatusTypeDef USBD_LL_Transmit(USBD_HandleTypeDef *pdev, uint8_t ep_addr,
                                    uint8_t *pbuf, uint16_t size) {
  return hal_to_usbd(HAL_PCD_EP_Transmit((PCD_HandleTypeDef *)pdev->pData, ep_addr, pbuf, size));
}
USBD_StatusTypeDef USBD_LL_PrepareReceive(USBD_HandleTypeDef *pdev, uint8_t ep_addr,
                                          uint8_t *pbuf, uint16_t size) {
  return hal_to_usbd(HAL_PCD_EP_Receive((PCD_HandleTypeDef *)pdev->pData, ep_addr, pbuf, size));
}
uint32_t USBD_LL_GetRxDataSize(USBD_HandleTypeDef *pdev, uint8_t ep_addr) {
  return HAL_PCD_EP_GetRxCount((PCD_HandleTypeDef *)pdev->pData, ep_addr);
}
void USBD_LL_Delay(uint32_t Delay) { HAL_Delay(Delay); }

/* ---------------------------------------------------------------------------
 * USB descriptors (usbd_desc.c equivalent)
 * ------------------------------------------------------------------------- */
#define USBD_VID            0x0483u   /* ST, as in ST's CDC VCP example */
#define USBD_PID            0x5740u   /* ST virtual COM port, ST example */
#define USBD_LANGID         0x0409u
#define USBD_MFR_STR        "pinball-machine bench"
#define USBD_PRODUCT_STR    "test_solenoid_current"
#define USBD_CONFIG_STR     "CDC Config"
#define USBD_INTERFACE_STR  "CDC Interface"

static uint8_t dev_desc[USB_LEN_DEV_DESC] __attribute__((aligned(4))) = {
  0x12, USB_DESC_TYPE_DEVICE, 0x00, 0x02,   /* bcdUSB 2.00 */
  0x02, 0x00, 0x00,                         /* CDC device class */
  USB_MAX_EP0_SIZE,
  LOBYTE(USBD_VID), HIBYTE(USBD_VID), LOBYTE(USBD_PID), HIBYTE(USBD_PID),
  0x00, 0x02,                               /* bcdDevice 2.00 */
  USBD_IDX_MFC_STR, USBD_IDX_PRODUCT_STR, USBD_IDX_SERIAL_STR,
  USBD_MAX_NUM_CONFIGURATION
};
static uint8_t langid_desc[USB_LEN_LANGID_STR_DESC] __attribute__((aligned(4))) = {
  USB_LEN_LANGID_STR_DESC, USB_DESC_TYPE_STRING, LOBYTE(USBD_LANGID), HIBYTE(USBD_LANGID)
};
#define SERIAL_DESC_LEN 26u   /* 2 + 12 hex digits x 2 bytes */
static uint8_t serial_desc[SERIAL_DESC_LEN] __attribute__((aligned(4)));
static uint8_t str_desc[USBD_MAX_STR_DESC_SIZ] __attribute__((aligned(4)));

static uint8_t *d_device(USBD_SpeedTypeDef s, uint16_t *len) { (void)s; *len = sizeof(dev_desc); return dev_desc; }
static uint8_t *d_langid(USBD_SpeedTypeDef s, uint16_t *len) { (void)s; *len = sizeof(langid_desc); return langid_desc; }
static uint8_t *d_mfr(USBD_SpeedTypeDef s, uint16_t *len) { (void)s; USBD_GetString((uint8_t *)USBD_MFR_STR, str_desc, len); return str_desc; }
static uint8_t *d_product(USBD_SpeedTypeDef s, uint16_t *len) { (void)s; USBD_GetString((uint8_t *)USBD_PRODUCT_STR, str_desc, len); return str_desc; }
static uint8_t *d_config(USBD_SpeedTypeDef s, uint16_t *len) { (void)s; USBD_GetString((uint8_t *)USBD_CONFIG_STR, str_desc, len); return str_desc; }
static uint8_t *d_interface(USBD_SpeedTypeDef s, uint16_t *len) { (void)s; USBD_GetString((uint8_t *)USBD_INTERFACE_STR, str_desc, len); return str_desc; }

/* Serial number from the 96-bit unique ID, as in ST's examples */
static void int_to_unicode(uint32_t v, uint8_t *p, uint8_t n) {
  for (uint8_t i = 0; i < n; i++) {
    uint8_t d = (uint8_t)(v >> 28);
    p[2u * i] = (uint8_t)(d < 10u ? (uint8_t)('0' + d) : (uint8_t)('A' + d - 10u));
    p[2u * i + 1u] = 0;
    v <<= 4;
  }
}
static uint8_t *d_serial(USBD_SpeedTypeDef s, uint16_t *len) {
  (void)s;
  uint32_t id0 = *(volatile uint32_t *)(UID_BASE);
  uint32_t id1 = *(volatile uint32_t *)(UID_BASE + 4u);
  uint32_t id2 = *(volatile uint32_t *)(UID_BASE + 8u);
  id0 += id2;
  serial_desc[0] = SERIAL_DESC_LEN;
  serial_desc[1] = USB_DESC_TYPE_STRING;
  int_to_unicode(id0, &serial_desc[2], 8);
  int_to_unicode(id1, &serial_desc[18], 4);
  *len = SERIAL_DESC_LEN;
  return serial_desc;
}

static USBD_DescriptorsTypeDef FS_Desc = {
  d_device, d_langid, d_mfr, d_product, d_serial, d_config, d_interface
};

/* ---------------------------------------------------------------------------
 * CDC interface (usbd_cdc_if.c equivalent)
 * ------------------------------------------------------------------------- */
static uint8_t cdc_rx_pkt[CDC_DATA_FS_MAX_PACKET_SIZE] __attribute__((aligned(4)));
static uint8_t cdc_tx_pkt[CDC_DATA_FS_MAX_PACKET_SIZE] __attribute__((aligned(4)));
/* Line coding is stored and returned only; it has no effect on a USB CDC
   link. 115200 8N1 is reported until the host sets something else. */
static uint8_t line_coding[7] = { 0x00, 0xC2, 0x01, 0x00, 0x00, 0x00, 0x08 };

static int8_t cdc_init(void) {
  USBD_CDC_SetTxBuffer(&hUsbDeviceFS, cdc_tx_pkt, 0);
  USBD_CDC_SetRxBuffer(&hUsbDeviceFS, cdc_rx_pkt);
  return USBD_OK;
}
static int8_t cdc_deinit(void) { return USBD_OK; }

static int8_t cdc_control(uint8_t cmd, uint8_t *pbuf, uint16_t length) {
  switch (cmd) {
    case CDC_SET_LINE_CODING:
      if (length >= 7u) for (int i = 0; i < 7; i++) line_coding[i] = pbuf[i];
      break;
    case CDC_GET_LINE_CODING:
      for (int i = 0; i < 7; i++) pbuf[i] = line_coding[i];
      break;
    case CDC_SET_CONTROL_LINE_STATE:   /* DTR/RTS: port open/close. No reset. */
    default:
      break;
  }
  return USBD_OK;
}

/* Called from the USB IRQ for every received packet. While an output is
   running, received bytes are not commands: any byte except CR or LF
   requests a stop. In Idle the bytes go to the command buffer. */
static int8_t cdc_receive(uint8_t *buf, uint32_t *len) {
  uint32_t n = *len;
  if (g_busy) {
    for (uint32_t i = 0; i < n; i++)
      if (buf[i] != '\r' && buf[i] != '\n') { g_stop_req = 1; break; }
  } else {
    for (uint32_t i = 0; i < n; i++) {
      uint32_t h = rx_head, nh = (h + 1u) % RXBUF_SIZE;
      if (nh == rx_tail) { rx_overflow = 1; break; }
      rxbuf[h] = buf[i];
      rx_head = nh;
    }
  }
  USBD_CDC_SetRxBuffer(&hUsbDeviceFS, cdc_rx_pkt);
  USBD_CDC_ReceivePacket(&hUsbDeviceFS);
  return USBD_OK;
}

static USBD_CDC_ItfTypeDef cdc_fops = { cdc_init, cdc_deinit, cdc_control, cdc_receive };

/* Drain the TX ring into one USB IN packet when the endpoint is free.
   At most 63 bytes per packet so no zero-length packet is needed. */
static void tx_pump(void) {
  if (tx_head == tx_tail) return;
  if (hUsbDeviceFS.dev_state != USBD_STATE_CONFIGURED) return;
  USBD_CDC_HandleTypeDef *h = (USBD_CDC_HandleTypeDef *)hUsbDeviceFS.pClassData;
  if (h == 0 || h->TxState != 0u) return;
  uint16_t n = 0;
  while (tx_tail != tx_head && n < (CDC_DATA_FS_MAX_PACKET_SIZE - 1u)) {
    cdc_tx_pkt[n++] = txbuf[tx_tail];
    tx_tail = (tx_tail + 1u) % TXBUF_SIZE;
  }
  HAL_NVIC_DisableIRQ(USB_LP_CAN1_RX0_IRQn);
  USBD_CDC_SetTxBuffer(&hUsbDeviceFS, cdc_tx_pkt, n);
  USBD_CDC_TransmitPacket(&hUsbDeviceFS);
  HAL_NVIC_EnableIRQ(USB_LP_CAN1_RX0_IRQn);
}

/* ---------------------------------------------------------------------------
 * Clock, GPIO, timer, watchdog
 * ------------------------------------------------------------------------- */
static void fault_halt(void);

static void SystemClock_Config(void) {
  RCC_OscInitTypeDef o = {0};
  RCC_ClkInitTypeDef c = {0};
  RCC_PeriphCLKInitTypeDef p = {0};
  o.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  o.HSEState = RCC_HSE_ON;
  o.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  o.PLL.PLLState = RCC_PLL_ON;
  o.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  o.PLL.PLLMUL = RCC_PLL_MUL9;           /* 8 MHz x 9 = 72 MHz */
  if (HAL_RCC_OscConfig(&o) != HAL_OK) fault_halt();
  c.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
                RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  c.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  c.AHBCLKDivider = RCC_SYSCLK_DIV1;
  c.APB1CLKDivider = RCC_HCLK_DIV2;      /* APB1 36 MHz; TIM2 clock 72 MHz */
  c.APB2CLKDivider = RCC_HCLK_DIV1;
  if (HAL_RCC_ClockConfig(&c, FLASH_LATENCY_2) != HAL_OK) fault_halt();
  p.PeriphClockSelection = RCC_PERIPHCLK_USB;
  p.UsbClockSelection = RCC_USBCLKSOURCE_PLL_DIV1_5;   /* 72 / 1.5 = 48 MHz */
  if (HAL_RCCEx_PeriphCLKConfig(&p) != HAL_OK) fault_halt();
}

/* First statement of main(): coil outputs low before anything else.
   Register level so it needs no HAL, clock setup or vector table. */
static void coils_low_at_boot(void) {
  RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
  (void)RCC->APB2ENR;
  GPIOA->BRR = COIL_PINS_ALL;            /* output latch low first */
  uint32_t crh = GPIOA->CRH;
  crh &= ~(0xFu << 0 | 0xFu << 4 | 0xFu << 8);          /* PA8, PA9, PA10 */
  crh |=  (0x2u << 0 | 0x2u << 4 | 0x2u << 8);          /* push-pull out, 2 MHz */
  GPIOA->CRH = crh;
}

static void gpio_init(void) {
  GPIO_InitTypeDef g = {0};
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  g.Pin = GPIO_PIN_13; g.Mode = GPIO_MODE_OUTPUT_PP; g.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &g);
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);   /* LED off */
  HAL_GPIO_WritePin(GPIOA, COIL_PINS_ALL, GPIO_PIN_RESET);
  g.Pin = COIL_PINS_ALL; g.Mode = GPIO_MODE_OUTPUT_PP; g.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &g);
}

/* Force the host to re-enumerate after the bootloader: hold D+ (PA12) low,
   then release it to the USB peripheral. */
static void usb_reenumerate(void) {
  GPIO_InitTypeDef g = {0};
  g.Pin = GPIO_PIN_12; g.Mode = GPIO_MODE_OUTPUT_PP; g.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_12, GPIO_PIN_RESET);
  HAL_GPIO_Init(GPIOA, &g);
  HAL_Delay(10);
  g.Mode = GPIO_MODE_INPUT; g.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &g);
}

static void usb_init(void) {
  usb_reenumerate();
  USBD_Init(&hUsbDeviceFS, &FS_Desc, 0);
  USBD_RegisterClass(&hUsbDeviceFS, &USBD_CDC);
  USBD_CDC_RegisterInterface(&hUsbDeviceFS, &cdc_fops);
  USBD_Start(&hUsbDeviceFS);
}

/* TIM2: 72 MHz / 72 = 1 MHz, / 500 = 2 kHz -> 0.5 ms update interrupt */
static void timer_init(void) {
  __HAL_RCC_TIM2_CLK_ENABLE();
  TIM2->CR1 = 0;
  TIM2->PSC = 72u - 1u;
  TIM2->ARR = 500u - 1u;
  TIM2->EGR = TIM_EGR_UG;                /* load PSC/ARR */
  TIM2->SR = 0;
  TIM2->DIER = TIM_DIER_UIE;
  HAL_NVIC_SetPriority(TIM2_IRQn, 0, 0); /* highest: outputs and timing */
  HAL_NVIC_EnableIRQ(TIM2_IRQn);
  TIM2->CR1 = TIM_CR1_CEN;
}

/* IWDG: LSI nominal 40 kHz / 4 = 10 kHz, reload 1000 -> 100 ms */
static void iwdg_start(void) {
  IWDG->KR = 0xCCCCu;                    /* start */
  IWDG->KR = 0x5555u;                    /* unlock PR, RLR */
  IWDG->PR = 0u;                         /* /4 */
  IWDG->RLR = 1000u - 1u;
  while (IWDG->SR != 0u) { }
  IWDG->KR = 0xAAAAu;                    /* refresh */
}

/* Kept from the WS2812B baseline (PC13 active low). Blocking; not used by
   this firmware, whose LED is driven from the timer interrupt. */
__attribute__((unused)) static void blink_n(unsigned n) {
  for (unsigned i = 0; i < n; i++) {
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET); HAL_Delay(150);
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);   HAL_Delay(250);
  }
}

/* ---------------------------------------------------------------------------
 * Command parser
 * ------------------------------------------------------------------------- */
#define LINE_MAX 64u
static char    line[LINE_MAX];
static uint32_t line_len;
static uint8_t  line_too_long;

static int str_eq(const char *a, const char *b) {
  while (*a && *a == *b) { a++; b++; }
  return *a == *b;
}

/* Split on spaces/tabs in place; returns token count (max 4) */
static int tokenize(char *s, char *tok[], int max) {
  int n = 0;
  while (*s) {
    while (*s == ' ' || *s == '\t') *s++ = 0;
    if (!*s) break;
    if (n == max) return max + 1;        /* too many tokens */
    tok[n++] = s;
    while (*s && *s != ' ' && *s != '\t') s++;
  }
  return n;
}

/* Decimal digits only; 0 on bad syntax. Values above 999999 saturate so a
   range check rejects them without overflow. */
static int parse_u32(const char *s, uint32_t *out) {
  uint32_t v = 0;
  if (!*s) return 0;
  for (; *s; s++) {
    if (*s < '0' || *s > '9') return 0;
    if (v < 1000000u) v = v * 10u + (uint32_t)(*s - '0');
  }
  *out = v;
  return 1;
}

static void print_settings(void) {
  for (int i = 0; i < S_NUM; i++) {
    if (i) tx_putc(' ');
    tx_puts(SETTING[i].name); tx_putc('=');
    if (set_ok[i]) tx_putu(set_val[i]); else tx_puts("unset");
  }
}

static void err_not_set(int i) { tx_puts("ERR "); tx_puts(SETTING[i].name); tx_line(" not set"); }

static void cmd_set(char *name, char *value) {
  int i;
  for (i = 0; i < S_NUM; i++) if (str_eq(name, SETTING[i].name)) break;
  if (i == S_NUM) { tx_puts("ERR unknown setting "); tx_line(name); return; }
  uint32_t v;
  if (!parse_u32(value, &v)) { tx_puts("ERR "); tx_puts(SETTING[i].name); tx_line(" value not a number"); return; }
  if (v < SETTING[i].lo || v > SETTING[i].hi) {
    tx_puts("ERR "); tx_puts(SETTING[i].name); tx_puts(" out of range ");
    tx_putu(SETTING[i].lo); tx_putc('-'); tx_putu(SETTING[i].hi); tx_putc('\n');
    return;
  }
  set_val[i] = v;
  set_ok[i] = 1;
  tx_line("OK");
}

static void events_print(void);

/* Hand a prepared run to the timer interrupt. Bytes still waiting in the
   receive buffer arrived after the command line: they count as typed
   while busy (any byte except CR or LF stops). */
static void launch(uint8_t first_state, uint32_t first_ticks, const char *what) {
  events_print();                        /* a DONE/STOPPED not yet printed goes first */
  uint32_t on_bits = 0;
  if (set_val[S_COILS] >= 1u) on_bits |= COIL_PIN_1;
  if (set_val[S_COILS] >= 2u) on_bits |= COIL_PIN_2;
  if (set_val[S_COILS] >= 3u) on_bits |= COIL_PIN_3;
  r_coil_bits  = on_bits;
  r_cool_ticks = set_val[S_REFIRE_MS] * TICKS_PER_MS;
  r_stopped = 0;
  r_left = first_ticks;
  g_stop_req = 0;

  tx_puts("RUN "); tx_puts(what); tx_putc(' '); print_settings(); tx_putc('\n');

  g_busy = 1;
  __DMB();
  g_state = first_state;                 /* ISR starts at the next tick */

  while (rx_tail != rx_head) {
    uint8_t b = rxbuf[rx_tail];
    rx_tail = (rx_tail + 1u) % RXBUF_SIZE;
    if (b != '\r' && b != '\n') g_stop_req = 1;
  }
}

static void cmd_fire(void) {
  if (!set_ok[S_COILS])     { err_not_set(S_COILS); return; }
  if (!set_ok[S_FIRE_STEP]) { err_not_set(S_FIRE_STEP); return; }
  if (!set_ok[S_FIRE_MS])   { err_not_set(S_FIRE_MS); return; }
  if (set_val[S_HOLD_MS] > 0u && !set_ok[S_HOLD_STEP]) { err_not_set(S_HOLD_STEP); return; }
  r_fire_mask  = fire_mask(set_val[S_FIRE_STEP]);
  r_hold_mask  = (set_val[S_HOLD_MS] > 0u) ? hold_mask(set_val[S_HOLD_STEP]) : 0u;
  r_fire_ticks = set_val[S_FIRE_MS] * TICKS_PER_MS;
  r_hold_ticks = set_val[S_HOLD_MS] * TICKS_PER_MS;
  r_repeats    = set_val[S_COUNT] - 1u;
  launch(ST_FIRE, r_fire_ticks, "fire");
}

static void cmd_read(const char *which) {
  int is_fire = str_eq(which, "fire");
  if (!is_fire && !str_eq(which, "hold")) { tx_line("ERR usage: read fire | read hold"); return; }
  if (!set_ok[S_COILS]) { err_not_set(S_COILS); return; }
  int step = is_fire ? S_FIRE_STEP : S_HOLD_STEP;
  if (!set_ok[step]) { err_not_set(step); return; }
  r_read_mask  = is_fire ? fire_mask(set_val[S_FIRE_STEP]) : hold_mask(set_val[S_HOLD_STEP]);
  r_read_ticks = set_val[S_READ_MS] * TICKS_PER_MS;
  r_repeats    = 0;
  launch(ST_READ, r_read_ticks, is_fire ? "read fire" : "read hold");
}

static void process_line(void) {
  if (line_too_long) { line_too_long = 0; line_len = 0; tx_line("ERR line too long"); return; }
  line[line_len] = 0;
  line_len = 0;
  char *tok[4];
  int n = tokenize(line, tok, 3);
  if (n == 0) return;                    /* empty line: nothing to do */
  if (str_eq(tok[0], "set")) {
    if (n != 3) { tx_line("ERR usage: set <name> <value>"); return; }
    cmd_set(tok[1], tok[2]);
  } else if (str_eq(tok[0], "show")) {
    if (n != 1) { tx_line("ERR usage: show"); return; }
    print_settings(); tx_putc('\n'); tx_line("OK");
  } else if (str_eq(tok[0], "ver")) {
    if (n != 1) { tx_line("ERR usage: ver"); return; }
    tx_puts(FW_NAME " card " CARD_REVISION " built " __DATE__ " " __TIME__ "\n");
    tx_line("OK");
  } else if (str_eq(tok[0], "fire")) {
    if (n != 1) { tx_line("ERR usage: fire"); return; }
    cmd_fire();
  } else if (str_eq(tok[0], "read")) {
    if (n != 2) { tx_line("ERR usage: read fire | read hold"); return; }
    cmd_read(tok[1]);
  } else {
    tx_puts("ERR unknown command "); tx_line(tok[0]);
  }
}

/* Parse buffered bytes, only while Idle. Stops at a launched run. */
static void rx_process(void) {
  if (rx_overflow) { rx_overflow = 0; line_too_long = 1; }
  while (!g_busy && rx_tail != rx_head) {
    uint8_t b = rxbuf[rx_tail];
    rx_tail = (rx_tail + 1u) % RXBUF_SIZE;
    if (b == '\r') continue;             /* CR ignored; LF ends the line */
    if (b == '\n') { process_line(); continue; }
    if (line_len < LINE_MAX - 1u) line[line_len++] = (char)b;
    else line_too_long = 1;
  }
}

/* ISR events to text, in order */
static void events_print(void) {
  while (g_ev_run) {
    __disable_irq(); g_ev_run = (uint8_t)(g_ev_run - 1u); __enable_irq();
    tx_puts("RUN fire "); print_settings(); tx_putc('\n');
  }
  if (g_ev_done)    { g_ev_done = 0;    tx_line("DONE"); }
  if (g_ev_stopped) { g_ev_stopped = 0; tx_line("STOPPED"); }
}

/* ---------------------------------------------------------------------------
 * main
 * ------------------------------------------------------------------------- */
int main(void) {
  coils_low_at_boot();                   /* before anything else */
#ifdef APP_VTOR_OFFSET
  SCB->VTOR = FLASH_BASE | APP_VTOR_OFFSET; /* app lives behind USB bootloader */
#endif
  HAL_Init();
  SystemClock_Config();
  gpio_init();
  settings_reset();
  usb_init();
  timer_init();
  iwdg_start();                          /* after clock, USB CDC and timer */

  uint32_t last_tick = g_ticks;
  for (;;) {
    uint32_t t = g_ticks;
    if (t != last_tick) {                /* refresh only while the timer ticks */
      last_tick = t;
      IWDG->KR = 0xAAAAu;
    }
    events_print();
    rx_process();
    tx_pump();
  }
}

void SysTick_Handler(void) { HAL_IncTick(); }

/* A CPU fault turns the coils off and flashes PC13 fast; the watchdog then
   resets the board (outputs off, settings cleared). A clock start-up
   failure (before the watchdog starts) gives the same indication and stays
   there: without the 72 MHz clock the 0.5 ms timing and USB are not valid. */
static void fault_halt(void) {
  GPIOA->BSRR = (uint32_t)COIL_PINS_ALL << 16;
  RCC->APB2ENR |= RCC_APB2ENR_IOPCEN;
  GPIOC->CRH = (GPIOC->CRH & ~(0xFu << 20)) | (0x2u << 20);   /* PC13 output */
  for (;;) {
    GPIOC->BSRR = GPIO_BSRR_BR13; for (volatile uint32_t i = 0; i < 1500000; i++) { }
    GPIOC->BSRR = GPIO_BSRR_BS13; for (volatile uint32_t i = 0; i < 1500000; i++) { }
  }
}

void HardFault_Handler(void) { fault_halt(); }
