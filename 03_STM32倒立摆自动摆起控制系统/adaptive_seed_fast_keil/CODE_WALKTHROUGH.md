# 倒立摆工程代码梳理

本文档基于 `adaptive_seed_fast_keil` 文件夹内代码整理，重点解释实际参与 Keil 工程构建的业务代码、控制流程、参数含义和调试入口。工程中有部分中文注释因编码原因显示为乱码，本文按代码逻辑重新整理为可读说明。

## 1. 工程概览

这是一个基于 STM32F103C8T6 的倒立摆/摆杆控制工程，使用 STM32 HAL、CubeMX 生成的初始化代码和 Keil MDK 工程。

- Keil 工程文件：`MDK-ARM/WHEELTEC.uvprojx`
- CubeMX 配置：`WHEELTEC.ioc`
- 目标芯片：`STM32F103C8`
- 内核：Cortex-M3
- 主频：72 MHz，外部 8 MHz 晶振经 PLL 倍频
- 控制周期：5 ms，也就是 200 Hz，由 TIM1 更新中断触发
- 电机驱动：TIM3 CH4 输出 PWM，PB12/PB13 控制方向
- 编码器：TIM4 编码器模式，PB6/PB7
- 角度传感器：ADC1 通道 3，PA3
- 电池电压：ADC 通道 6，PA6
- OLED：软件 GPIO 驱动，PA15/PB3/PB4/PB5
- 上位机串口：USART1，PA9/PA10，波特率 128000

## 2. 目录结构

```text
adaptive_seed_fast_keil/
├─ Core/
│  ├─ Inc/                 # CubeMX/HAL 头文件、全局宏和外设声明
│  └─ Src/                 # main、GPIO、TIM、ADC、USART、中断文件
├─ BALANCE/
│  ├─ CONTROL/             # 核心控制算法：平衡、位置、摆起、捕获
│  ├─ CHECK/               # 角位移传感器安装/ADC 检查流程
│  ├─ show/                # OLED 显示与 DataScope 数据发送
│  ├─ DataScope_DP/        # 上位机 DataScope 协议打包
│  ├─ filter/              # 卡尔曼/互补滤波，当前未纳入 Keil 编译
│  ├─ MPU6050/             # MPU6050/DMP 相关，当前未纳入 Keil 编译
│  └─ DMP/                 # Invensense DMP 库，当前未纳入 Keil 编译
├─ HARDWARE/
│  ├─ KEY/                 # 按键扫描，实际参与编译
│  ├─ OLED/                # OLED 驱动，实际参与编译
│  ├─ LED/                 # LED 驱动，实际参与编译
│  ├─ ADC/ENCODER/MOTOR... # 旧版/标准库风格驱动，多数未纳入当前 Keil 构建
│  └─ NRF24L01/IIC/SPI...  # 保留模块，当前未纳入当前 Keil 构建
├─ Drivers/                # STM32 HAL/CMSIS 官方库
└─ MDK-ARM/                # Keil 工程、启动文件、编译产物
```

## 3. 实际参与编译的主要文件

从 `MDK-ARM/WHEELTEC.uvprojx` 看，当前 Keil 工程实际加入了这些业务文件：

| 分组 | 文件 | 作用 |
|---|---|---|
| Core | `Core/Src/main.c` | 程序入口、系统时钟、主循环 |
| Core | `Core/Src/gpio.c` | GPIO、外部中断、按键调 PID |
| Core | `Core/Src/adc.c` | ADC1/ADC2 初始化、角度/电压采样 |
| Core | `Core/Src/tim.c` | TIM1 控制中断、TIM3 PWM、TIM4 编码器 |
| Core | `Core/Src/usart.c` | USART1 初始化 |
| Core | `Core/Src/stm32f1xx_it.c` | 中断入口，转到 HAL 回调 |
| Hardware | `HARDWARE/KEY/key.c` | 按键扫描、单击/双击/长按识别 |
| Hardware | `HARDWARE/OLED/oled.c` | OLED 底层显示 |
| Hardware | `HARDWARE/LED/LED.C` | LED 闪烁 |
| Balance | `BALANCE/CONTROL/control.c` | 控制核心 |
| Balance | `BALANCE/show/show.c` | OLED 参数显示、串口波形发送 |
| Balance | `BALANCE/DataScope_DP/DataScope_DP.C` | DataScope 数据帧打包 |
| Balance | `BALANCE/CHECK/check.c` | 角度传感器安装检查向导 |

注意：`HARDWARE/MOTOR`、`HARDWARE/ENCODER`、`HARDWARE/ADC` 等文件夹中也有同名功能驱动，但当前 Keil 工程主要使用 `Core/Src/tim.c`、`Core/Src/adc.c`、`Core/Src/gpio.c` 内的 HAL 版本实现。

## 4. 程序启动流程

