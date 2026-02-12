
#include "Key.h"
#include "cmsis_os2.h"
#include "main.h"
#include "stm32f1xx_hal_uart.h"
#include <stdint.h>

void StartKeyTask(void *argument) {

  for (;;) {

    osDelay(10);
  }
}
