#include "main.h"

/* Function declarations. */
void RCC_Configuration(void);
void GPIO_Configuration(void);

int main(void)
{
    /* Configure the system clock first. */
    RCC_Configuration();

    /* Configure GPIO pins before using them. */
    GPIO_Configuration();

    while (1)
    {
        /*
         * Main loop.
         * Put LED, key, timer, UART and other user code here.
         */
    }
}

void RCC_Configuration(void)
{
    /*
     * Enable HSI clock.
     * RCC_HSIOSC_DIV6 makes HSI output 8 MHz in this project.
     */
    RCC_HSI_Enable(RCC_HSIOSC_DIV6);

    /* HCLK = SYSCLK / 1, PCLK = HCLK / 1. */
    RCC_HCLKPRS_Config(RCC_HCLK_DIV1);
    RCC_PCLKPRS_Config(RCC_PCLK_DIV1);

    /*
     * Enable PLL.
     * PLL source is HSI 8 MHz, multiplier is 8, so SYSCLK can be 64 MHz.
     */
    RCC_PLL_Enable(RCC_PLLSOURCE_HSI, 8000000, 8);

    /*
     * When the clock is high, Flash needs wait states.
     * 64 MHz needs FLASH_Latency_3 in this example.
     */
    __RCC_FLASH_CLK_ENABLE();
    FLASH_SetLatency(FLASH_Latency_3);

    /* Switch system clock to PLL. */
    RCC_SysClk_Switch(RCC_SYSCLKSRC_PLL);
}

void GPIO_Configuration(void)
{
    /*
     * Configure GPIO here when needed.
     *
     * Example:
     * 1. Enable GPIO clock, such as __RCC_GPIOC_CLK_ENABLE().
     * 2. Set GPIO mode, pins and speed.
     * 3. Call GPIO_Init().
     */
}