入口在 `Core/Src/main.c`。

1. `HAL_Init()` 初始化 HAL 和 SysTick。
2. `SystemClock_Config()` 配置 72 MHz 系统时钟。
3. `JTAG_Set(JTAG_SWD_DISABLE)` 关闭完整 JTAG，释放部分引脚。
4. `JTAG_Set(SWD_ENABLE)` 保留 SWD 调试接口。
5. 延时约 2 秒，等待系统稳定。
6. 初始化外设：
   - `MX_GPIO_Init()`
   - `MX_TIM3_Init()`：PWM
   - `MX_TIM4_Init()`：编码器
   - `MX_USART1_UART_Init()`：上位机通信
   - `MX_ADC_Init()`：角度与电压 ADC
   - `MX_TIM1_Init()`：5 ms 控制中断
   - `OLED_Init()`
7. 主循环反复执行：
   - `DataScope()`：向上位机发送数据
   - `Tips()`：OLED 参数显示或角度传感器安装检查
   - 等待 `delay_flag` 清零，形成约 50 ms 的显示/串口发送节奏

主循环不直接做高速控制。真正的平衡和摆起控制在 TIM1 中断回调里完成。

## 5. 控制中断流程

核心入口是 `BALANCE/CONTROL/control.c` 中的：

```c
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
```

当 `htim == &htim1` 时，每 5 ms 执行一次控制：

1. 维护 `delay_flag`，给主循环提供 50 ms 刷新节拍。
2. 读取编码器：
   - `Encoder = Read_Encoder(4);`
   - TIM4 计数值表示小车/滑块位置。
3. 读取角度 ADC：
   - `Angle_Balance = Get_Adc_Average(3, 10);`
   - ADC 通道 3，10 次平均。
4. 计算角度变化率：
   - `Get_D_Angle_Balance();`
5. 根据运行模式选择控制策略：
   - `balance_only_mode`：只做平衡保持。
   - `auto_run == 1`：自动找中位、摆起、捕获、平衡。
   - 其他：基本不输出控制。
6. 如果 `Flag_Stop == 1`，强制停车，PWM 清零。
7. 读取电池电压 `Voltage = Get_battery_volt();`
8. 调用 `Key()` 处理部分长按和自动模式切换。

## 6. 关键全局变量

这些变量大多定义在 `Core/Src/main.c` 和 `BALANCE/CONTROL/control.c`。

| 变量 | 含义 |
|---|---|
| `Flag_Stop` | 停止标志。`1` 表示停止输出，`0` 表示允许运行 |
| `delay_50` / `delay_flag` | 50 ms 显示和串口发送节拍控制 |
| `system_start` | 是否进入角位移传感器安装检查流程 |
| `tips_flag` | OLED 检查流程退出后恢复显示/中断的标志 |
| `Encoder` | TIM4 编码器当前计数，代表位置 |
| `Position_Zero` | 位置环目标零点/平衡中心 |
| `Moto` | 最终输出给电机的 PWM，有正负方向 |
| `Voltage` | 电池电压采样值，代码中按近似 0.01 V 单位显示 |
| `Angle_Balance` | 角位移传感器 ADC 值 |
| `D_Angle_Balance` | 角度变化率，来自若干采样差分后的均值滤波 |
| `Balance_KP` / `Balance_KD` | 平衡环 PD 参数 |
| `Position_KP` / `Position_KD` | 位置环 PD 参数 |
| `Menu` | OLED/按键当前选中的参数项 |
| `Amplitude1..4` | 按键每次调整 PID 的步长 |
| `auto_run` | 是否启用自动摆起流程 |
| `autorun_step0` | 找中位/准备阶段标志 |
| `autorun_step1` | 摆起/平衡阶段标志 |
| `success_flag` | 是否已经成功捕获并进入稳定平衡 |
| `swingup_center` | 摆起时使用的中心位置，默认等于 `POSITION_MIDDLE` |

## 7. 控制算法拆解

### 7.1 平衡环 `Balance()`

```c
Bias = Angle - ZHONGZHI;
D_Bias = Bias - Last_Bias;
balance = -Balance_KP * Bias - D_Bias * Balance_KD;
```

这是一个角度 PD 控制器：

- `Bias`：当前角度与直立中值的偏差。
- `D_Bias`：角度偏差的一阶差分，近似角速度。
- `Balance_KP`：角度偏差增益，越大越强烈修正角度。
- `Balance_KD`：角速度/阻尼增益，越大越抑制快速摆动。
- 输出 `balance` 是平衡环 PWM 分量。

代码默认参数：

```c
Balance_KP = 400;
Balance_KD = 400;
```

捕获阶段会改用：

```c
BALANCE_CAPTURE_KP = 380;
BALANCE_CAPTURE_KD = 285;
```

### 7.2 位置环 `Position()`

