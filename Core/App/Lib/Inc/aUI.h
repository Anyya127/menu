#ifndef __AUI_H
#define __AUI_H

#include "Key.h"
#include "oled.h"
#include <stdint.h>

extern uint8_t navigation;

typedef struct {
  char *text;

  uint8_t x;
  uint8_t y;
  uint8_t w;
  uint8_t h;

} Item_Typede;

typedef struct {

  uint8_t item_Num;

} Meun_Typede;

typedef struct {

  uint8_t Px;
  uint8_t Py;
  uint8_t Pw;
  uint8_t Ph;

  uint8_t Nx;
  uint8_t Ny;
  uint8_t Nw;
  uint8_t Nh;

  uint8_t Lx;
  uint8_t Ly;
  uint8_t Lw;
  uint8_t Lh;

} Cursor_Typedef;

void Cursor_Init(Cursor_Typedef *cursor);

void Cursor_Updata(Cursor_Typedef *cursor);
//////////////////////////////////////////////////////////////////////
void Cursor_SetPostion(Cursor_Typedef *cursor, uint8_t x, uint8_t y, uint8_t w,
                       uint8_t h);
void Cursor_Move(Cursor_Typedef *cursor);

// void Cursor_Key(Cursor_Typedef *cursor, meun4 *menu, uint8_t Num);

void Item_SetNew(Item_Typede *Item, char *text, const ASCIIFont *font,
                 uint8_t x, uint8_t y, uint8_t w, uint8_t h);

void Navigation_Updata(void);
#endif