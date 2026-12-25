/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Low Voltage Monitor - ADC and UART
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <stdint.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#define ADC_CHANNEL_COUNT  4U
#define ADC_MAX_VALUE      4095U
#define ADC_SAMPLE_COUNT 8U
#define ADC_REFERENCE_MV   3300U

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

ADC_HandleTypeDef hadc1;
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

uint32_t adc_values[ADC_CHANNEL_COUNT] = {0};
uint32_t sensor_millivolts[ADC_CHANNEL_COUNT] = {0};
uint32_t adc_sum[ADC_CHANNEL_COUNT] = {0};
uint32_t adc_average[ADC_CHANNEL_COUNT] = {0};
uint32_t adc_error_count = 0U;

char uart_buffer[150];

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/

void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_USART2_UART_Init(void);

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
    /* Initialize HAL */
    HAL_Init();

    /* Configure system clock */
    SystemClock_Config();

    /* Initialize peripherals */
    MX_GPIO_Init();
    MX_ADC1_Init();
    MX_USART2_UART_Init();

    /* USER CODE BEGIN 2 */

    /* Calibrate ADC */
    if (HAL_ADCEx_Calibration_Start(&hadc1) != HAL_OK)
    {
        Error_Handler();
    }

    /* USER CODE END 2 */

    /* Infinite loop */
    while (1)
    {
        uint8_t adc_success = 1U;
        for (uint8_t i = 0; i < ADC_CHANNEL_COUNT; i++)
        {
            adc_sum[i] = 0U;
        }

        /* Perform 8-sample ADC averaging */

        for (uint8_t sample = 0; sample < ADC_SAMPLE_COUNT; sample++)
        {
            if (HAL_ADC_Start(&hadc1) != HAL_OK)
            {
                adc_success = 0U;
                break;
            }

            /* Read four ADC channels */
            for (uint8_t i = 0; i < ADC_CHANNEL_COUNT; i++)
            {
                if (HAL_ADC_PollForConversion(&hadc1, 100) == HAL_OK)
                {
                    adc_values[i] = HAL_ADC_GetValue(&hadc1);

                    if (adc_values[i] > ADC_MAX_VALUE)
                    {
                        adc_success = 0U;
                        break;
                    }

                    adc_sum[i] += adc_values[i];
                }
                else
                {
                    adc_success = 0U;
                    break;
                }
            }

            if (HAL_ADC_Stop(&hadc1) != HAL_OK)
            {
                Error_Handler();
            }

            if (adc_success == 0U)
            {
                break;
            }
        }

        /* Calculate averages and convert to millivolts */

        if (adc_success == 1U)
        {
            for (uint8_t i = 0; i < ADC_CHANNEL_COUNT; i++)
            {
                adc_average[i] = adc_sum[i] / ADC_SAMPLE_COUNT;

                sensor_millivolts[i] =
                    (adc_average[i] * ADC_REFERENCE_MV)
                    / ADC_MAX_VALUE;
            }
        }
        /* Clear readings if ADC sequence failed */
        if (adc_success == 0U)
        {
            adc_error_count++;
            for (uint8_t i = 0; i < ADC_CHANNEL_COUNT; i++)
            {
                adc_values[i] = 0U;
                sensor_millivolts[i] = 0U;
            }
        }

        /* Prepare UART message */
			int len = snprintf(
			    uart_buffer,
			    sizeof(uart_buffer),
			    "STATUS: %s | ERRORS: %lu | CH1: %lu mV | CH2: %lu mV | "
			    "CH3: %lu mV | CH4: %lu mV\r\n",

			    adc_success ? "OK" : "ADC_ERROR",
			    (unsigned long)adc_error_count,

			    (unsigned long)sensor_millivolts[0],
			    (unsigned long)sensor_millivolts[1],
			    (unsigned long)sensor_millivolts[2],
			    (unsigned long)sensor_millivolts[3]
			);

        /* Transmit through USART2 */
        if (len < 0 || (size_t)len >= sizeof(uart_buffer))
        {
            Error_Handler();
        }
        else
        {
            if (HAL_UART_Transmit(
                    &huart2,
                    (uint8_t *)uart_buffer,
                    (uint16_t)len,
                    100
                ) != HAL_OK)
            {
                Error_Handler();
            }
        }
        /* Wait 500 milliseconds */
        HAL_Delay(500);
    }
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV1;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;

    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
    RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV1;
    RCC_OscInitStruct.PLL.PLLN = 8;
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
    RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
    RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;

    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    RCC_ClkInitStruct.ClockType =
        RCC_CLOCKTYPE_HCLK |
        RCC_CLOCKTYPE_SYSCLK |
        RCC_CLOCKTYPE_PCLK1;

    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(
            &RCC_ClkInitStruct,
            FLASH_LATENCY_2
        ) != HAL_OK)
    {
        Error_Handler();
    }
}

