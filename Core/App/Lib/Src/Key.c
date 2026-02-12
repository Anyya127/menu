#include "Key.h"
#include "main.h"
#include "stm32f1xx_hal_gpio.h"
#include <stdint.h>

uint8_t Key_Num;

uint8_t Key_GetNum(void) {

  uint8_t Temp;
  if (Key_Num) {
    Temp = Key_Num;
    Key_Num = 0;
    return Temp;
  }
  return 0;
}

uint8_t Key_GetState(void) {
  if (HAL_GPIO_ReadPin(Key1_GPIO_Port, Key1_Pin) == 0) {
    return 1;
  }
  if (HAL_GPIO_ReadPin(Key2_GPIO_Port, Key2_Pin) == 0) {
    return 2;
  }
  if (HAL_GPIO_ReadPin(Key3_GPIO_Port, Key3_Pin) == 0) {
    return 3;
  }
  if (HAL_GPIO_ReadPin(Key4_GPIO_Port, Key4_Pin) == 0) {
    return 4;
  }
  if (HAL_GPIO_ReadPin(Key5_GPIO_Port, Key5_Pin) == 0) {
    return 5;
  }
  return 0;
}

void Key_Tick(void) {
  static uint8_t Count;
  static uint8_t CurrState, PrevState;
  Count++;
  if (Count >= 20) {
    Count = 0;
    PrevState = CurrState;
    CurrState = Key_GetState();

    if (CurrState == 0 && PrevState != 0) {
      Key_Num = PrevState;
    }
  }
}