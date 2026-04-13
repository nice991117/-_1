#ifndef _APP_CONFIG_H
#define _APP_CONFIG_H

/*
 * Central application-level tunables.
 * Keep board/product timing and debounce constants here before they spread
 * further across active modules.
 */

#define APP_CFG_LPTIM_SLEEP_AUTORELOAD        512U
#define APP_CFG_LPTIM_RESTART_DELAY_US        160U

#define APP_CFG_OUT_DUTY_MAX                  100U
#define APP_CFG_OUT_DUTY_MIN                  40U

#define APP_CFG_BAT_OUTLOAD_DOWN_MAXTIME      50U

#define APP_CFG_PORTSCAN_USB_PRESENT_MV       500U
#define APP_CFG_PORTSCAN_USB_DEBOUNCE_TICKS   10U
#define APP_CFG_PORTSCAN_KEY_DEBOUNCE_TICKS   2U
#define APP_CFG_PORTSCAN_KEY_LONG_TICKS       200U
#define APP_CFG_PORTSCAN_KEY_CLEAR_TICKS      30U
#define APP_CFG_PORTSCAN_KEY_RELEASE_TICKS    1U
#define APP_CFG_PORTSCAN_OUT_MODE_MAX         19U
#define APP_CFG_PORTSCAN_OUT_MODE_RESET       7U

#endif
