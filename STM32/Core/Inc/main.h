/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  ******************************************************************************
  */
/* USER CODE END Header */
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f1xx_hal.h"

void Error_Handler(void);

#define LCD_RST_Pin       GPIO_PIN_8
#define LCD_RST_GPIO_Port GPIOA
#define LCD_DC_Pin        GPIO_PIN_9
#define LCD_DC_GPIO_Port  GPIOA
#define LCD_CS_Pin        GPIO_PIN_6
#define LCD_CS_GPIO_Port  GPIOB

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
