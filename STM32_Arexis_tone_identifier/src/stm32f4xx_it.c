/**
  * @file stm32f4xx_it.c
  * @brief Interrupt handlers for this standalone educational project.
  */
#include "main.h"

/* HAL millisecond time base. */
void SysTick_Handler(void)
{
  HAL_IncTick();
}
