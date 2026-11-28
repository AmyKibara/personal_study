/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdio.h>
#include "encoders.h"
#include "pid.h"
#include "stm32f4xx_it.h"
#include "systick.h"

/* External variables --------------------------------------------------------*/
extern PCD_HandleTypeDef hpcd_USB_OTG_FS;
extern DMA_HandleTypeDef hdma_adc1;
extern TIM_HandleTypeDef htim4;

/******************************************************************************/
/*           Cortex-M4 Processor Interruption and Exception Handlers          */
/******************************************************************************/
/**
  * @brief This function handles Non maskable interrupt.
  */
void NMI_Handler(void)
{
  printf("NMI occurred!\n");
  Error_Handler();
  while (1){} 
}

/**
  * @brief This function handles Hard fault interrupt.
  */
void HardFault_Handler(void)
{
  printf("Hard Fault occurred!\n");
  Error_Handler();
  while (1){} 
}

/**
  * @brief This function handles Memory management fault.
  */
void MemManage_Handler(void)
{
  printf("Memory Management Fault occurred!\n");
  Error_Handler();
  while (1){} 
}

/**
  * @brief This function handles Pre-fetch fault, memory access fault.
  */
void BusFault_Handler(void)
{
  printf("Bus Fault occurred!\n");
  Error_Handler();
  while (1){} 
}

/**
  * @brief This function handles Undefined instruction or illegal state.
  */
void UsageFault_Handler(void)
{
  printf("Usage Fault occurred!\n");
  Error_Handler();
  while (1){} 
}
   
/**
  * @brief This function handles System service call via SWI instruction.
  */
void SVC_Handler(void)
{
  printf("\r\n[ERROR]: Unexpected SVC Call\r\n");
  Error_Handler();
  while (1){}
}

/**
  * @brief This function handles Debug monitor.
  */
void DebugMon_Handler(void)
{
  printf("\r\n[ERROR]: Unexpected Debug Monitor Interrupt\r\n");
  Error_Handler();
  while (1){}
}

/**
  * @brief This function handles Pendable request for system service.
  */
void PendSV_Handler(void)
{
  printf("\r\n[ERROR]: Unexpected PendSV Interrupt\r\n");
  Error_Handler();
  while (1){}
}

/**
  * @brief This function handles System tick timer.
  */
void SysTick_Handler(void)
{
  HAL_IncTick();
  SysTickFunction();
}

/******************************************************************************/
/* STM32F4xx Peripheral Interrupt Handlers                                    */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_stm32f4xx.s).                    */
/******************************************************************************/

/**
  * @brief This function handles TIM4 global interrupt.
  */
void TIM4_IRQHandler(void)
{
  HAL_TIM_IRQHandler(&htim4);
}

/**
  * @brief This function handles DMA2 stream0 global interrupt.
  */
void DMA2_Stream0_IRQHandler(void)
{
  HAL_DMA_IRQHandler(&hdma_adc1);
}

/**
  * @brief This function handles USB On The Go FS global interrupt.
  */
void OTG_FS_IRQHandler(void)
{
  HAL_PCD_IRQHandler(&hpcd_USB_OTG_FS);
}

/*Period Elapsed Callback. This function is automatically called by the HAL library every time the timer finishes a cycle.*/
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM4) { // Or a dedicated 1ms timer like TIM3
        updateEncoders(); 
        updatePID();      
    }
}