```c
Position_Least = Encoder - Position_Zero;
Position_Bias *= 0.8;
Position_Bias += Position_Least * 0.2;
Position_Differential = Position_Bias - Last_Position;
Position_PWM = Position_Bias * Position_KP + Position_Differential * Position_KD;
```

这是一个带低通滤波的位置 PD 控制器：

- `Position_Least`：当前位置与目标位置的差。
- `Position_Bias`：位置偏差滤波值，`0.8/0.2` 相当于一阶低通。
- `Position_Differential`：位置变化率近似值。
- `Position_KP`：位置偏差增益。
- `Position_KD`：位置速度/阻尼增益。
- 输出 `Position_PWM` 与平衡环输出相加。

默认参数：

```c
Position_KP = 20;
Position_KD = 300;
```

捕获阶段会改用：

```c
POSITION_CAPTURE_KP = 8;
POSITION_CAPTURE_KD = 155;
```

### 7.3 PWM 输出 `Set_Pwm()`

```c
if (moto < 0)
    BIN2 = 1, BIN1 = 0;
else
    BIN2 = 0, BIN1 = 1;
PWMB = myabs(moto);
```

- `moto` 正负决定电机方向。
- `PWMB` 是 TIM3 CH4 的 CCR 值，决定占空比。
- PWM 上限在 `Xianfu_Pwm()` 中限制为 `±6900`。
- TIM3 周期为 `7199`，所以 `6900` 已接近最大占空比。

### 7.4 自动流程总览

自动模式由 `auto_run == 1` 控制，主流程在 `Auto_run()`。

大致状态：

1. `Find_Zero()`：先把小车/滑块拉回中心附近。
2. `Auto_run_SwingUp_Pwm()`：根据宏选择摆起算法。
3. 接近上方直立区域时进入捕获控制。
4. `Capture_StateFeedback()` 或 `Balance()+Position()` 接管。
5. 成功稳定若干个周期后设置 `success_flag = 1`。
6. 若角度再次偏离过大，重新回到摆起阶段。

### 7.5 找中位 `Find_Zero()`

当 `autorun_step0 == 0` 时执行。目标是让编码器位置回到 `swingup_center` 附近，并确认摆杆处于下垂附近。

关键判断：

```c
Angle_Balance 在 ANGLE_ORIGIN ± 300
Encoder 在 swingup_center ± 80
count > 80
```

满足后：

```c
autorun_step0 = 1;
autorun_step1 = 0;
Moto = 0;
Target_Position = swingup_center - 668;
```

这表示准备结束，进入摆起阶段。

### 7.6 摆起算法选择

在 `control.h` 中通过宏选择：

```c
#define SWINGUP_USE_SINE 0
#define SWINGUP_USE_ADAPTIVE 1
```

当前启用的是自适应摆起 `Auto_run_SwingUp_Adaptive()`。如果把 `SWINGUP_USE_SINE` 设为 1，会使用正弦位置参考摆起。两者都为 0 时走 Bang-Bang 备用逻辑。

### 7.7 自适应摆起 `Auto_run_SwingUp_Adaptive()`

主要思路：

- 用 `Angle_Balance - ANGLE_ORIGIN` 表示相对下垂位置的摆角。
- 根据角度幅值 `peak_angle` 和角速度 `D_Angle_Balance` 决定电机方向与力度。
- 在幅度很小时给固定 seed PWM，帮助摆杆起摆。
- 如果长时间没有明显摆幅增长，触发 stall boost 加力。
- 通过 `pos_err = Encoder - swingup_center` 做中心位置修正，防止撞边。
- 使用 `slew_int()` 限制 PWM 单周期变化，减少输出突变。

这部分是当前工程最核心的“自动摆起”逻辑。

### 7.8 捕获与平衡接管

摆杆接近直立区后，会进入捕获逻辑：

- `SWINGUP_CAPTURE_ENTRY_WINDOW`：接近直立时开始捕获。
- `CAPTURE_LOCK_ANGLE_WINDOW`：足够接近直立，开始计数确认。
- `CAPTURE_LOCK_DANGLE_MAX`：角速度不能太大，否则不认为稳定。
- `SWINGUP_CAPTURE_COUNT`：连续满足多少个控制周期后认为捕获成功。

捕获成功后进入平滑混合：

```c
SWINGUP_BLEND_TIME_S = 0.35f
```

在约 0.35 秒内从摆起 PWM 平滑过渡到状态反馈/平衡控制，避免控制突变。

### 7.9 边界保护

位置范围由这些宏定义：

```c
POSITION_MIDDLE = 7925
POSITION_LIMIT_MIN = 5900
POSITION_LIMIT_MAX = 9900
POSITION_LIMIT_MARGIN = 500
```

当编码器接近边界时：

