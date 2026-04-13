# Active Modules

## Build Baseline
- Build entry: `MDK-ARM/Project.uvprojx`
- Target: `Project`
- Verified command:
  - `C:\Keil_v5\UV4\UV4.exe -r MDK-ARM\Project.uvprojx -t Project`
- Latest verified result:
  - `0 Error(s), 0 Warning(s)`
  - `Code=13912 RO-data=848 RW-data=16 ZI-data=1180`

## Active Source Layout
### `Src/`
- `main.c`: minimal MCU entry, calls `App_Init()` then `App_Run()`.
- `app.c`: startup restore and main foreground orchestration.
- `app_tasks.c`: 1 ms / 10 ms / 100 ms service dispatch.
- `boot_data.c`: retained SRAM boot data access.
- `gpio.c`, `adc.c`, `pwr.c`, `time.c`, `Lptim.c`, `delay.c`: low-level drivers and timing helpers.
- `ms32c001_it.c`: IRQ handlers and timer tick fan-out.

### `User/`
- `out.c`: output start, protection, duty control, and stop handling.
- `Disp.c`: warning UI, charge display, and segment scan driver.
- `portscan.c`: key, microphone, USB, and heat/load scan logic.
- `baterry.c`: battery voltage, level, and charge-state processing.
- `Sleep.c`: stop entry, wake-source setup, and wake recovery.

### `Inc/`
- Public headers for the active modules above.
- `user.h` is now a legacy compatibility umbrella header and should not be used by new active modules.

## Current Architecture Notes
- Active code is split into three coarse layers:
  - hardware and IRQ base in `Src/`
  - product behavior in `User/`
  - cross-module contracts in `Inc/`
- The active build no longer depends on `user.h` from any `.c` file under `Src/` or `User/`.
- Several file-local helpers were tightened to `static` to reduce exported surface without changing behavior.
- Display dead events and other zero-reference dead code have been removed where verified safe.

## Archived / Inactive Code
- Historical or duplicate implementations live under `legacy/unused-source/`.
- Archived code is not part of the active Keil target and should not be used as the source of truth.

## Recent Refactor Checkpoints
- `be72f12`: removed dead display events and narrowed low-level includes.
- `c71f0b7`: reduced exported internal symbols in display and sleep modules.
- `9790447`: removed active `.c -> user.h` umbrella-header dependency.
- `0eb405f`: marked `Inc/user.h` as a compatibility-only umbrella header.
