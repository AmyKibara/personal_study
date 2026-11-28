
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f4xx_hal.h"


void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);
int _write(int file, char *ptr, int len);

/* Private defines -----------------------------------------------------------*/
#define STATUS_LED_Pin GPIO_PIN_13
#define STATUS_LED_GPIO_Port GPIOC
#define RightEncoderCh1_Pin GPIO_PIN_0
#define RightEncoderCh1_GPIO_Port GPIOA
#define RightEncoderCh2_Pin GPIO_PIN_1
#define RightEncoderCh2_GPIO_Port GPIOA
#define LeftReceiver_Pin GPIO_PIN_4
#define LeftReceiver_GPIO_Port GPIOA
#define FrontLeftReceiver_Pin GPIO_PIN_5
#define FrontLeftReceiver_GPIO_Port GPIOA
#define FrontRightReceiver_Pin GPIO_PIN_6
#define FrontRightReceiver_GPIO_Port GPIOA
#define RightReceiver_Pin GPIO_PIN_7
#define RightReceiver_GPIO_Port GPIOA
#define LeftEmitter_Pin GPIO_PIN_0
#define LeftEmitter_GPIO_Port GPIOB
#define FrontLeftEmitter_Pin GPIO_PIN_1
#define FrontLeftEmitter_GPIO_Port GPIOB
#define FrontRightEmitter_Pin GPIO_PIN_2
#define FrontRightEmitter_GPIO_Port GPIOB
#define LED_MOVE_Pin GPIO_PIN_10
#define LED_MOVE_GPIO_Port GPIOB
#define BUTTON_Pin GPIO_PIN_14
#define BUTTON_GPIO_Port GPIOB
#define LeftEncoderCh1_Pin GPIO_PIN_8
#define LeftEncoderCh1_GPIO_Port GPIOA
#define LeftEncoderCh2_Pin GPIO_PIN_9
#define LeftEncoderCh2_GPIO_Port GPIOA
#define RightEmitter_Pin GPIO_PIN_3
#define RightEmitter_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