- `Track_Wall_Limit()` 会给一个远离边界的 PWM 下限/上限。
- 若摆杆未直立且位置已接近边界，进入 `boundary_recover_state`，先用 `Position_PID()` 把位置拉回 `POSITION_MIDDLE` 附近，再重新摆起。

## 8. `control.h` 参数说明

### 8.1 基准值与控制周期

| 参数 | 当前值 | 含义 |
|---|---:|---|
| `PI` | 3.14159265 | 圆周率，当前核心控制中基本未使用 |
| `ZHONGZHI` | 3100 | 直立平衡 ADC 中值，`Balance()` 使用 |
| `FILTERING_TIMES` | 4 | 角度变化率均值滤波窗口长度 |
| `CONTROL_TS` | 0.005f | 控制周期，单位秒，对应 5 ms |

### 8.2 位置与角度参考

| 参数 | 当前值 | 含义 |
|---|---:|---|
| `POSITION_MIDDLE` | 7925 | 轨道/编码器中心位置 |
| `POSITION_LIMIT_MIN` | 5900 | 左/小方向位置边界 |
| `POSITION_LIMIT_MAX` | 9900 | 右/大方向位置边界 |
| `POSITION_LIMIT_MARGIN` | 500 | 边界保护提前量 |
| `ANGLE_ORIGIN` | 1020 | 摆杆自然下垂时 ADC 基准 |
| `ANGLE_MIDDLE` | 3100 | 摆杆直立时 ADC 基准 |

注意：`ANGLE_ORIGIN` 对应下垂，`ANGLE_MIDDLE`/`ZHONGZHI` 对应直立。安装检查流程要求下垂时 ADC 在约 `1010~1030`。

### 8.3 摆起目标与刹车

| 参数 | 当前值 | 含义 |
|---|---:|---|
| `SWINGUP_TARGET_WINDOW` | 200 | 接近目标角度窗口 |
| `SWINGUP_TARGET_DANGLE_MAX` | 150 | 接近目标时允许/判断的角速度阈值 |
| `SWINGUP_USE_BRAKE` | 0 | 是否启用顶部刹车逻辑 |
| `SWINGUP_TOP_BRAKE_WINDOW` | 880 | 顶部附近刹车角度窗口 |
| `SWINGUP_TOP_BRAKE_DANGLE` | 240 | 顶部刹车角速度阈值 |
| `SWINGUP_TOP_BRAKE_PWM_LIMIT` | 5200 | 顶部刹车输出限幅 |

当前 `SWINGUP_USE_BRAKE = 0`，所以普通刹车逻辑关闭，但顶部附近仍可能使用状态反馈限幅。

### 8.4 正弦摆起参数

当前未启用，因为 `SWINGUP_USE_SINE = 0`。

| 参数 | 当前值 | 含义 |
|---|---:|---|
| `SWINGUP_SINE_A_COUNTS` | 800.0 | 正弦参考位置振幅，单位编码器计数 |
| `SWINGUP_SINE_TAU_S` | 1.2 | 振幅包络增长时间常数 |
| `SWINGUP_SINE_OMEGA_RAD_S` | 6.0 | 正弦角频率，rad/s |
| `SWINGUP_SINE_KP` | 6.0 | 追踪正弦位置的比例增益 |
| `SWINGUP_SINE_KD` | 180.0 | 追踪正弦位置的微分增益 |
| `SWINGUP_SINE_PWM_LIMIT` | 6500 | 正弦摆起 PWM 限幅 |

### 8.5 自适应摆起参数

当前启用，因为 `SWINGUP_USE_ADAPTIVE = 1`。

| 参数 | 当前值 | 含义 |
|---|---:|---|
| `SWINGUP_ADAPTIVE_PWM_MIN` | 4800 | 自适应摆起最小有效 PWM |
| `SWINGUP_ADAPTIVE_PWM_MAX` | 6900 | 自适应摆起最大 PWM |
| `SWINGUP_ADAPTIVE_SEED_PWM` | 5500 | 小摆幅起摆时的种子 PWM |
| `SWINGUP_ADAPTIVE_SEED_TICKS` | 80 | 种子方向切换周期，80 个控制周期约 0.4 s |
| `SWINGUP_ADAPTIVE_PWM_SLEW` | 700 | 单个控制周期 PWM 最大变化量 |
| `SWINGUP_ADAPTIVE_SAFE_MARGIN` | 650 | 靠近边界时进入回中保护的安全余量 |
| `SWINGUP_ADAPTIVE_HALF_RANGE` | 2100 | 相对中心允许摆起活动的半范围 |
| `SWINGUP_ADAPTIVE_CENTER_PWM` | 5000 | 越界回中保护时基础 PWM |
| `SWINGUP_ADAPTIVE_CENTER_KP` | 1.20 | 摆起时位置回中比例修正 |
| `SWINGUP_ADAPTIVE_CENTER_KD` | 45.0 | 摆起时位置速度修正 |
| `SWINGUP_ADAPTIVE_CENTER_CORR_LIMIT` | 2600 | 中心修正最大幅值 |
| `SWINGUP_ADAPTIVE_CENTER_CORR_TOP_LIMIT` | 1200 | 接近顶部时中心修正限幅 |
| `SWINGUP_STARTUP_BOOST_TICKS` | 220 | 启动增强持续周期，约 1.1 s |
| `SWINGUP_STARTUP_SEED_TICKS` | 36 | 启动阶段方向切换周期，约 0.18 s |
| `SWINGUP_STARTUP_BOOST_PWM` | 5900 | 启动增强 PWM |
| `SWINGUP_STALL_CHECK_TICKS` | 120 | 停滞检测周期，约 0.6 s |
| `SWINGUP_STALL_MIN_PEAK_GAIN` | 70 | 摆幅增长低于该值认为可能停滞 |
| `SWINGUP_STALL_BOOST_TICKS` | 100 | 停滞增强持续周期，约 0.5 s |
| `SWINGUP_STALL_BOOST_PWM` | 6500 | 停滞增强 PWM |
| `SWINGUP_STALL_PEAK_LIMIT` | 1950 | 摆幅低于该阈值才触发停滞增强 |

