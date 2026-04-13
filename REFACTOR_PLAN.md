# 项目重构实施计划

## 1. 当前基线
- 基线提交：`1f46ff0`（2026-04-10）
- 当前工作区状态：干净
- 主构建入口：`MDK-ARM/Project.uvprojx`
- 目标芯片：`MS32C001x4`
- 当前有效源码范围：
  - `Src/`：系统初始化、中断、底层驱动入口
  - `User/`：应用逻辑、显示、电池、输出、休眠
  - `Inc/`：公共头文件
  - `Drivers/`：厂商 BSP / HAL

## 2. 当前已确认的问题
### 高风险
- `Inc/user.h` 中 `u16` 定义错误，当前实际为 `unsigned int`，会影响结构体布局和变量宽度。
- 中断与主循环共享状态大量缺少 `volatile`，包括 `SysInfo`、唤醒标志、输出控制标志等。
- ADC 和部分等待逻辑存在无超时阻塞，异常时可能卡死主循环。
- 电池电压计算缺少除零保护。

### 结构问题
- 工程内存在重复实现和未接入构建的平行文件，如 `User/ADC.c`、`User/GPIO.c`、`Src/Scan.c`。
- `Inc/typedef.h` 与 `User/typedef.h` 存在冲突映射，容易误改。
- 生成文件、IDE 状态文件与源码混杂，review 噪音高。

## 3. 分阶段推进
### 阶段 0：冻结基线
目标：确认唯一构建入口、唯一真源码范围、当前可回退版本。
验收：基线提交已确认，重构路线已落地文档。

### 阶段 1：修复运行风险
目标：先消除明显不稳定因素，不做大规模结构调整。
范围：
- 标准化基础类型
- 修复 ISR 共享变量声明
- 给 ADC / 忙等待补超时
- 补除零保护和边界保护
验收：
- Keil 可正常编译
- 不新增功能，仅提升稳定性
- 每项改动能说明对应风险来源

### 阶段 2：清理代码源头
目标：收口重复文件和冲突头文件，只保留唯一主线。
范围：
- 明确参与构建与不参与构建的文件
- 统一 `typedef.h` / 端口映射来源
- 归档或移除历史残留实现
验收：开发者可以明确知道“改哪个文件才会生效”。

当前进展：
- 已将未参与当前 Keil 目标构建、且与主线重复或明显残留的文件归档到 `legacy/unused-source/`
- 已消除活动包含路径中的重复头文件名冲突
- 已补充 `ACTIVE_MODULES.md`，用于标记当前活动源码范围与构建入口
- 已新增 `.gitignore`，约束后续新产生的构建产物和本地 IDE 状态文件
- 归档后已通过一次 Keil 构建验证

### 阶段 3：重建模块边界
目标：把驱动、服务、业务流程分层。
范围：
- 精简 `main.c`
- 拆分显示、按键、电池、输出、休眠接口
- 减少 `user.h` 式总包头依赖
验收：主流程可读，模块职责清楚，跨模块依赖下降。

### 阶段 4：抽离状态机
目标：明确系统状态与状态迁移。
范围：
- 定义系统状态枚举
- 统一状态切换入口
- 限制全局标志随意修改
验收：开机、空闲、输出、充电、故障、休眠等状态可追踪。

### 阶段 5：配置集中化
目标：让硬件映射、阈值、时序参数从业务逻辑中分离。
范围：
- 建立 `board_config`、`app_config` 等配置头文件
- 收敛魔法数字
验收：改板级参数不需要全局搜索源码。

### 阶段 6：工程规范收尾
目标：补齐长期维护能力。
范围：
- 增加 `.gitignore`
- 约束生成物提交策略
- 补充测试清单和版本记录
验收：日常开发、联调、发布有固定流程可遵循。

## 4. 执行规则
- 每个阶段单独提交，避免把结构调整和功能修复混在一起。
- 每次修改后先检查构建，再进入下一轮。
- 不在同一阶段顺手做无关重构。
- `Drivers/` 默认不动，除非确认是厂商代码问题。

## 5. 当前下一步
下一步继续推进“阶段 2：清理代码源头”，重点处理：
- 已将 `MDK-ARM/Objects/`、`MDK-ARM/Listings/`、本地 IDE 状态文件移出版本管理，只保留源码与工程配置主线
- 准备进入阶段 3，开始梳理模块边界与主循环职责

