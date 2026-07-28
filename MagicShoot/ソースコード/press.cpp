//press.cpp
#include <iostream>
using namespace std;
#define CONIOEX
#include "conioex.h"
#include <windows.h>
#include "press.h"
#include "main.h"
#include "player.h"


//==== 定義・マクロ定義 ====
#define SIZE_X (50)
#define SIZE_Y (34)

//BMP → 数字ドット変換用
unsigned char PressDot[SIZE_Y][SIZE_X];

//==== BMP読み込み（Windows API）====
void LoadPressBMP(const char* filename)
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
            PressDot[y][x] = ColorToIndex(col);
        }
    }
}

void InitPress(void)
{
    LoadPressBMP("pressx.bmp");  //BMP読み込み
}

void UpdatePress(void)
{
    

}

void DrawPress(CHAR_INFO* buffer)
{
    int baseX = 145;
    int baseY = 2;

    for (int y = 0; y < SIZE_Y; y++)
    {
        for (int x = 0; x < SIZE_X; x++)
        {
            unsigned char c = PressDot[y][x];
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

void EndPress(void)
{

}