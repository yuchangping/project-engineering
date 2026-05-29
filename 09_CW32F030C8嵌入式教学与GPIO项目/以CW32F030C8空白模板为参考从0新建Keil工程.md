# 以 CW32F030C8_Keil5_空白模板为参考，从 0 新建 Keil5 空白工程

本文档以这个压缩包为参考母版：

```text
D:\辅导\王子懿CW32\CW32F030C8_Keil5_空白模板.zip
```

目标不是直接复制现成工程用，而是让学生学会：自己在 Keil5 里从 0 新建一个工程，然后把模板里的必要库文件、启动文件、中断文件和头文件配置进去，最后得到一个可以编译的空白工程。

## 一、先解压参考模板

把压缩包解压，解压后应该看到：

```text
CW32F030C8_Keil5_空白模板
├─ Libraries
│  ├─ inc
│  └─ src
├─ USER
├─ RTE
├─ Objects
├─ Listings
├─ CW32F030C8_Blank_Template.uvprojx
├─ CW32F030C8_Blank_Template.uvoptx
└─ EventRecorderStub.scvd
```

这个文件夹就是参考母版。新建工程时，主要参考它的文件结构和工程配置。

## 二、新建自己的空白工程文件夹

例如新建：

```text
D:\辅导\王子懿CW32\My_CW32_Blank
```

在里面建立这些文件夹：

```text
My_CW32_Blank
├─ Libraries
│  ├─ inc
│  └─ src
├─ USER
├─ Objects
└─ Listings
```

各目录作用：

| 目录 | 作用 |
| --- | --- |
| `Libraries\inc` | 放 CW32F030 的 `.h` 头文件 |
| `Libraries\src` | 放 CW32F030 的 `.c` 库源码 |
| `USER` | 放 `MAIN.c`、启动文件、中断文件、公共头文件 |
| `Objects` | Keil 编译输出目录 |
| `Listings` | Keil 编译列表和 map 文件目录 |

## 三、从参考模板复制必要文件

从参考模板复制下面内容到你的新工程。

### 1. 复制库文件

把参考模板中的：

```text
CW32F030C8_Keil5_空白模板\Libraries\inc
CW32F030C8_Keil5_空白模板\Libraries\src
```

复制到新工程：

```text
My_CW32_Blank\Libraries\inc
My_CW32_Blank\Libraries\src
```

说明：

- `inc` 里是头文件，例如 `cw32f030_gpio.h`、`cw32f030_rcc.h`。
- `src` 里是源文件，例如 `cw32f030_gpio.c`、`cw32f030_rcc.c`。
- 只包含头文件不够，Keil 还需要编译对应的 `.c` 源文件。

### 2. 复制 USER 文件

从参考模板复制这些文件到新工程的 `USER` 文件夹：

```text
core_cm0plus.h
interrupts_cw32f030.c
interrupts_cw32f030.h
main.h
startup_cw32f030.s
```

然后自己新建一个：

```text
MAIN.c
```

也可以直接从参考模板复制 `USER\MAIN.c`，再按需要修改。

### 3. 哪些文件不一定要复制

如果你是从 0 手工新建 Keil 工程，下面这些不是必须复制：

```text
CW32F030C8_Blank_Template.uvprojx
CW32F030C8_Blank_Template.uvoptx
```

因为这两个是旧工程文件。你从 0 新建时，Keil 会生成新的 `.uvprojx`。

`RTE` 可以先不手动复制，Keil 选择 CMSIS 后会自动生成；如果打开工程提示缺 RTE，再参考模板复制也可以。

## 四、在 Keil5 里新建工程

1. 打开 Keil5。
2. 选择 `Project -> New uVision Project...`。
3. 选择你的新工程文件夹，例如：

```text
D:\辅导\王子懿CW32\My_CW32_Blank
```

4. 工程名可以写：

```text
My_CW32_Blank
```

5. 选择芯片。

如果已经安装了：

```text
WHXY.CW32F030_DFP.1.0.5.pack
```

就搜索并选择 `CW32F030C8` 或同系列对应型号。

如果 Keil 里搜不到 `CW32F030C8`，可以先按参考模板选择：

```text
ARM -> ARMCM0P
```

参考模板就是按 `ARMCM0P / Cortex-M0+` 建的。

## 五、创建 Keil 工程分组

在 Keil 左侧工程树中：

1. 右键 `Target 1`。
2. 选择 `Manage Project Items...`。
3. 添加两个分组：

```text
USER
lib
```

建议分组含义：

| 分组 | 放什么 |
| --- | --- |
| `USER` | 自己写的主程序、启动文件、中断文件 |
| `lib` | CW32F030 官方库 `.c` 文件 |

## 六、添加必须编译的源文件

### 1. 添加 USER 分组文件

右键 `USER` 分组，选择 `Add Existing Files to Group 'USER'...`。

添加：

```text
USER\MAIN.c
USER\interrupts_cw32f030.c
USER\startup_cw32f030.s
```

注意：

- `startup_cw32f030.s` 必须添加，否则程序没有启动入口。
- `interrupts_cw32f030.c` 建议添加，后面使用中断会用到。
- `main.h`、`interrupts_cw32f030.h`、`core_cm0plus.h` 是头文件，不需要加入工程分组，只要头文件路径设置正确即可。

### 2. 添加 lib 分组文件

右键 `lib` 分组，选择 `Add Existing Files to Group 'lib'...`。

建议把下面目录里的所有 `.c` 文件全部加入：

```text
Libraries\src\*.c
```

模板中 `Libraries\src` 包含：

