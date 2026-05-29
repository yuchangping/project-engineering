# agent.md

## 项目定位

这是一个 STM32CubeIDE / STM32F1 HAL 裸机工程。当前工程目录为 `20260510`，已有代码可以在 STM32CubeIDE 中编译运行，后续修改应以该工程为基础。

目标项目是 FSR 薄膜压力传感器报警系统：MCU 读取传感器调理电路信号，根据软件阈值判断轻压/重压，并用至少两个 LED 或 RGB LED 输出报警效果。

## 技术栈与框架

- IDE：STM32CubeIDE。
- 配置工具：CubeMX `.ioc`。
- MCU 系列：STM32F1。
- 当前工程 MCU：`STM32F103R8Tx`。
- 当前工程 HAL 宏：`STM32F103xB`、`USE_HAL_DRIVER`。
- 固件库：STM32Cube FW_F1 V1.8.7。
- 编译器：GNU Arm Embedded / STM32CubeIDE GCC。
- 运行方式：裸机循环 + HAL 中断。
- 当前主频：HSE 8 MHz，PLL 到 72 MHz。

## 当前代码结构

- `Core/Src/main.c`：主入口，负责 HAL 初始化、时钟配置、外设初始化、主循环。
- `Core/Src/app.c`、`Core/Inc/app.h`：应用调度和压力事件状态机。
- `Core/Src/pressure_sensor.c`、`Core/Inc/pressure_sensor.h`：PA0 / ADC1_IN0 压力采样和滤波。
- `Core/Src/alarm.c`、`Core/Inc/alarm.h`：RGB 报警输出和保持时间。
- `Core/Src/gpio.c`、`Core/Inc/main.h`：CubeMX 生成的 GPIO 初始化和引脚宏。
- `Core/Src/tim.c`：TIM2 初始化。
- `Core/Src/stm32f1xx_it.c`：中断入口。
- `Core/Src/smg.c`、`Core/Inc/smg.h`：数码管驱动，使用 74HC595 和 74HC138。
- `Drivers/`：ST HAL/CMSIS 代码，通常不手改。
- `Debug/`：构建产物，通常不手改、不作为业务源码。

## 代码风格约定

- 保留 CubeMX 生成文件中的 `/* USER CODE BEGIN */` 和 `/* USER CODE END */` 区域。
- 手写业务代码优先放在 `USER CODE` 区域，避免下次从 `.ioc` 重新生成时被覆盖。
- 新增业务模块优先使用 `.c/.h` 分离，例如 `app.c`、`pressure_sensor.c`、`alarm.c`。
- `main.c` 尽量只做初始化和调度，不堆大量业务细节。
- 使用 HAL API，除非确有必要，不直接操作寄存器。
- 命名尽量清晰，模块函数建议使用前缀，例如 `PressureSensor_`、`Alarm_`、`App_`。
- 全局变量尽量限制在模块内部，用 `static` 修饰。
- 中断回调中只做短操作，不做长延时、复杂计算或大量显示刷新。
- 延时优先用非阻塞计时逻辑；短脉冲时序可以使用现有 `HAL_Delay_Us_Soft()`。

## 已知引脚和外设

当前工程引脚：

- `PC0-PC7`：LED0-LED7 输出。
- `PA0`：WK_UP 输入，下拉。
- 当前应用启动时会把 `PA0 / WK_UP` 重新配置为模拟输入，用作 `ADC1_IN0` 压力采样。
- `PC8`：KEY0 输入，上拉。
- `PC9`：KEY1 输入，上拉。
- `PD2`：KEY2 输入，上拉。
- `PC10-PC12`：74HC138 地址线。
- `PB3`：74HC595 数据线。
- `PB4`：74HC595 锁存时钟。
- `PB5`：74HC595 移位时钟。
- `PA13/PA14`：SWD 下载调试，不要改成普通 IO。

当前 TIM2：

- `Prescaler = 36000-1`
- `Period = 1000-1`
- 当前中断周期约 1 秒。
- 当前主程序不再启动 TIM2 中断，`HAL_TIM_PeriodElapsedCallback()` 不执行业务逻辑。

当前应用参数：

- 压力采样周期：`20 ms`。
- ADC 滤波：16 次均值。
- 轻压阈值：`1200`。
- 重压阈值：`2400`。
- 释放滞回：`80`。
- 报警保持时间：`2000 ms`。
- 实物芯片：`STM32F103C8T6`。
- RGB-R：`PB0`。
- RGB-G：`PB1`。
- RGB-B：`PB10`。
- RGB-D：默认接 GND，代码按共阴 RGB 处理。
- 轻报警：绿色。
- 重报警：红色。

## 已知陷阱

- 器件清单写的是 `STM32F103C8T6`，但当前工程是 `STM32F103R8T6`。改接线或改 `.ioc` 前必须确认真实芯片和封装。
- 实物已确认为 C8T6，常见 C8T6 最小系统板不一定有当前工程使用的 `PC0-PC12` 和 `PD2` 引脚，不要直接照原 R8T6 引脚表接线。
- 当前代码使用 `PA0 / ADC1_IN0`，会覆盖原 `WK_UP` 按键功能。
- 如果需要“程序控制报警阈值”，应使用 ADC 读取模拟量；只用 LM393 数字输出时，阈值主要由模块电位器决定。
- FSR 需要分压或运放调理，不能把裸传感器两端随意接到 ADC 当稳定电压源。
- STM32F103 ADC 输入电压不要超过 3.3 V。
- 所有模块必须与 MCU 共地。
- RGB LED 模块默认按共阴处理。若实物是共阳，修改 `alarm.c` 中 `RGB_COMMON_CATHODE` 为 `0U`。
- 现有 `smg.c` 段码表标注为共阴数码管，若硬件不同需要调整段码或取反。
- 当前 `.ioc` 没有生成 HAL ADC 文件；`pressure_sensor.c` 直接使用 STM32F1 寄存器初始化 ADC1。以后若从 CubeMX 增加 ADC 并生成 `adc.c`，不要重复初始化 ADC1。
- 不要手改 `Debug/` 下的构建产物。
- 不要删除或破坏 CubeMX 的用户代码标记。

## 关键指令

优先使用 STM32CubeIDE 图形界面执行：

- 打开工程：导入或打开 `20260510`。
- 清理工程：`Project > Clean`。
- 编译工程：`Project > Build Project`。
- 下载调试：使用已有 Debug 配置或重新生成对应 ST-LINK/CMSIS-DAP 配置。

命令行辅助检查：

```powershell
rg --files
```

```powershell
Get-ChildItem -Force
```

如果 STM32CubeIDE 的 Makefile 环境已正确配置，可在工程目录尝试：

```powershell
make -C Debug
```

注意：自动生成的 `Debug/makefile` 可能包含旧电脑上的绝对路径，命令行构建失败时优先用 STM32CubeIDE 重新生成工程构建文件。

## 修改优先级

1. 先确认实际 MCU 型号和引脚资源。
2. 再确认传感器调理方案，是 ADC 模拟采样还是 LM393 数字输入。
3. 先单独测 LED。
4. 再单独测 ADC。
5. 最后联调阈值和报警保持时间。

## 不应写入本文件的内容

- 某一次临时需求。
- 某次已经完成的任务记录。
- 经常变化的阈值实验数据。
- 长篇第三方芯片手册或教程原文。
- 与项目无关的通用 STM32 教程。
- 一次性调试日志。
