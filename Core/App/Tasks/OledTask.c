#include "Key.h"
#include "aUI.h"
#include "cmsis_os2.h"
#include "font.h"
#include "oled.h"
#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_uart.h"
#include "usart.h"
#include <stdint.h>
#include <stdio.h>
#include <sys/_intsup.h>

Cursor_Typedef cursor;

void StartOledTask(void *argument) {
  OLED_NewFrame();

  Item_Typede text;

  uint8_t key;
  uint8_t Num = 0;

  Item_SetNew(&text, "TEXT1", &afont16x8, 0, 0, 40, 16);
  Item_SetNew(&text, "TEXT2", &afont16x8, 0, 16, 40, 16);
  Item_SetNew(&text, "TEXT3", &afont16x8, 0, 32, 40, 16);
  Item_SetNew(&text, "TEXT4", &afont16x8, 0, 48, 40, 16);

  Cursor_Init(&cursor);

  Cursor_SetPostion(&cursor, 0, 0, 40, 16);
  Cursor_Move(&cursor);
  Cursor_SetPostion(&cursor, 0, 16, 40, 16);
  Cursor_Move(&cursor);

  for (;;) {
    Navigation_Updata();
  }
}
