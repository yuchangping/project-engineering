# AGENTS.md

> 本文件只记录稳定、长期有效的项目约定。

## 1. 项目技术栈

- 开发环境：`STM32CubeIDE`
- 芯片：`STM32L432KCUx`
- 语言：`C`
- 框架：`STM32 HAL`
- 工程结构：`Core + Application + Drivers`

## 2. 项目正式目标

本项目正式目标固定为：

1. 靠近检测
2. 湿度显示
3. 温度显示
4. 蜂鸣器告警
5. 风扇联动

## 3. 当前统一调试策略

所有修改优先遵循下面顺序：

1. OLED 固定显示
2. 时间递增刷新
3. 距离变量显示
4. 湿度变量显示
5. 温度变量显示
6. 三变量统一显示
7. 输出控制接入

不要跳过前面的可见性步骤，直接联调整个系统。

## 4. 推荐变量组织

优先使用：

```c
static uint32_t s_boot_ms;
static uint16_t s_dist_cm;
static uint16_t s_rh_tenths;
static int16_t  s_tc_tenths;
static bool s_dist_ok;
static bool s_rh_ok;
static bool s_tc_ok;
```

原则：

- 传感器值和有效标志分开
- 变量层和控制层分开
- OLED 先显示变量，再做执行器动作

## 5. 推荐代码结构

- `main.c`
  只负责初始化和主循环入口
- `app.c`
  负责总调度
- `dht22.c`
  负责湿度读取
- `hcsr04.c`
  负责距离读取
- `tmp102.c`
  负责温度读取
- `ssd1306.c`
  负责显示
- `tim_delay.c`
  负责微秒延时

## 6. 推荐函数拆分

在 `app.c` 中优先拆成：

```c
static void App_ReadSensors(void);
static void App_UpdateDisplay(uint32_t sec);
static void App_UpdateOutputs(void);
```

## 7. 代码风格

- 宏：全大写下划线
- 静态状态变量：`s_` 前缀
- 布尔变量：优先使用 `*_ok`
- 阈值统一放在 `config.h`
- 业务逻辑尽量集中在 `app.c`

## 8. 已知陷阱

- `delay_us()` 与 `TIM2` 当前频率不完全一致
- DHT22 和 HC-SR04 读取是阻塞式
- OLED 与 TMP102 共用 `I2C1`
- 读取失败后必须同步清理 `ok` 标志
- 自动生成的构建文件里可能残留旧绝对路径

## 9. 必做检查

每次代码修改后至少要做：

1. 重新构建 `Debug`
2. 上板验证 OLED 是否仍显示
3. 验证 `time` 是否仍递增
4. 验证变量是否仍正常显示

## 10. 文档优先级

优先参考：

1. `docs/分阶段调试修改测试.md`
2. `docs/修改思路与代码示例.md`
3. `docs/项目工作流程.md`
