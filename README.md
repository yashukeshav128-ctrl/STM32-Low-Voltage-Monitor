```c
/*
 * Project: STM32 Low Voltage Monitor
 * Controller: STM32G071KBTxN
 * Function: Read four analog input channels using ADC
 *
 * ADC Channels:
 * PA0, PA1, PA4, PA5
 */

#include "main.h"
#include <stdio.h>

ADC_HandleTypeDef hadc1;
UART_HandleTypeDef huart2;

uint32_t adc_values[4];
char message[150];

void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_USART2_UART_Init(void);

int main(void)
{
    HAL_Init();

    SystemClock_Config();

    MX_GPIO_Init();
    MX_ADC1_Init();
    MX_USART2_UART_Init();

    while (1)
    {
        // Read ADC channel 1
        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
        adc_values[0] = HAL_ADC_GetValue(&hadc1);
        HAL_ADC_Stop(&hadc1);

        // Read ADC channel 2
        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
        adc_values[1] = HAL_ADC_GetValue(&hadc1);
        HAL_ADC_Stop(&hadc1);

        // Read ADC channel 3
        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
        adc_values[2] = HAL_ADC_GetValue(&hadc1);
        HAL_ADC_Stop(&hadc1);

        // Read ADC channel 4
        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);
        adc_values[3] = HAL_ADC_GetValue(&hadc1);
        HAL_ADC_Stop(&hadc1);

        // Prepare UART output
        snprintf(message, sizeof(message),
                 "CH1: %lu CH2: %lu CH3: %lu CH4: %lu\r\n",
                 (unsigned long)adc_values[0],
                 (unsigned long)adc_values[1],
                 (unsigned long)adc_values[2],
                 (unsigned long)adc_values[3]);

        // Transmit ADC values through UART
        HAL_UART_Transmit(&huart2,
                          (uint8_t *)message,
                          strlen(message),
                          HAL_MAX_DELAY);

        HAL_Delay(500);
    }
}
```
