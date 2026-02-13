#ifndef __OLED_H__
#define __OLED_H__

#include "font.h"
#include "string.h"
#include <stdint.h>

extern uint8_t OLED_ReadBytes_Fine_Data[2];
extern uint8_t OLED_ReadBlock_Data[1024];
extern uint8_t OLED_ReadBlock_len[1024];
extern uint8_t W;
extern uint8_t H;

typedef enum {
  OLED_COLOR_NORMAL = 0, // 正常模式 黑底白字
  OLED_COLOR_REVERSED    // 反色模式 白底黑字
} OLED_ColorMode;

void OLED_Init();
void OLED_DisPlay_On();
void OLED_DisPlay_Off();

void OLED_NewFrame();
void OLED_ShowFrame();
void OLED_SetPixel(uint8_t x, uint8_t y, OLED_ColorMode color);

void OLED_DrawLine(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2,
                   OLED_ColorMode color);
void OLED_DrawRectangle(uint8_t x, uint8_t y, uint8_t w, uint8_t h,
                        OLED_ColorMode color);
void OLED_DrawFilledRectangle(uint8_t x, uint8_t y, uint8_t w, uint8_t h,
                              OLED_ColorMode color);
void OLED_DrawTriangle(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2,
                       uint8_t x3, uint8_t y3, OLED_ColorMode color);
void OLED_DrawFilledTriangle(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2,
                             uint8_t x3, uint8_t y3, OLED_ColorMode color);
void OLED_DrawCircle(uint8_t x, uint8_t y, uint8_t r, OLED_ColorMode color);
void OLED_DrawFilledCircle(uint8_t x, uint8_t y, uint8_t r,
                           OLED_ColorMode color);
void OLED_DrawEllipse(uint8_t x, uint8_t y, uint8_t a, uint8_t b,
                      OLED_ColorMode color);
void OLED_DrawImage(uint8_t x, uint8_t y, const Image *img,
                    OLED_ColorMode color);

void OLED_PrintASCIIChar(uint8_t x, uint8_t y, char ch, const ASCIIFont *font,
                         OLED_ColorMode color);
void OLED_PrintASCIIString(uint8_t x, uint8_t y, char *str,
                           const ASCIIFont *font, OLED_ColorMode color);
void OLED_PrintString(uint8_t x, uint8_t y, char *str, const Font *font,
                      OLED_ColorMode color);

// ========================== 底层通信函数 ==========================
void OLED_SendCmd(uint8_t cmd);
void OLED_SendData(uint8_t cmd);
// ========================== 显存操作函数 ==========================
void OLED_SetByte_Fine(uint8_t page, uint8_t column, uint8_t data,
                       uint8_t start, uint8_t end, OLED_ColorMode color);
void OLED_SetByte(uint8_t page, uint8_t column, uint8_t data,
                  OLED_ColorMode color);

void OLED_SetBits_Fine(uint8_t x, uint8_t y, uint8_t data, uint8_t len,
                       OLED_ColorMode color);
void OLED_SetBits(uint8_t x, uint8_t y, uint8_t data, OLED_ColorMode color);

void OLED_SetBlock(uint8_t x, uint8_t y, const uint8_t *data, uint8_t w,
                   uint8_t h, OLED_ColorMode color);

uint8_t OLED_ReadByte_Fine(uint8_t page, uint8_t column, uint8_t start,
                           uint8_t end);
uint8_t OLED_ReadByte(uint8_t page, uint8_t column);

void OLED_ReadBits_Fine(uint8_t x, uint8_t y, uint8_t len);
void OLED_ReadBits(uint8_t x, uint8_t y);

void OLED_ReadBlock(uint8_t x, uint8_t y, uint8_t w, uint8_t h);
void OLED_MySetBlock(uint8_t x, uint8_t y, OLED_ColorMode color);

void OLED_CopyBlock(uint8_t x1, uint8_t y1, uint8_t w, uint8_t h, uint8_t x2,
                    uint8_t y2, OLED_ColorMode color);
void OLED_ReversalBlock(uint8_t x, uint8_t y, uint8_t w, uint8_t h);

#endif // __OLED_H__