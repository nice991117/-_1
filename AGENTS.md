# Repository Guidelines

## Project Structure & Module Organization
This repository is a Keil MDK firmware project for the `MS32C001x4` target. Application code lives in `Src/` and `User/`, with shared headers in `Inc/`. Vendor and platform code is under `Drivers/` and should only be changed when updating the BSP or HAL. Archived or unused modules are kept in `legacy/unused-source/` rather than mixed back into active code. Keil project files are in `MDK-ARM/`; `MDK-ARM/Objects/` and `MDK-ARM/Listings/` are generated outputs such as `Project.axf`, `Project.hex`, and `Project.map`.

## Build, Test, and Development Commands
Use Keil uVision/UV4 with the checked-in project file:

```powershell
UV4.exe -b MDK-ARM\Project.uvprojx -t "Project"
```

This rebuilds the firmware and regenerates `MDK-ARM/Objects/Project.hex`. For IDE work, open `MDK-ARM/Project.uvprojx` in Keil MDK 5.x and build or download from there. Before committing, inspect source changes with:

```powershell
git status --short
git diff -- Src User Inc
```

## Coding Style & Naming Conventions
Match the style of the file you touch. Existing C code generally uses opening braces on the next line, uppercase macros, and paired module names such as `gpio.c`/`gpio.h` and `Disp.c`/`Disp.h`. Keep hardware-specific comments next to the relevant register or pin logic. No formatter is configured, so avoid reformatting unrelated code. Prefer edits in `Src/`, `User/`, and `Inc/` instead of vendor files in `Drivers/`.

## Testing Guidelines
There is no automated unit-test suite in this repository. Every change should compile cleanly in Keil and be smoke-tested on the target board. Record the exact board, firmware image, and manual checks performed, such as GPIO output, display behavior, ADC readings, sleep or wake flow, and power sequencing.

## Commit & Pull Request Guidelines
Git history is sparse and uses short summary subjects. Keep commit titles short, specific, and focused on one change. Pull requests should describe the affected modules, the target hardware used for validation, and the manual test evidence. Include screenshots, scope captures, or logs when the change affects timing, display output, or board-level behavior.

## Generated Files
Do not hand-edit `MDK-ARM/Objects/`, `MDK-ARM/Listings/`, or other generated IDE state unless the change intentionally updates build artifacts. Treat `Project.uvoptx` and `Project.uvguix.*` as local IDE state and avoid committing incidental changes from them.
