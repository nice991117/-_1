# Active Modules

## Build Entry
- Keil project: `MDK-ARM/Project.uvprojx`
- Target: `Project`
- Command-line build:
  - `C:\Keil_v5\UV4\UV4.exe -b MDK-ARM\Project.uvprojx -t Project`

## Source Layout
### `Src/`
- `main.c`: minimal MCU entry; calls `App_Init()` then `App_Run()`.
- `app.c`: top-level application init and run orchestration, including startup recovery and foreground dispatch.
- `app_tasks.c`: periodic task dispatch for 1 ms, 10 ms, and 100 ms work.
- `boot_data.c`: retained boot data handling.
- `gpio.c`, `adc.c`, `pwr.c`, `time.c`, `Lptim.c`, `delay.c`: low-level drivers and timing helpers.
- `ms32c001_it.c`: interrupt handlers.

### `User/`
- `out.c`: output/load control.
- `Disp.c`: display state, warning UI, and segment scan logic.
- `portscan.c`: key, microphone, USB, and load-detect scanning.
- `baterry.c`: battery voltage, level, and charge handling.
- `Sleep.c`: sleep entry and wakeup configuration.

### `Inc/`
- `app.h`: public application entry.
- `base_types.h`: shared fixed-width aliases such as `u8`, `u16`, and `u32`.
- Legacy public headers remain here when they participate in the current build.

## Archived Code
- Duplicate or inactive implementations are stored under `legacy/unused-source/`.
- Archived files are not part of the Keil target and should not be edited for active fixes.
- The unused flash helper pair `User/FLASH.c` and `User/FLASH.h` has been archived there as well.
- The unused legacy scan header `Inc/Scan.h` has also been archived because the active build uses `User/portscan.h`.
- The empty legacy header `Inc/data.h` has been archived as well because it is no longer referenced by the active build.

## Refactor Notes
- Earlier thin framework slices such as `app_foreground`, `app_hw`, `app_startup`, and the unused `app_state` cache have been collapsed or removed after their orchestration value dropped below their code-size and maintenance cost.
- The temporary `app_internal.h` boundary has also been collapsed back into `user.h` after it stopped providing useful separation.
- The active framework keeps only meaningful orchestration layers; business logic still lives in the existing `User/` modules until each module is refactored internally.
- Keil-generated files under `MDK-ARM/Objects/` and `MDK-ARM/Listings/` plus local IDE state such as `Project.uvoptx` and `Project.uvguix.*` are now ignored and no longer part of normal source-history review.
