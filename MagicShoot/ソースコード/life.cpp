//life.cpp
#include <iostream>
using namespace std;
#define CONIOEX
#include "conioex.h"
#include <windows.h>
#include "life.h"
#include "main.h"

//==== 定義・マクロ定義 ====
#define SIZE_X (41)
#define SIZE_Y (11)

//BMP → 数字ドット変換用
unsigned char LifeDot[SIZE_Y][SIZE_X];

//==== BMP読み込み（Windows API）====
void LoadLifeBMP(const char* filename)
{
    HBITMAP hBmp = (HBITMAP)LoadImageA(
        NULL,
        filename,
        IMAGE_BITMAP,
        0, 0,
        LR_LOADFROMFILE
    );
    if (!hBmp) return;

    HDC memdc = CreateCompatibleDC(NULL);
    SelectObject(memdc, hBmp);

    for (int y = 0; y < SIZE_Y; y++)
    {
        for (int x = 0; x < SIZE_X; x++)
        {
            COLORREF col = GetPixel(memdc, x, y);
            LifeDot[y][x] = ColorToIndex(col);
        }
    }
}

void InitLife(void)
{
    LoadLifeBMP("life3.bmp");  //BMP読み込み
}

void UpdateLife(void)
{
    if (Lifenum == 1) LoadLifeBMP("life2.bmp");
    if (Lifenum == 2) LoadLifeBMP("life1.bmp");
    if (Lifenum >= 3) SetMode(MODE_GAMEOVER);
}

void DrawLife(CHAR_INFO* buffer)
{
    int baseX = 5;
    int baseY = 3;

    for (int y = 0; y < SIZE_Y; y++)
    {
        for (int x = 0; x < SIZE_X; x++)
        {
            unsigned char c = LifeDot[y][x];
            if (c == 0) continue;

            int sx = baseX + x * 2;   //横を2倍
            int sy = baseY + y;

            int index1 = sy * SCREEN_W + sx;
            int index2 = sy * SCREEN_W + (sx + 1);

            buffer[index1].Char.AsciiChar = ' ';
            buffer[index1].Attributes = c << 4;

            buffer[index2].Char.AsciiChar = ' ';
            buffer[index2].Attributes = c << 4;
        }
    }
}

void EndLife(void)
{

}