调参直觉：

- 摆不起来：优先略增 `SWINGUP_ADAPTIVE_SEED_PWM`、`SWINGUP_STARTUP_BOOST_PWM` 或 `SWINGUP_ADAPTIVE_PWM_MIN`。
- 撞边严重：减小 `SWINGUP_ADAPTIVE_PWM_MAX`，或增大中心修正 `SWINGUP_ADAPTIVE_CENTER_KP/KD`，也可减小 `SWINGUP_ADAPTIVE_HALF_RANGE`。
- 输出太猛、机械冲击大：减小 `SWINGUP_ADAPTIVE_PWM_SLEW` 或 `SWINGUP_ADAPTIVE_PWM_MAX`。

### 8.6 捕获与平衡接管参数

| 参数 | 当前值 | 含义 |
|---|---:|---|
| `SWINGUP_CAPTURE_ANGLE_WINDOW` | 520 | 捕获角度窗口，代码中保留 |
| `SWINGUP_CAPTURE_DANGLE_MAX` | 520 | 捕获角速度阈值，代码中保留 |
| `SWINGUP_CAPTURE_COUNT` | 8 | 连续满足捕获条件的周期数 |
| `SWINGUP_CAPTURE_ENTRY_WINDOW` | 980 | 进入捕获逻辑的直立附近窗口 |
| `SWINGUP_CAPTURE_EXIT_WINDOW` | 1500 | 超出该窗口认为捕获失败或退出 |
| `SWINGUP_CAPTURE_EXIT_COUNT` | 12 | 连续超出退出窗口的周期数 |
| `SWINGUP_POSITION_PWM_LIMIT` | 3600 | 捕获/平衡阶段位置环输出限幅 |
| `BALANCE_CAPTURE_KP` | 380 | 捕获阶段平衡 Kp |
| `BALANCE_CAPTURE_KD` | 285 | 捕获阶段平衡 Kd |
| `POSITION_CAPTURE_KP` | 8 | 捕获阶段位置 Kp |
| `POSITION_CAPTURE_KD` | 155 | 捕获阶段位置 Kd |
| `CAPTURE_LOCK_ANGLE_WINDOW` | 420 | 认为可以锁定的角度窗口 |
| `CAPTURE_LOCK_DANGLE_MAX` | 290 | 认为可以锁定的角速度上限 |
| `SWINGUP_BLEND_TIME_S` | 0.35 | 从摆起到平衡控制的混合时间 |
| `SWINGUP_BLEND_ABORT_ANGLE_WINDOW` | 1500 | 混合过程中偏离太大则中止 |
| `BALANCE_RESTART_ANGLE_WINDOW` | 1500 | 稳定后偏离太大准备重启摆起 |
| `BALANCE_RESTART_COUNT` | 30 | 连续偏离多少周期后重启，约 0.15 s |

### 8.7 状态反馈捕获参数

`Capture_StateFeedback()` 中使用这些参数：

| 参数 | 当前值 | 含义 |
|---|---:|---|
| `CAPTURE_STATE_K_THETA` | 24 | 角度反馈增益 |
| `CAPTURE_STATE_K_DTHETA` | 58 | 角速度反馈增益 |
| `CAPTURE_STATE_K_X` | 3 | 位置反馈增益 |
| `CAPTURE_STATE_K_DX` | 42 | 位置速度反馈增益 |
| `CAPTURE_STATE_POS_LIMIT_WIDE` | 1700 | 角度偏大时位置反馈限幅 |
| `CAPTURE_STATE_POS_LIMIT_NEAR` | 3600 | 角度接近直立时位置反馈限幅 |

