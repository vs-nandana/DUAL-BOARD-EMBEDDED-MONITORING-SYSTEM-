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
#include "lwip.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "usart.h"
#include "stdio.h"
#include "string.h"
#include "lwip/udp.h"
#include "lwip/pbuf.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* DUAL_CORE_BOOT_SYNC_SEQUENCE: Define for dual core boot synchronization    */
/*                             demonstration code based on hardware semaphore */
/* This define is present in both CM7/CM4 projects                            */
/* To comment when developping/debugging on a single core                     */
#define DUAL_CORE_BOOT_SYNC_SEQUENCE

#if defined(DUAL_CORE_BOOT_SYNC_SEQUENCE)
#ifndef HSEM_ID_0
#define HSEM_ID_0 (0U) /* HW semaphore 0*/
#endif
#endif /* DUAL_CORE_BOOT_SYNC_SEQUENCE */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
struct udp_pcb *udp_server_pcb;
char rxBuffer[100];
uint16_t rxData =0;

uint8_t rxIndex = 0;
uint8_t messageready = 0;
float min = 0;
float max = 0;
float avg = 0;
int event = 0 ;
int state= 1;
int smp = 0;
int run =0;
int count = 0;
static int previous_index = -1;
const float sample_rates[7] = {0.5, 1, 5, 10, 20, 30, 60};
int sample_rate_index = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void print_uart(char *msg)
{
    HAL_UART_Transmit(&huart3, (uint8_t*)msg, strlen(msg), HAL_MAX_DELAY);
}

void udp_receive_callback(void *arg,
                          struct udp_pcb *pcb,
                          struct pbuf *p,
                          const ip_addr_t *addr,
                          u16_t port)
{
    if (p != NULL)
    {
        memset(rxBuffer,0,sizeof(rxBuffer));

        memcpy(rxBuffer, p->payload, p->len);
        rxBuffer[p->len] = '\0';
        messageready = 1;
        pbuf_free(p);
    }
}
void udp_server_init(void)
{
    udp_server_pcb = udp_new();

    if(udp_server_pcb != NULL)
    {
        udp_bind(udp_server_pcb, IP_ADDR_ANY, 5005);

        udp_recv(udp_server_pcb, udp_receive_callback, NULL);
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

/* USER CODE BEGIN Boot_Mode_Sequence_1 */
#if defined(DUAL_CORE_BOOT_SYNC_SEQUENCE)
  /*HW semaphore Clock enable*/
  __HAL_RCC_HSEM_CLK_ENABLE();
  /* Activate HSEM notification for Cortex-M4*/
  HAL_HSEM_ActivateNotification(__HAL_HSEM_SEMID_TO_MASK(HSEM_ID_0));
  /*
  Domain D2 goes to STOP mode (Cortex-M4 in deep-sleep) waiting for Cortex-M7 to
  perform system initialization (system clock config, external memory configuration.. )
  */
  HAL_PWREx_ClearPendingEvent();
  HAL_PWREx_EnterSTOPMode(PWR_MAINREGULATOR_ON, PWR_STOPENTRY_WFE, PWR_D2_DOMAIN);
  /* Clear HSEM flag */
  __HAL_HSEM_CLEAR_FLAG(__HAL_HSEM_SEMID_TO_MASK(HSEM_ID_0));

#endif /* DUAL_CORE_BOOT_SYNC_SEQUENCE */
/* USER CODE END Boot_Mode_Sequence_1 */
  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_LWIP_Init();
  MX_USART3_UART_Init();
  /* USER CODE BEGIN 2 */
  udp_server_init();
  print_uart("I AM READY\r\n");
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	    MX_LWIP_Process();

		  if (messageready){
		  		  // Optional: send a prefix to terminal
			  	sscanf(rxBuffer,"[%d] MIN:%f,MAX:%f,AVG:%f,EVT:%d,SMP:%d,RUN:%d\r\n",&count,&min,&max,&avg,&event,&smp,&run);


		  		// Send the full message buffer
			  	switch(event)
			  	{
			  	case 0:   // No event
			  	{
			  	    if(run == 1)
			  	    {
			  	        print_uart("No event\r\n");
			  	        print_uart(rxBuffer);
			  	    }
			  	    break;
			  	}

			  	case 1:   // Start / Stop
			  	{
			  	    if(run == 1)
			  	    {
			  	        print_uart("START\r\n");
			  	        print_uart(rxBuffer);
			  	    }
			  	    else
			  	    {
			  	        print_uart("STOP\r\n");
			  	    }
			  	    break;
			  	}

			  	case 2:   // Sampling rate change
			  	{
			  	    if(smp != previous_index && smp >=0 && smp < 7)
			  	    {
			  	        char msg[40];

			  	        sprintf(msg,"sampling rate = %.1f\r\n", sample_rates[smp]);
			  	        print_uart(msg);

			  	        previous_index = smp;

			  	        if(run == 1)
			  	            print_uart(rxBuffer);
			  	    }
			  	    break;
			  	}

			  	case 3:   // Instant transmission button
			  	{
			  	    if(run == 1)
			  	    {
			  	        print_uart("Instant Transmission button is pressed\r\n");
			  	        print_uart(rxBuffer);
			  	    }
			  	    else
			  	    {
			  	        print_uart("currently in stop condition\r\n");
			  	    }
			  	    break;
			  	}

			  	case 4:   // Reset button
			  	{
			  	    print_uart("Reset button is pressed\r\n");

			  	    if(run == 1)
			  	        print_uart(rxBuffer);

			  	    break;
			  	}

			  	default:
			  	{
			  	    print_uart("Event error\r\n");
			  	    break;
			  	}
			  	}

			  	messageready = 0;
		  }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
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
