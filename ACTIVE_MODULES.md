# Active Modules

## Build Entry
- Keil project: `MDK-ARM/Project.uvprojx`
- Target: `Project`
- Command-line build:
  - `C:\Keil_v5\UV4\UV4.exe -b MDK-ARM\Project.uvprojx -t Project`

## Source Layout
### `Src/`
- `main.c`: minimal MCU entry; calls `App_Init()` then `App_Run()`.
- `app.c`: top-level application init and run orchestration.
- `app_foreground.c`: foreground dispatch; calls output and warning display handlers directly.
- `app_tasks.c`: periodic task dispatch for 1 ms, 10 ms, and 100 ms work.
- `app_hw.c`: hardware initialization orchestration.
- `app_startup.c`: startup recovery and retained-state restore.
- `app_state.c`: centralized runtime state tracking.
- `boot_data.c`: retained boot data handling.
- `gpio.c`, `adc.c`, `pwr.c`, `time.c`, `Lptim.c`, `delay.c`: low-level drivers and timing helpers.
- `ms32c001_it.c`: interrupt handlers.

### `User/`
- `out.c`: output/load control.
- `Disp.c`: display state, warning UI, and segment scan logic.
- `portscan.c`: key, microphone, USB, and load-detect scanning.
- `baterry.c`: battery voltage, level, and charge handling.
- `Sleep.c`: sleep entry and wakeup configuration.
- `FLASH.c`: flash read/write helpers.

### `Inc/`
- `app.h`: public application entry.
- `app_internal.h`: internal include boundary for new framework files.
- `base_types.h`: shared fixed-width aliases such as `u8`, `u16`, and `u32`.
- Legacy public headers remain here when they participate in the current build.

## Archived Code
- Duplicate or inactive implementations are stored under `legacy/unused-source/`.
- Archived files are not part of the Keil target and should not be edited for active fixes.

## Refactor Notes
- Thin forwarding modules such as `app_output.c` and `app_scan.c` were removed to avoid unnecessary call depth.
- The active framework keeps only meaningful orchestration layers; business logic still lives in the existing `User/` modules until each module is refactored internally.
- Keil-generated files already tracked by Git may still appear modified after builds. `.gitignore` only prevents new untracked generated files.