控制形式大致为：

```c
u = -theta*K_theta - dtheta*K_dtheta + clamp(x*K_x + dx*K_dx)
```

其中：

- `theta = Angle_Balance - ANGLE_MIDDLE`
- `dtheta = D_Angle_Balance`
- `x = Encoder - swingup_center`
- `dx = Encoder - last_encoder`

### 8.8 下垂 PD 参数

这些参数当前在 `control.h` 定义，但在当前 `control.c` 主流程中没有实际使用：

| 参数 | 当前值 | 含义 |
|---|---:|---|
| `DOWN_PD_KP` | 10.0 | 下垂附近 PD 比例参数，保留 |
| `DOWN_PD_KD` | 30.0 | 下垂附近 PD 微分参数，保留 |
| `DOWN_PD_ANGLE_WINDOW` | 80 | 下垂角度窗口，保留 |
| `DOWN_PD_DANGLE_CUTOFF` | 200 | 下垂角速度切换阈值，保留 |
| `DOWN_PD_DANGLE_STABLE` | 50 | 下垂稳定角速度阈值，保留 |
| `DOWN_PD_STABLE_COUNT` | 100 | 下垂稳定计数，保留 |

## 9. 外设配置说明

### 9.1 TIM1：控制定时器

在 `Core/Src/tim.c`：

```c
Prescaler = 7199
Period = 49
```

定时器时钟约 72 MHz：

```text
72 MHz / (7199 + 1) / (49 + 1) = 200 Hz
```

所以 TIM1 每 5 ms 触发一次更新中断，控制核心运行在该中断里。

### 9.2 TIM3：电机 PWM

```c
Prescaler = 0
Period = 7199
Channel = TIM_CHANNEL_4
Pin = PB1
```

PWM 频率约：

```text
72 MHz / (7199 + 1) = 10 kHz
```

PWM 占空比由 `TIM3->CCR4` 控制，也就是宏 `PWMB`。

### 9.3 TIM4：编码器

```c
TIM4->CNT = 10000;
HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL);
```

- PB6：TIM4_CH1
- PB7：TIM4_CH2
- `Encoder = TIM4->CNT`
- 初始值设为 10000，避免一开始接近 0 造成 16 位计数下溢理解困难。

当前控制逻辑中认为中心位置是 `7925`，边界为 `5900~9900`。

### 9.4 ADC

`Core/Src/adc.c` 中初始化了 ADC1 和 ADC2：

- ADC1 通道 3：PA3，角位移传感器。
- ADC2 通道 6：PA6，电池电压。

角度读取：

```c
Angle_Balance = Get_Adc_Average(3, 10);
```

电池电压读取：

```c
Volt = Get_Adc2(Battery_Ch) * 3.3 * 11 * 100 / 4096;
```

这里假设电池电压经过 11 倍分压换算，返回值显示时用：

```c
Voltage / 100 . Voltage % 100
```

因此 `Voltage = 740` 显示约 `7.40 V`。

### 9.5 USART1

```c
BaudRate = 128000
WordLength = 8B
StopBits = 1
Parity = None
```

用于 `DataScope()` 发送波形数据。当前发送两个通道：

1. `Encoder`
2. `Angle_Balance`

如需观察角速度，可取消 `show.c` 中 `D_Angle_Balance` 通道相关注释，并相应调整 `DataScope_Data_Generate()` 通道数量。

### 9.6 GPIO 与按键

主要引脚：

| 引脚 | 名称 | 作用 |
|---|---|---|
| PA4 | LED | 状态指示 |
| PA5 | User_key | 用户按键，外部中断 |
| PA7 | menu_key | 菜单/长按进入检查流程 |
| PA11 | pid_plus | 当前菜单参数加 |
| PA12 | pid_reduce | 当前菜单参数减 |
| PA2 | reserved_key / KEY2 | 保留按键，也用于单击/双击和长按切换自动模式 |
| PB1 | PWMB | 电机 PWM |
| PB12 | BIN2 | 电机方向 |
| PB13 | BIN1 | 电机方向 |
| PA15/PB3/PB4/PB5 | OLED | OLED 控制线 |

## 10. 按键与 OLED 交互

### 10.1 运行/停止

在 `Core/Src/gpio.c` 的 `HAL_GPIO_EXTI_Callback()` 中：

- PA5 用户按键按下：`Flag_Stop = !Flag_Stop`
- 当 `Flag_Stop` 从 1 变成 0 时，允许控制输出。

### 10.2 PID 参数选择与调整

PA7 菜单键：

```c
if (Menu++ == 4) Menu = 1;
```

菜单含义：

| `Menu` | 参数 |
|---:|---|
| 1 | `Balance_KP` |
| 2 | `Balance_KD` |
| 3 | `Position_KP` |
| 4 | `Position_KD` |

PA11 加，PA12 减。步长：