/**
  * @brief ADC1 Initialization Function
  * @retval None
  */
static void MX_ADC1_Init(void)
{
    ADC_ChannelConfTypeDef sConfig = {0};

    hadc1.Instance = ADC1;

    hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV2;
    hadc1.Init.Resolution = ADC_RESOLUTION_12B;
    hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
    hadc1.Init.ScanConvMode = ADC_SCAN_ENABLE;
    hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
    hadc1.Init.LowPowerAutoWait = DISABLE;
    hadc1.Init.LowPowerAutoPowerOff = DISABLE;
    hadc1.Init.ContinuousConvMode = DISABLE;
    hadc1.Init.NbrOfConversion = 4;
    hadc1.Init.DiscontinuousConvMode = DISABLE;
    hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
    hadc1.Init.ExternalTrigConvEdge =
        ADC_EXTERNALTRIGCONVEDGE_NONE;
    hadc1.Init.DMAContinuousRequests = DISABLE;
    hadc1.Init.Overrun = ADC_OVR_DATA_PRESERVED;

    hadc1.Init.SamplingTimeCommon1 =
        ADC_SAMPLETIME_160CYCLES_5;

    hadc1.Init.SamplingTimeCommon2 =
        ADC_SAMPLETIME_160CYCLES_5;

    hadc1.Init.OversamplingMode = DISABLE;
    hadc1.Init.TriggerFrequencyMode = ADC_TRIGGER_FREQ_HIGH;

    if (HAL_ADC_Init(&hadc1) != HAL_OK)
    {
        Error_Handler();
    }

    /* Channel 1 - PA0 - ADC_CHANNEL_0 */
    sConfig.Channel = ADC_CHANNEL_0;
    sConfig.Rank = ADC_REGULAR_RANK_1;
    sConfig.SamplingTime = ADC_SAMPLINGTIME_COMMON_1;

    if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
    {
        Error_Handler();
    }

    /* Channel 2 - PA1 - ADC_CHANNEL_1 */
    sConfig.Channel = ADC_CHANNEL_1;
    sConfig.Rank = ADC_REGULAR_RANK_2;

    if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
    {
        Error_Handler();
    }

    /* Channel 3 - PA4 - ADC_CHANNEL_4 */
    sConfig.Channel = ADC_CHANNEL_4;
    sConfig.Rank = ADC_REGULAR_RANK_3;

    if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
    {
        Error_Handler();
    }

    /* Channel 4 - PA5 - ADC_CHANNEL_5 */
    sConfig.Channel = ADC_CHANNEL_5;
    sConfig.Rank = ADC_REGULAR_RANK_4;

    if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
    {
        Error_Handler();
    }
}

/**
  * @brief USART2 Initialization Function
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{
    huart2.Instance = USART2;

    huart2.Init.BaudRate = 115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;
    huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
    huart2.Init.ClockPrescaler = UART_PRESCALER_DIV1;
    huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;

    if (HAL_UART_Init(&huart2) != HAL_OK)
    {
        Error_Handler();
    }

    if (HAL_UARTEx_SetTxFifoThreshold(
            &huart2,
            UART_TXFIFO_THRESHOLD_1_8
        ) != HAL_OK)
    {
        Error_Handler();
    }

    if (HAL_UARTEx_SetRxFifoThreshold(
            &huart2,
            UART_RXFIFO_THRESHOLD_1_8
        ) != HAL_OK)
    {
        Error_Handler();
    }

    if (HAL_UARTEx_DisableFifoMode(&huart2) != HAL_OK)
    {
        Error_Handler();
    }
}

/**
  * @brief GPIO Initialization Function
  * @retval None
  */
static void MX_GPIO_Init(void)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
}

/**
  * @brief Error Handler
  * @retval None
  */
void Error_Handler(void)
{
    __disable_irq();

    while (1)
    {
    }
}

#ifdef USE_FULL_ASSERT

/**
  * @brief Reports the name of the source file and the source line number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
    /* User implementation can be added here */
}

#endif
