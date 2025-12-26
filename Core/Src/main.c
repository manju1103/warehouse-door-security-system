 /* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Warehouse Door Security System
  ******************************************************************************
  * @attention
  * This project simulates an RFID access control system using:
  * - A push button (SWITCH) to simulate RFID card scanning
  * - UART1 communication with PC (credentials entered via terminal)
  * - Relay/LED to unlock the door
  * - Buzzer for wrong attempts
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <string.h>

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
unsigned int switchstate = 0;
char rx_buffer[20];
char correct_password[] ="manju";
/* USER CODE END PV */

/* Function prototypes -------------------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART1_UART_Init(void);

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

int main(void)
{
  /* Reset peripherals, Flash interface and Systick */
  HAL_Init();

  /* Configure the system clock */
  SystemClock_Config();

  /* Initialize all peripherals (GPIO + UART) */
  MX_GPIO_Init();
  MX_USART1_UART_Init();

  /* USER CODE BEGIN 2 */
  char msg[] = "Warehouse Door Security System Ready\r\n";
  HAL_UART_Transmit(&huart1, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
  /* USER CODE END 2 */

  /* Infinite loop */

  while (1)
  {

      switchstate = HAL_GPIO_ReadPin(SWITCH_GPIO_Port, SWITCH_Pin);
      if(switchstate == 0)
      {
          char ask[] = "Enter Password: ";
          HAL_UART_Transmit(&huart1, (uint8_t*)ask, strlen(ask), HAL_MAX_DELAY);

          /* Clear buffer */
          memset(rx_buffer, 0, sizeof(rx_buffer));
          int idx = 0;
          char received;


          while (1)
          {
              HAL_UART_Receive(&huart1, (uint8_t*)&received, 1, HAL_MAX_DELAY);

              if(received == '\r' || received == '\n')
              {
                  rx_buffer[idx] = '\0';
                  break;
              }
              else
              {
                  rx_buffer[idx++] = received;
                  if(idx >= sizeof(rx_buffer)-1) idx = sizeof(rx_buffer)-1; // prevent overflow
              }
          }


          if(strcmp(rx_buffer, correct_password) == 0)
          {
              char ok[] = "\r\nAccess Granted - Door Unlocked\r\n";
              HAL_UART_Transmit(&huart1, (uint8_t*)ok, strlen(ok), HAL_MAX_DELAY);

                               //* Turn ON BUZZER + LED *//
              HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_SET);
              HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);
              HAL_Delay(500); // door open time

                            //* Turn OFF BUZZER + LED *//
              HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_RESET);
              HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);
          }
          else
          {
              char err[] = "\r\nAccess Denied - Wrong Password!\r\n";
              HAL_UART_Transmit(&huart1, (uint8_t*)err, strlen(err), HAL_MAX_DELAY);

              HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_SET);
              HAL_Delay(3000);
              HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_RESET);
          }

          /* Small delay to avoid multiple triggers */
          HAL_Delay(200);
      }
  }
}
/* ----------------- SYSTEM CLOCK CONFIG ----------------- */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI; // Use internal oscillator
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;                  // Enable HSI
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  HAL_RCC_OscConfig(&RCC_OscInitStruct);

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                               |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;   // Use HSI as system clock
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;       // No division
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;        // No division
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;        // No division

  HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0);
}

/* ----------------- UART1 CONFIG ----------------- */
static void MX_USART1_UART_Init(void)
{
  huart1.Instance = USART1;                     // Use USART1
  huart1.Init.BaudRate = 9600;                  // Baud rate 9600
  huart1.Init.WordLength = UART_WORDLENGTH_8B;  // 8-bit data
  huart1.Init.StopBits = UART_STOPBITS_1;       // 1 stop bit
  huart1.Init.Parity = UART_PARITY_NONE;        // No parity
  huart1.Init.Mode = UART_MODE_TX_RX;           // Enable TX + RX
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;  // No flow control
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  HAL_UART_Init(&huart1);
}

/* ----------------- GPIO CONFIG ----------------- */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();

  // Configure Switch (Input)
  GPIO_InitStruct.Pin = SWITCH_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;           // No pull-up
  HAL_GPIO_Init(SWITCH_GPIO_Port, &GPIO_InitStruct);

  // Configure LED, Buzzer, Relay (Output)
  GPIO_InitStruct.Pin = LED_Pin | BUZZER_Pin | BUZZER_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;   // Push-pull output
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;  // Low speed
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  // Start with outputs OFF
  HAL_GPIO_WritePin(GPIOA, LED_Pin|BUZZER_Pin|BUZZER_Pin, GPIO_PIN_RESET);
}

/* ----------------- ERROR HANDLER ----------------- */
void Error_Handler(void)
{
  __disable_irq();
  while (1) { }   // stay here if error
}
