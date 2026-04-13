# Active Modules

## Build Baseline
- Build entry: `MDK-ARM/Project.uvprojx`
- Target: `Project`
- Verified command:
  - `C:\Keil_v5\UV4\UV4.exe -r MDK-ARM\Project.uvprojx -t Project`
- Latest verified result:
  - `0 Error(s), 0 Warning(s)`
  - `Code=13636 RO-data=848 RW-data=16 ZI-data=1180`

## Active Source Layout
### `Src/`
- `main.c`: minimal MCU entry, calls `App_Init()` then `App_Run()`.
- `app.c`: startup restore and foreground orchestration.
- `app_tasks.c`: compact 1 ms / 10 ms / 100 ms dispatch path.
- `boot_data.c`: retained SRAM boot-data access.
- `gpio.c`, `adc.c`, `pwr.c`, `time.c`, `Lptim.c`, `delay.c`: low-level peripheral and timing support.
- `ms32c001_it.c`: IRQ handlers, PWM tick handling, and system time fan-out.

### `User/`
- `out.c`: output start, protection, duty control, and stop path.
- `Disp.c`: warning UI, charging display, breath effect, and segment scan.
- `portscan.c`: key, mic, USB, and heat/load scan.
- `baterry.c`: battery voltage, level, and charge-state processing.
- `Sleep.c`: stop entry, wake-source setup, and wake recovery.

### `Inc/`
- Public headers for active modules.
- `user.h` remains a legacy compatibility umbrella header and is not used by active `.c` files.

## Current Architecture Notes
- The active codebase is still split into three coarse layers:
  - `Src/`: hardware, startup, IRQ, and timing base
  - `User/`: product behavior and protection logic
  - `Inc/`: cross-module contracts
- The project currently uses a lightweight hybrid state-machine style:
  - explicit event state in `Disp.c` / `Disp.h`
  - task-bit state in `portscan.c` / `portscan.h`
  - conditional implicit state flow in `out.c` and `Sleep.c`
- This is intentional for the current MCU class: it keeps code size and timing risk lower than a heavier table-driven framework.
- Recent refactor work focused on:
  - centralizing stable tunables into `app_config.h`
  - shrinking single-use wrapper helpers
  - reducing dead assignments and dead code
  - preserving behavior while lowering code size

## Archived / Inactive Code
- Historical or duplicate implementations live under `legacy/unused-source/`.
- Archived code is not part of the active Keil target and should not be treated as source of truth.

## Recent Refactor Checkpoints
- `8cd1d52`: centralized display timing and oil-threshold constants.
- `4bb7650`: unified system activity hold-time entry.
- `bcd76ac`: named port-scan task bits and debounce constants.
- `4cb96ca`: centralized output startup and sampling timing constants.
- `80e3427`: consolidated battery level sync and charge-up actions.
- `2e467af`: centralized system tick divider constants.
- `2042bc2`: inlined display warning pre-processing helpers.

