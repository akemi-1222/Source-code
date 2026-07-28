//treasure.cpp
#include <iostream>
using namespace std;
#define CONIOEX
#include "conioex.h"
#include <windows.h>
#include "treasure.h"
#include "main.h"

//==== 定義・マクロ定義 ====
#define SIZE_X (26)
#define SIZE_Y (21)

//BMP → 数字ドット変換用
unsigned char TreasureDot[2][SIZE_Y][SIZE_X];

void LoadTreasureBMP(int m,const char* filename)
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
            TreasureDot[m][y][x] = ColorToIndex(col);
        }
    }
}

void InitTreasure(void)
{
    // ShowMsg 用（slot 0）
    LoadTreasureBMP(0, "treasure.bmp"); // 初期表示
    // ShowMsg2 用（slot 1）
    LoadTreasureBMP(1, "treasure2.bmp"); // 初期表示
}

void UpdateTreasure(void)
{

}

void DrawTreasure(CHAR_INFO* buffer)
{
    int baseX = 90;
    int baseY = 7;

    int m = 0;
    if (open) m = 1;

    for (int y = 0; y < SIZE_Y; y++)
    {
        for (int x = 0; x < SIZE_X; x++)
        {
            unsigned char c = TreasureDot[m][y][x];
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


    if(open)  SetMode(MODE_CLEAR);
}

void EndTreasure(void)
{
}