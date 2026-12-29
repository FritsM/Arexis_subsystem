#ifndef MAIN_H
#define MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f4xx_hal.h"

void Error_Handler(void);

/* STM32F4DISCOVERY onboard LEDs (active high). */
#define LED_GREEN_Pin      GPIO_PIN_12
#define LED_ORANGE_Pin     GPIO_PIN_13
#define LED_RED_Pin        GPIO_PIN_14
#define LED_BLUE_Pin       GPIO_PIN_15
#define LED_GPIO_Port      GPIOD

/* One analogue laboratory tone input: ADC1 channel 1, PA1. */
#define AUDIO_IN_Pin       GPIO_PIN_1
#define AUDIO_IN_GPIO_Port GPIOA

#ifdef __cplusplus
}
#endif

#endif /* MAIN_H */
