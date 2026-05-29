# Keil5 打开下载测试指导

## 1. 使用哪个工程

现在使用 Keil5，不再使用 STM32CubeIDE。

Keil5 工程文件位置：

```text
20260510/MDK-ARM/20260510.uvprojx
```

双击这个文件即可用 Keil uVision5 打开。

## 2. 目标硬件

目标芯片：

```text
STM32F103C8T6
```

当前代码引脚：

| 功能 | 引脚 |
| --- | --- |
| 压力传感器模拟输入 | PA0 / ADC1_IN0 |
| RGB-R | PB0 |
| RGB-G | PB1 |
| RGB-B | PB10 |
| RGB-D | GND，默认按共阴公共端处理 |
| SWDIO | PA13 |
| SWCLK | PA14 |
| GND | GND |

默认按共阴 RGB 处理：`D` 接 GND，`R/G/B` 输入高电平时对应颜色点亮。

## 3. Keil5 环境要求

需要安装：

- Keil uVision5
- ARM Compiler 5 或兼容的 MDK 编译器
- STM32F1xx Device Family Pack

如果打开工程时提示缺少芯片包：

1. 打开 Keil Pack Installer。
2. 搜索 `STM32F103C8`。
3. 安装 `Keil::STM32F1xx_DFP`。

## 4. 打开工程

步骤：

1. 打开 Keil uVision5。
2. 选择 `Project > Open Project`。
3. 选择：

```text
20260510/MDK-ARM/20260510.uvprojx
```

4. 左侧 Project 窗口应看到这些分组：
   - `Startup`
   - `Application`
   - `HAL_Driver`

## 5. 编译

点击 Keil 工具栏的 `Build`，或按 `F7`。

编译通过标准：

- Build Output 中显示 `0 Error(s)`。
- 生成 hex 文件：

```text
20260510/MDK-ARM/Objects/20260510.hex
```

这个 `.hex` 就是 Keil5 下最终可以烧录的文件。

## 6. 下载设置

### 6.1 使用 ST-LINK

1. 点击 `Options for Target`。
2. 打开 `Debug` 页。
3. 选择 `ST-Link Debugger`。
4. 点击 `Settings`。
5. Port 选择 `SW`。
6. 确认能识别到芯片。

### 6.2 Flash Download 设置

在 `Options for Target > Utilities`：

- 勾选 `Use Target Driver for Flash Programming`。
- 选择 `ST-Link Debugger`。

在 `Settings > Flash Download`：

- 勾选 `Erase Sectors` 或 `Erase Full Chip`。
- 勾选 `Program`。
- 勾选 `Verify`。
- 勾选 `Reset and Run`。
- Flash Algorithm 选择类似：

```text
STM32F10x Medium-density Flash
```

如果没有这个算法，点击 `Add` 添加。

## 7. 下载程序

下载前确认：

- `BOOT0 = 0`
- ST-LINK 与开发板共地
- SWDIO 接 PA13
- SWCLK 接 PA14
- 开发板正常供电

点击 Keil 工具栏的 `Download` 按钮，或按：

```text
F8
```

下载成功后，程序会运行。

## 8. 最终烧录文件

Keil5 生成并烧录的文件是：

```text
20260510/MDK-ARM/Objects/20260510.hex
```

如果对方使用 Keil 直接下载，点 `Download` 即可，不需要手动选择 hex。

如果对方使用 STM32CubeProgrammer 或其他烧录工具，就选择上面的 `.hex` 文件。

## 9. 硬件接线

### 9.1 压力传感器

| 模块 | STM32F103C8T6 |
| --- | --- |
| FSR/LM358 模拟输出 | PA0 |
| VCC | 3.3V |
| GND | GND |

PA0 输入电压必须在 0 到 3.3V。

### 9.2 RGB 报警灯

| RGB 模块 | STM32F103C8T6 | 说明 |
| --- | --- | --- |
| R | PB0 | 红色通道 |
| G | PB1 | 绿色通道 |
| B | PB10 | 蓝色通道，当前预留/默认不用 |
| D | GND | 默认按共阴公共端处理 |

当前报警颜色：

| 状态 | RGB 效果 |
| --- | --- |
| 默认 | 熄灭 |
| 轻压 | 绿色 |
| 重压 | 红色 |

如果你的 RGB 模块是共阳，`D` 要接 3.3V，并把 `Core/Src/alarm.c` 里的 `RGB_COMMON_CATHODE` 改成 `0U`。

## 10. 功能测试

### 10.1 默认状态

上电或下载后：

- PB0 对应 LED 熄灭。
- PB1 对应 LED 熄灭。
- PB10 对应蓝色通道熄灭。

### 10.2 轻压测试

轻轻按压 FSR：

- RGB 亮绿色。
- 约 2 秒后熄灭。

### 10.3 重压测试

较用力按压 FSR：

- RGB 亮红色。
- 约 2 秒后熄灭。

### 10.4 重复触发测试

按住不放：

- 不应快速重复乱闪。

松开后再次按压：

- 应能再次触发报警。

## 11. 阈值调整

阈值文件：

```text
20260510/Core/Src/app.c
```

当前阈值：

```c
#define APP_LIGHT_THRESHOLD           1200U
#define APP_HEAVY_THRESHOLD           2400U
```

如果轻压不亮，降低 `APP_LIGHT_THRESHOLD`。

如果太容易误触发，提高 `APP_LIGHT_THRESHOLD`。

如果重压不亮红色，降低 `APP_HEAVY_THRESHOLD`。

如果轻压就亮红色，提高 `APP_HEAVY_THRESHOLD`。

每次修改阈值后：

1. 保存文件。
2. 重新 Build。
3. 重新 Download。

## 12. 注意事项

- 不要使用 `20260510.ioc` 重新生成代码。
- Keil 工程已经在 `MDK-ARM` 目录下配置好。
- CubeIDE 工程文件可以保留，但现在不用它。
- `Core/Startup/startup_stm32f103r8tx.s` 是 CubeIDE/GCC 启动文件，Keil 不使用它。
- Keil 使用的是 `MDK-ARM/startup_stm32f103xb.s`。
- Keil 使用的是 `MDK-ARM/20260510.sct`。
