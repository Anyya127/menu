#include "Key.h"
#include "cmsis_os2.h"
#include "font.h"
#include "oled.h"
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_uart.h"
#include "usart.h"
#include <stdint.h>
#include <stdio.h>

void StartOledTask(void *argument) {

  char str[] = "Hellow word";

  OLED_NewFrame();
  OLED_PrintASCIIString(0, 0, str, &afont16x8, OLED_COLOR_NORMAL);
  OLED_ReadBlock(0, 0, 128, 16);
  OLED_MySetBlock(0, 25, OLED_COLOR_REVERSED);
  OLED_ShowFrame();

  for (;;) {
    osDelay(10);
  }
}
