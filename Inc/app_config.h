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
#define APP_CFG_OUT_SMOKE_TIME_TICKS          80U
#define APP_CFG_OUT_START_BAT_LOW_MV          3300U
#define APP_CFG_OUT_START_LOAD_ADC_MIN        3820U
#define APP_CFG_OUT_TARGET_MV_ECO             2950U
#define APP_CFG_OUT_TARGET_MV_BOOST           3150U
#define APP_CFG_OUT_RUN_LOAD_ADC_MIN          3200U
#define APP_CFG_OUT_RUN_BAT_LOW_MV            2800U
#define APP_CFG_OUT_RUN_BAT_LOW_TICKS         5U

#define APP_CFG_BAT_OUTLOAD_DOWN_MAXTIME      50U
#define APP_CFG_BAT_LEVEL_MAX                 99U
#define APP_CFG_BAT_REST_EMPTY_MV             3300U
#define APP_CFG_BAT_REST_FULL_MV              4100U
#define APP_CFG_BAT_VREF_MIN_MV               1150U
#define APP_CFG_BAT_VREF_MAX_MV               1250U
#define APP_CFG_BAT_VREF_DEFAULT_MV           1200U
#define APP_CFG_BAT_OUTLOAD_DELAY_TICKS       25U
#define APP_CFG_BAT_CHARGE_STEP_HYST_MV       50U
#define APP_CFG_BAT_FORCE_UP_TICKS            30000U
#define APP_CFG_BAT_COMMIT_FAST_TICKS         50U
#define APP_CFG_BAT_COMMIT_SLOW_TICKS         365U

#define APP_CFG_SLEEP_USB_PRESENT_MV          300U

#define APP_CFG_DISP_USB_OVP_ENTER_MV         1150U
#define APP_CFG_DISP_USB_OVP_EXIT_MV          1000U
#define APP_CFG_DISP_USB_OVP_DEBOUNCE_TICKS   50U
#define APP_CFG_DISP_USB_FULL_LEVEL           9U
#define APP_CFG_DISP_USB_FULL_MV              4100U
#define APP_CFG_DISP_USB_FULL_DELAY_TICKS     3000U
#define APP_CFG_DISP_USB_BLINK_TICKS          50U
#define APP_CFG_DISP_USB_FULL_HOLD_TICKS      500U

#define APP_CFG_PORTSCAN_USB_PRESENT_MV       500U
#define APP_CFG_PORTSCAN_USB_DEBOUNCE_TICKS   10U
#define APP_CFG_PORTSCAN_KEY_DEBOUNCE_TICKS   2U
#define APP_CFG_PORTSCAN_KEY_LONG_TICKS       200U
#define APP_CFG_PORTSCAN_KEY_CLEAR_TICKS      30U
#define APP_CFG_PORTSCAN_KEY_RELEASE_TICKS    1U
#define APP_CFG_PORTSCAN_OUT_MODE_MAX         19U
#define APP_CFG_PORTSCAN_OUT_MODE_RESET       7U

#endif