| 参数 | 步长变量 | 默认步长 |
|---|---|---:|
| `Balance_KP` | `Amplitude1` | 5 |
| `Balance_KD` | `Amplitude2` | 20 |
| `Position_KP` | `Amplitude3` | 1 |
| `Position_KD` | `Amplitude4` | 10 |

### 10.3 KEY2 行为

在 `control.c` 的 `Key()` 中：

- KEY2 单击：`Position_Zero` 逐步增加。
- KEY2 双击：`Position_Zero` 逐步减少。
- KEY2 长按：`Position_Zero = 10000`，并切换 `auto_run`。

### 10.4 OLED 显示

`oled_show()` 显示：

- `B-KP` / `B-KD`
- `P-KP` / `P-KD`
- 每项调整步长 `A`
- 电池电压 `VOL`
- 编码器位置 `P`
- 角度 ADC `ADC`

`Tips()` 支持长按进入传感器安装检查，步骤包括：

1. 固定倒立摆，让摆杆自然下垂。
2. 调整角位移传感器安装。
3. 观察下垂 ADC 是否在 `1010~1030`。
4. 连续检测通过后显示成功，否则提示重新调节。

## 11. 上位机 DataScope

`BALANCE/show/show.c` 中的 `DataScope()`：

```c
DataScope_Get_Channel_Data(Encoder, 1);
DataScope_Get_Channel_Data(Angle_Balance, 2);
Send_Count = DataScope_Data_Generate(2);
HAL_UART_Transmit(&huart1, DataScope_OutPut_Buffer, Send_Count, 10);
```

默认每 50 ms 左右发送一次，便于在上位机观察位置和角度波形。

若要排查摆起失败，建议临时加入这些通道：

- `D_Angle_Balance`
- `Moto`
- `success_count`
- `Position_Pwm`
- `Balance_Pwm`

加入后记得修改 `DataScope_Data_Generate(n)` 中的通道数量。

## 12. 传感器安装与标定要点

本工程使用 ADC 值作为摆杆角度，不是直接使用角度制/弧度制。

关键参考：

- 下垂位置：`ANGLE_ORIGIN = 1020`
- 直立位置：`ANGLE_MIDDLE = 3100`
- 平衡环中值：`ZHONGZHI = 3100`

安装检查流程要求：

```text
摆杆自然下垂时，Angle_Balance 应稳定在 1010~1030
```

如果这个值偏离较大：

- 自适应摆起会误判能量和方向。
- 找中位流程可能无法进入下一阶段。
- 直立捕获窗口也会错位。

若硬件安装导致实际直立 ADC 不是 3100，需要同步调整：

- `ZHONGZHI`
- `ANGLE_MIDDLE`

若自然下垂 ADC 不是 1020，需要调整：

- `ANGLE_ORIGIN`
- 检查流程里的 `1010~1030` 判断范围也要同步改。

## 13. 调参建议

### 13.1 先确认硬件方向

启动前先确认：

- 编码器数值随位置移动方向符合预期。
- `Set_Pwm(正值)` 和 `Set_Pwm(负值)` 的电机方向与控制逻辑一致。
- 角度 ADC 从下垂到直立大致从 1020 变化到 3100。

如果方向反了，单纯调 PID 会很痛苦，甚至越调越失控。

### 13.2 平衡环调参

在能手动扶到直立附近时调：

- `Balance_KP` 太小：扶正后无力，倒得慢但拉不回来。
- `Balance_KP` 太大：电机猛冲，容易高频振荡。
- `Balance_KD` 太小：摆动明显，刹不住。
- `Balance_KD` 太大：动作僵硬、抖动、噪声敏感。

建议从捕获参数附近开始：

```c
Balance_KP = 380;
Balance_KD = 285;
Position_KP = 8;
Position_KD = 155;
```

稳定后再逐步接近默认强参数：

```c
Balance_KP = 400;
Balance_KD = 400;
Position_KP = 20;
Position_KD = 300;
```

### 13.3 位置环调参

- `Position_KP` 太小：车/滑块会慢慢漂走。
- `Position_KP` 太大：为了回中心强行破坏角度平衡。
- `Position_KD` 太小：位置回中有来回晃动。
- `Position_KD` 太大：对编码器噪声敏感，输出突变。

捕获阶段位置环被限幅到 `SWINGUP_POSITION_PWM_LIMIT = 3600`，这是为了避免位置环在直立捕获时抢走平衡环主导权。

### 13.4 摆起调参

若摆不起：

1. 确认 `ANGLE_ORIGIN` 与下垂 ADC 匹配。
2. 适当增大 `SWINGUP_ADAPTIVE_SEED_PWM`。
3. 适当增大 `SWINGUP_STARTUP_BOOST_PWM`。
4. 适当增大 `SWINGUP_ADAPTIVE_PWM_MIN`。

