#include "aUI.h"
#include "stm32f1xx_hal_uart.h"
#include "usart.h"
#include <stdint.h>
#include <stdlib.h>

#define CursorMoveSpeed 4

uint8_t navigation = 0;

void Cursor_Init(Cursor_Typedef *cursor) {
  cursor->Lx = 0;
  cursor->Ly = 0;
  cursor->Lw = 0;
  cursor->Lh = 0;
  cursor->Nx = 0;
  cursor->Ny = 0;
  cursor->Nw = 0;
  cursor->Nh = 0;
  cursor->Px = 0;
  cursor->Py = 0;
  cursor->Ph = 0;
  cursor->Pw = 0;
}

void Cursor_Updata(Cursor_Typedef *cursor) {
  OLED_ReversalBlock(cursor->Lx, cursor->Ly, cursor->Lw, cursor->Lh);

  OLED_ReversalBlock(cursor->Nx, cursor->Ny, cursor->Nw, cursor->Nh);

  OLED_ShowFrame();
}

void Cursor_SetPostion(Cursor_Typedef *cursor, uint8_t x, uint8_t y, uint8_t w,
                       uint8_t h) {

  cursor->Px = x;
  cursor->Py = y;
  cursor->Pw = w;
  cursor->Ph = h;
}

void Cursor_Move(Cursor_Typedef *cursor) {

  int errorx = 0, errory = 0, errorw = 0, errorh = 0;

  uint8_t flag = 0;

  while (!flag) {
    if (cursor->Nx == cursor->Px && cursor->Ny == cursor->Py &&
        cursor->Nw == cursor->Pw && cursor->Nh == cursor->Ph) {
      flag = 1;
    }
    errorx = cursor->Px - cursor->Nx;
    errory = cursor->Py - cursor->Ny;
    errorw = cursor->Pw - cursor->Nw;
    errorh = cursor->Ph - cursor->Nh;

    cursor->Lx = cursor->Nx;
    cursor->Ly = cursor->Ny;
    cursor->Lw = cursor->Nw;
    cursor->Lh = cursor->Nh;

    if (errorx < CursorMoveSpeed && errorx > 0) {
      cursor->Nx = cursor->Nx + 1;
    } else if (errorx >= CursorMoveSpeed) {
      cursor->Nx = cursor->Nx + (errorx / CursorMoveSpeed);
    }

    if (errory < CursorMoveSpeed && errory > 0) {
      cursor->Ny = cursor->Ny + 1;
    } else if (errory >= CursorMoveSpeed) {
      cursor->Ny = cursor->Ny + (errory / CursorMoveSpeed);
    }

    if (errorw < CursorMoveSpeed && errorw > 0) {
      cursor->Nw = cursor->Nw + 1;
    } else if (errorw >= CursorMoveSpeed) {
      cursor->Nw = cursor->Nw + (errorw / CursorMoveSpeed);
    }

    if (errorh < CursorMoveSpeed && errorh > 0) {
      cursor->Nh = cursor->Nh + 1;
    } else if (errorh >= CursorMoveSpeed) {
      cursor->Nh = cursor->Nh + (errorh / CursorMoveSpeed);
    }

    if (errorx < 0) {
      errorx = abs(errorx);
      if (errorx < CursorMoveSpeed && errorx > 0) {
        cursor->Nx = cursor->Nx - 1;
      } else if (errorx >= CursorMoveSpeed) {
        cursor->Nx = cursor->Nx - (errorx / CursorMoveSpeed);
      }
    }

    if (errory < 0) {
      errory = abs(errory);
      if (errory < CursorMoveSpeed && errory > 0) {
        cursor->Ny = cursor->Ny - 1;
      } else if (errory >= CursorMoveSpeed) {
        cursor->Ny = cursor->Ny - (errory / CursorMoveSpeed);
      }
    }

    if (errorw < 0) {
      errorw = abs(errorw);
      if (errorw < CursorMoveSpeed && errorw > 0) {
        cursor->Nw = cursor->Nw - 1;
      } else if (errorw >= CursorMoveSpeed) {
        cursor->Nw = cursor->Nw - (errorw / CursorMoveSpeed);
      }
    }

    if (errorh < 0) {
      errorh = abs(errorh);
      if (errorh < CursorMoveSpeed && errorh > 0) {
        cursor->Nh = cursor->Nh - 1;
      } else if (errorh >= CursorMoveSpeed) {
        cursor->Nh = cursor->Nh - (errorh / CursorMoveSpeed);
      }
    }

    Cursor_Updata(cursor);
  }
}

// void Cursor_Key(Cursor_Typedef *cursor, meun4 *menu, uint8_t Num) {

//   if (Num == 1) {
//     cursor->Px = menu->IT1.x;
//     cursor->Py = menu->IT1.y;
//     cursor->Pw = menu->IT1.w;
//     cursor->Ph = menu->IT1.h;
//   }
//   if (Num == 2) {
//     cursor->Px = menu->IT2.x;
//     cursor->Py = menu->IT2.y;
//     cursor->Pw = menu->IT2.w;
//     cursor->Ph = menu->IT2.h;
//   }
//   if (Num == 3) {
//     cursor->Px = menu->IT3.x;
//     cursor->Py = menu->IT3.y;
//     cursor->Pw = menu->IT3.w;
//     cursor->Ph = menu->IT3.h;
//   }
//   if (Num == 4) {
//     cursor->Px = menu->IT4.x;
//     cursor->Py = menu->IT4.y;
//     cursor->Pw = menu->IT4.w;
//     cursor->Ph = menu->IT4.h;
//   }
//   if (Num == 0)
//     return;
//   Cursor_Move(cursor);
// }
void Item_SetNew(Item_Typede *Item, char *text, const ASCIIFont *font,
                 uint8_t x, uint8_t y, uint8_t w, uint8_t h) {
  Item->text = text;
  Item->x = x;
  Item->y = y;
  Item->w = w;
  Item->h = h;
  OLED_PrintASCIIString(Item->x, Item->y, Item->text = text, font,
                        OLED_COLOR_NORMAL);
  OLED_ShowFrame();
}

void show(void) {}

void Navigation_Updata(void) {
  uint8_t key;
  key = Key_GetNum();
  if (key == 1) {
    navigation--;
    if (navigation == 0) {
      navigation = 4;
    }
    if (navigation == 5) {
      navigation = 0;
    }
  }
  if (key == 2) {
    navigation++;
    if (navigation == 0) {
      navigation = 4;
    }
    if (navigation == 5) {
      navigation = 0;
    }
  }
}