```text
system_cw32f030.c
cw32f030_adc.c
cw32f030_atim.c
cw32f030_awt.c
cw32f030_btim.c
cw32f030_crc.c
cw32f030_debug.c
cw32f030_digitalsign.c
cw32f030_dma.c
cw32f030_flash.c
cw32f030_gpio.c
cw32f030_gtim.c
cw32f030_i2c.c
cw32f030_iwdt.c
cw32f030_lvd.c
cw32f030_pwr.c
cw32f030_ram.c
cw32f030_rcc.c
cw32f030_rtc.c
cw32f030_spi.c
cw32f030_systick.c
cw32f030_uart.c
cw32f030_vc.c
cw32f030_wwdt.c
```

入门阶段全部加入最省事。否则容易出现“头文件找到了，但函数 undefined”的问题。

## 七、配置头文件路径

点击 Keil 工具栏魔法棒 `Options for Target`。

进入：

```text
C/C++ -> Include Paths
```

添加：

```text
.\USER
.\Libraries\inc
```

这一步非常关键。

如果漏掉 `.\USER`，可能报错：

```text
main.h: No such file or directory
```

如果漏掉 `.\Libraries\inc`，可能报错：

```text
cw32f030.h: No such file or directory
cw32f030_gpio.h: No such file or directory
```

## 八、配置输出 hex 文件

点击魔法棒 `Options for Target`。

进入：

```text
Output
```

设置：

1. `Select Folder for Objects` 选择：

```text
.\Objects\
```

2. 勾选：

```text
Create HEX File
```

3. `Name of Executable` 可以写：

```text
My_CW32_Blank
```

编译成功后会生成：

```text
Objects\My_CW32_Blank.hex
```

## 九、配置 Listing 输出

点击魔法棒 `Options for Target`。

进入：

```text
Listing
```

设置输出目录：

```text
.\Listings\
```

这不是必须，但建议和模板保持一致。

## 十、新建最小 MAIN.c

在 `USER\MAIN.c` 中写入：

```c
#include "main.h"

void RCC_Configuration(void);
void GPIO_Configuration(void);

int main(void)
{
    RCC_Configuration();
    GPIO_Configuration();

    while (1)
    {
    }
}

void RCC_Configuration(void)
{
    RCC_HSI_Enable(RCC_HSIOSC_DIV6);
    RCC_HCLKPRS_Config(RCC_HCLK_DIV1);
    RCC_PCLKPRS_Config(RCC_PCLK_DIV1);

    RCC_PLL_Enable(RCC_PLLSOURCE_HSI, 8000000, 8);

    __RCC_FLASH_CLK_ENABLE();
    FLASH_SetLatency(FLASH_Latency_3);

    RCC_SysClk_Switch(RCC_SYSCLKSRC_PLL);
}

void GPIO_Configuration(void)
{
}
```

建议：如果要在 Keil5 里写中文注释，文件保存为 `ANSI/GBK`。如果保存成 UTF-8，Keil5 里中文可能显示乱码。最稳的办法是 C 文件里用英文注释，教学文档里写中文解释。

## 十一、第一次编译

点击：

```text
Rebuild
```

成功时应该看到：

```text
0 Error(s), 0 Warning(s)
```

如果不成功，按下面检查：

| 错误 | 重点检查 |
| --- | --- |
| 找不到 `main.h` | `Include Paths` 是否有 `.\USER` |
| 找不到 `cw32f030.h` | `Include Paths` 是否有 `.\Libraries\inc` |
| `undefined symbol RCC_xxx` | `cw32f030_rcc.c` 是否加入 `lib` 分组 |
| `undefined symbol GPIO_xxx` | `cw32f030_gpio.c` 是否加入 `lib` 分组 |
| 找不到启动入口或链接失败 | `startup_cw32f030.s` 是否加入 `USER` 分组 |
| 没生成 `.hex` | 是否勾选 `Create HEX File` |

## 十二、从空白工程改成点灯工程

空白工程能编译后，再改 `GPIO_Configuration()`：

```c
void GPIO_Configuration(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;

    __RCC_GPIOC_CLK_ENABLE();

    GPIO_InitStruct.IT = GPIO_IT_NONE;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pins = GPIO_PIN_13;
    GPIO_InitStruct.Speed = GPIO_SPEED_HIGH;

    GPIO_Init(CW_GPIOC, &GPIO_InitStruct);
}
```

再在 `while(1)` 中写：

```c
GPIO_WritePin(CW_GPIOC, GPIO_PIN_13, GPIO_Pin_RESET);
```

如果灯不亮，改成：

```c
GPIO_WritePin(CW_GPIOC, GPIO_PIN_13, GPIO_Pin_SET);
```

因为不同开发板 LED 可能是低电平亮，也可能是高电平亮。

## 十三、最终检查清单

从 0 新建空白工程时，最后确认这些内容：

- 已安装 Keil5。
- 已安装 CMSIS。
- 已安装 `WHXY.CW32F030_DFP.1.0.5.pack`，或选择了 `ARMCM0P`。
- 新工程里有 `Libraries\inc`。
- 新工程里有 `Libraries\src`。
- 新工程里有 `USER\startup_cw32f030.s`。
- 新工程里有 `USER\interrupts_cw32f030.c/.h`。
- 新工程里有 `USER\main.h`。
- 新工程里有 `USER\MAIN.c`。
- Keil 工程添加了 `startup_cw32f030.s`、`interrupts_cw32f030.c`、`MAIN.c`。
- Keil 工程添加了 `Libraries\src` 下所有 `.c` 文件。
- `Include Paths` 有 `.\USER;.\Libraries\inc`。
- `Output` 勾选 `Create HEX File`。
- `Rebuild` 能通过。