## Phase 3 Progress
- Added `Src/app.c` and `Inc/app.h` to hold application startup and periodic dispatch.
- Added `Src/app_foreground.c` and `Inc/app_foreground.h` to separate foreground processing from app orchestration.
- Added `Src/app_hw.c` and `Inc/app_hw.h` to separate hardware init orchestration.
- Added `Src/app_startup.c` and `Inc/app_startup.h` to separate startup recovery flow.
- Added `Src/app_state.c` and `Inc/app_state.h` to centralize runtime state.
- Added `Src/app_tasks.c` and `Inc/app_tasks.h` to separate periodic task dispatch from app startup.
- Removed thin wrapper modules for legacy business entry points; `app_foreground.c` and `app_tasks.c` now call active business modules directly to reduce call depth.
- Refactored `User/out.c` internally so output start, initial load check, running heat check, smoke timeout, and duty update are separated into private steps while keeping the public `Out_Deal()` entry.
- Refactored `User/portscan.c` USB handling so plug-in and plug-out debounce paths are isolated from the main `Port_Scan()` flow.
- Refactored `User/portscan.c` key handling so press debounce, release debounce, long press, mode change, and clear-window updates are separated into private steps.
- Centralized display event macros in `User/Disp.h` behind inline helpers while preserving existing call sites such as `Disp_Bat_Low;`.
- Checked `XinLing-MS32C001.pdf` low-power notes and fixed Stop-exit EXTI cleanup to use EXTI line masks instead of NVIC IRQ numbers.
- Refactored `User/Sleep.c` wake-source GPIO/EXTI setup through a shared internal helper, keeping the existing wake-source entry functions for readability.
- Refactored `User/Sleep.c` stop entry flow into named internal steps and replaced the LPTIM sleep `goto` with an equivalent loop.
- Refactored `User/Sleep.c` GPIO sleep setup into a shared low-power pin helper while preserving each pin's configured level, pull, and mode.
- Refactored `Src/ms32c001_it.c` wake EXTI handlers through a shared helper so all sleep wake interrupts clear flags and set the wake marker consistently.
- Refactored `Src/ms32c001_it.c` TIM14 interrupt flow into display scan, PWM update, and divider-step helpers to prepare later ISR boundary review without changing the timer cadence.
- Moved the 100ms sleep countdown update from `Src/ms32c001_it.c` into `Src/app_tasks.c` so `Sleep_Time` is maintained in foreground task dispatch instead of the timer ISR.
- Replaced the duplicated wake-source init wrappers in `User/Sleep.c` with a shared wake-source configuration table and loop.
- Split `App_Run()` and `AppForeground_Run()` into explicit foreground output, foreground display, task, and state phases so the main loop ordering is visible before moving more timing state out of the ISR.
- Split `User/out.c` foreground output flow into explicit start, run, and idle phases so smoke-time and load-stop timing can be reviewed without changing current behavior.
- Split `User/out.c` running-load handling into explicit protection and control phases so smoke timeout review is isolated from PWM duty regulation.
- Moved the 100ms smoke-time producer behind `Out_Update100msTick()` so future migration of smoke timing only changes the caller, not output-module ownership.
- Removed the now-unused `AppForeground_Run()` wrapper after `App_Run()` switched to explicit foreground output/display phases.
- Split `Src/app_tasks.c` 100ms task handling into timing maintenance and 100ms service dispatch so foreground-owned countdown state is explicit.
- Added a foreground timing-sync phase that drains pending 100ms sync ticks before `Out_Deal()`, so smoke timing is no longer updated directly inside the TIM14 ISR.
- Split `Src/app_tasks.c` into explicit timing-sync, 1ms service, 10ms display/input service, and 100ms timing/service helpers so task-layer responsibilities match the phased main loop.
- Tightened `Src/app_tasks.c` timing-sync critical section to save and restore PRIMASK instead of always re-enabling interrupts after draining pending sync ticks.
- Split `Src/app_tasks.c` 100ms services into battery and sleep helpers so task dispatch now reads by service role instead of mixed call sites.
- Replaced duplicated header-inline display event helpers with single `User/Disp.c` implementations, reducing repeated code generation across startup, output, display, and port-scan objects.
- Refactored `User/portscan.c` 10ms input service to share activity-timer refresh, USB charge-state reset, display-blocking, and heat-scan gating helpers, reducing duplicated debounce-side state handling.
- Refactored `User/Disp.c` display service to share UI map, display clear, charge blink mask, and activity-timer helpers without changing the existing display state-machine order.
- Refactored `User/baterry.c` battery service to share activity-timer refresh, USB charge-rise detection, and delayed level-commit helpers while preserving the existing charge and debounce thresholds.
- Removed thin forwarding steps from `User/out.c` so `Out_Deal()` now dispatches start, protection, duty-control, and idle-off handling directly, reducing call depth and code size on the active output path.
- Removed thin TIM14 forwarding steps from `Src/ms32c001_it.c` so display scan and 1ms/10ms/100ms flag propagation are dispatched directly from the periodic IRQ path without changing the existing tick cadence.
- Collapsed the now-trivial `app_foreground` module back into `Src/app.c`, removing an extra build unit and cross-file calls while keeping the foreground phase explicit in `App_Run()`.
- Flattened thin task-service forwarding steps in `Src/app_tasks.c` so the 1ms/10ms/100ms handlers dispatch watchdog, display, input, battery, sleep, and output-sync work directly while keeping the task phases explicit.
- Flattened `Src/app.c` phase wrappers into `App_Init()` and `App_Run()` and kept the phase order visible with comments instead of extra local functions.
- Folded the `AppState_IsFaultDisplayActive()` helper into `Src/app_state.c` so state evaluation stays in one place without an extra local dispatch step.
- Collapsed `app_hw` and `app_startup` into `Src/app.c`, removing two single-entry startup modules while preserving the existing init and power-restore order.
- Folded `Deal_Data()` into the startup restore path in `Src/app.c` so retained-boot data is consumed directly at init time while `boot_data.c` keeps only retained storage and the remaining shared helpers.
- Folded the single-use LPTIM clock-source helper and fail-stop handler into `Src/Lptim.c` peripheral init so low-power timer setup keeps the same behavior with less wrapper code.
- Removed unused public dead interfaces such as `lptim_init`, `lptim_start`, `AppState_Get`, and stale `main.h` declarations so the active code path and exported surface better match the current product firmware.
- Folded the single-call `APP_uDelay()` body into `APP_ConfigLptim()` so the sleep-side LPTIM restart delay remains constant but no longer needs a separate helper.
- Removed the now-unused `app_state` module and its cached enum state because it no longer had any runtime readers and was no longer contributing to product behavior.
- Removed dead display/output/power interfaces such as `Disp_SetEvent`, `Set_Breath_Num`, `Get_Out_Volt`, `option_init`, and stale header-only declarations so the exported surface matches the active firmware path more closely.
- Removed the unused `FLASH.c` module from the active Keil target and archived its source so dead flash test helpers no longer participate in the default build.
- Collapsed the now-redundant `app_internal.h` include bridge back into `user.h` so the active code keeps one fewer header indirection.
- Narrowed the active ADC interface surface by keeping single-file helpers private and dropping stale header exports that are no longer used outside `adc.c`.
- Archived the unused legacy `Inc/Scan.h` header so the active scan interface is represented by `User/portscan.h` only.
- Archived the unused empty `Inc/data.h` header so the active include surface no longer carries a no-op legacy file.
- Stopped tracking `MDK-ARM/Objects/`, `MDK-ARM/Listings/`, `Project.uvoptx`, and `Project.uvguix.*` so generated outputs and local IDE state no longer pollute normal source review.
- Kept the unused retained byte at `0x200005F4` in place but made it private to `boot_data.c`, preserving SRAM layout while removing an unnecessary public export.
- Added `Src/boot_data.c` and `Inc/boot_data.h` to isolate retained startup data handling.
- Added `Inc/base_types.h` as the shared base type definition layer.
- Reduced `Src/main.c` to `App_Init()` + `App_Run()`.
- Refactored `Src/Lptim.c` to centralize LSI/LPTIM clock setup and name LPTIM timing constants.
- Keil target was updated to compile `Src/app.c`.
- Keil target was updated to compile `Src/app_state.c`.
- Keil target was updated to compile `Src/app_tasks.c`.
- Keil target was updated to compile `Src/boot_data.c`.
- Refactor was verified with a clean Keil build.
