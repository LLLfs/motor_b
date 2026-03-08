/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "dma.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "motor.h"
#include "pid.h"
#include <stdint.h>
#include "justfloat.h"
#include <mpu6050.h>
#include <stdio.h>
#include "hmc5883l.h"
#include <string.h>
#include "filter.h"
#include "usart.h"
#include <stdlib.h>
#include "serial.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define UART_RX_BUF_SIZE 128
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
pid_t motorA;
pid_t motorB;
pid_t angle;
float Ax, Ay, Az, Gx, Gy, Gz,roll, pitch, yaw;
int16_t hmc_x, hmc_y, hmc_z;
float yaw_hmc;
float yaw_gyro;
extern KF_t KF_Roll,KF_Pitch,KF_Yaw;
uint8_t uart1_flag=0;
uint8_t tim4_flag=0;
uint8_t exti10_flag=0;
// 串口接收相关变量（供serial.c访问）
uint8_t uart_rx_buf[UART_RX_BUF_SIZE] = {0};   // 接收缓冲区
uint16_t uart_rx_index = 0;                    // 缓冲区索引
uint8_t uart_rx_complete_flag = 0;             // 帧接收完成标志
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void UART_printf(UART_HandleTypeDef *huart, const char *format, ...);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void UART_printf(UART_HandleTypeDef *huart, const char *format, ...)
{
    char buf[128] = {0};  // 缓冲区，浮点数建议扩容到128/256字节
    va_list args;

    // 检查串口句柄有效性，避免空指针
    if (huart == NULL || huart->gState != HAL_UART_STATE_READY)
    {
        return;
    }

    va_start(args, format);
    // 关键点1：sizeof(buf) 不要-1，确保浮点数格式符完整写入
    vsnprintf(buf, sizeof(buf), format, args);
    va_end(args);

    // 关键点2：计算实际长度（包含浮点数的所有字符）
    uint16_t len = strlen(buf);
    // 发送数据，超时时间可根据实际调整
    HAL_UART_Transmit(huart, (uint8_t*)buf, len,1000);

}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
	if(htim==&htim4){
		tim4_flag=1;
	}
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART1)  // 确认是USART1
    {
        // 1. 将接收的字节存入缓冲区（防止溢出）
        if (uart_rx_index < UART_RX_BUF_SIZE)
        {
            uart_rx_buf[uart_rx_index++] = huart->Instance->DR;

            // 2. 检测包尾'M'，标记帧接收完成
            if (uart_rx_buf[uart_rx_index - 1] == 'M')
            {
                uart_rx_complete_flag = 1;
            }
        }
        else
        {
            // 缓冲区满，重置索引
            uart_rx_index = 0;
        }

        // 3. 重新开启串口中断接收（必须加，否则只接收1次）
        HAL_UART_Receive_IT(&huart1, (uint8_t *)&huart->Instance->DR, 1);
    }
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_TIM1_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_USART1_UART_Init();
  MX_I2C1_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */

    //HAL_TIM_Base_Start_IT(&htim4);
  	//HAL_TIM_Encoder_Start(&htim1,TIM_CHANNEL_1);
  	//HAL_TIM_Encoder_Start(&htim1,TIM_CHANNEL_2);
  	//HAL_TIM_Encoder_Start(&htim3,TIM_CHANNEL_1);
  	//HAL_TIM_Encoder_Start(&htim3,TIM_CHANNEL_2);

  	//motor_init();

  	//motorA.target=50;
  	//motorB.target=50;

  	//HMC5883L_Init();
  	MPU6050_Init();

  	//pid_init(&motorA,DELTA_PID,10,1,0);
  	//pid_init(&motorB,DELTA_PID,10,1,0);
  	//pid_init(&angle,POSITION_PID,10,0,5);

  	 //motor_dutyA(0);
  	 //motor_dutyB(0);

  	//uart_rx_init();

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  if(tim4_flag==1){
		  //float a=__HAL_TIM_GET_COUNTER(&htim1);
		  //float b=__HAL_TIM_GET_COUNTER(&htim3);
		  //JustFloat_Test_two(a,b);
		  //pid_control();
		  //Kalman_Filter(&KF_Yaw,yaw_hmc,yaw_gr);
		 // angle.now=KF_Yaw.Angle;
		  MPU6050_Read_Gyro();
		  MPU6050_Read_Accel();
		  //HMC5883L_GetData();
		  //yaw_hmc=atan2((float)hmc_x,(float)hmc_y)*57.296;
		  //yaw_gyro+=Gz*0.005;
		  UART_printf(&huart1,"Ax:%.2f,Ay:%.2f,Az:%.2f\r\n",Ax, Ay, Az);
		  UART_printf(&huart1,"Gx:%.2f,Gy:%.2f,Gz:%.2f\r\n",Gx, Gy, Gz);
		  exti10_flag=0;
		  tim4_flag=0;

	  }
	  if(exti10_flag==1){

	  }

	  //uart_data_process();

	  //UART_printf(&huart1,"angle_now:%.2f Gx:%.2f GY:%.2f Gz:%.2f",angle.now,Gx, Gy, Gz);
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