若容易撞边：

1. 降低 `SWINGUP_ADAPTIVE_PWM_MAX`。
2. 增大 `SWINGUP_ADAPTIVE_CENTER_KP` 或 `SWINGUP_ADAPTIVE_CENTER_KD`。
3. 减小 `SWINGUP_ADAPTIVE_HALF_RANGE`。
4. 增大 `POSITION_LIMIT_MARGIN`，让保护更早介入。

若接近直立但抓不住：

1. 放宽 `CAPTURE_LOCK_ANGLE_WINDOW`，但过大可能误捕获。
2. 放宽 `CAPTURE_LOCK_DANGLE_MAX`，但过大可能高速冲过直立。
3. 增大 `SWINGUP_CAPTURE_COUNT` 可以提高稳定性，但会更难进入平衡。
4. 调整 `BALANCE_CAPTURE_KP/KD`，使捕获时动作更柔和。

## 14. 当前代码中的注意点

1. `Turn_Off()` 定义了电压和角度保护，但当前 TIM1 回调里没有实际调用它。真正强制停车主要依赖 `Flag_Stop`。
2. `balance_only_mode` 是静态变量，当前没有外部入口切换，默认始终为 0。
3. `Velocity_Pwm` 在 `control.h` 中声明，但实际 `control.c` 定义的是 `Position_Pwm`，这个声明像是历史遗留。
4. `HARDWARE/MOTOR`、`HARDWARE/ENCODER` 等旧驱动没有加入当前 Keil 工程，修改它们不会影响当前构建，除非手动加入工程。
5. `BALANCE/filter`、`BALANCE/MPU6050`、`BALANCE/DMP` 当前未加入构建，实际角度来自 ADC，不是 MPU6050。
6. `show.c` 中 OLED 显示 `F:` 的局部变量 `pwm` 被固定为 0，当前并没有显示真实 `Moto`。若想显示电机输出，可改为读取全局 `Moto`。
7. `Find_Zero()` 末尾直接调用了一次 `Set_Pwm(Moto)`，而 TIM1 回调里后面也会再 `Set_Pwm(Moto)`，通常影响不大，但它确实会造成一次重复写 PWM。
8. 源码中大量中文注释因编码显示为乱码，建议统一转换为 UTF-8 或保留本文档作为说明。

## 15. 快速定位表

| 想看什么 | 看哪个文件/函数 |
|---|---|
| 程序从哪里开始 | `Core/Src/main.c` 的 `main()` |
| 控制周期在哪里 | `Core/Src/tim.c` 的 `MX_TIM1_Init()` |
| 每 5 ms 做了什么 | `BALANCE/CONTROL/control.c` 的 `HAL_TIM_PeriodElapsedCallback()` |
| 平衡 PID | `BALANCE/CONTROL/control.c` 的 `Balance()` |
| 位置 PID | `BALANCE/CONTROL/control.c` 的 `Position()` / `Position_PID()` |
| 自动摆起 | `BALANCE/CONTROL/control.c` 的 `Auto_run()` |
| 自适应摆起 | `BALANCE/CONTROL/control.c` 的 `Auto_run_SwingUp_Adaptive()` |
| 捕获状态反馈 | `BALANCE/CONTROL/control.c` 的 `Capture_StateFeedback()` |
| 电机输出 | `BALANCE/CONTROL/control.c` 的 `Set_Pwm()` |
| 参数宏 | `BALANCE/CONTROL/control.h` |
| 角度/电压采样 | `Core/Src/adc.c` |
| 编码器读取 | `Core/Src/tim.c` 的 `Read_Encoder()` |
| OLED 显示 | `BALANCE/show/show.c` |
| 上位机发送 | `BALANCE/show/show.c` 的 `DataScope()` |
| 传感器安装检查 | `BALANCE/CHECK/check.c` 的 `Tips()` |
| 按键扫描 | `HARDWARE/KEY/key.c` 和 `Core/Src/gpio.c` |

## 16. 建议的阅读顺序

如果第一次接手这个工程，建议按下面顺序读：

1. `Core/Src/main.c`：知道初始化和主循环。
2. `Core/Src/tim.c`：知道 TIM1/TIM3/TIM4 分别干什么。
3. `Core/Src/adc.c`：知道角度和电压怎么来。
4. `BALANCE/CONTROL/control.h`：先看所有控制参数。
5. `BALANCE/CONTROL/control.c`：重点看中断回调、`Auto_run()`、`Balance()`、`Position()`。
6. `BALANCE/show/show.c`：知道 OLED 和上位机显示了什么。
7. `BALANCE/CHECK/check.c`：知道传感器安装检查怎么判断。

读完这些，基本就能理解当前倒立摆的运行链路：采样角度/位置，判断自动摆起状态，计算 PWM，输出电机，同时用 OLED 和串口给人看状态。
