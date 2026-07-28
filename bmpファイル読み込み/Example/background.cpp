//background.cpp
#include <iostream>
using namespace std;
//#define CONIOEX
//#include "conioex.h"
#include <windows.h>
#include "background.h"
#include "main.h"

//==== 定義・マクロ定義 ====
#define BACKGROUNDSIZE_X (52)

//==== グロバール宣言 ====
int g_scroll = 0;

//BMP → 数字ドット変換用
unsigned char BackgroundDot[SCREEN_H][BACKGROUNDSIZE_X];

//==== BMP読み込み（Windows API）====
void LoadBackgroundBMP(const char* filename)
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

    for (int y = 0; y < SCREEN_H; y++)
    {
        for (int x = 0; x < BACKGROUNDSIZE_X; x++)
        {
            COLORREF col = GetPixel(memdc, x, y);
            BackgroundDot[y][x] = ColorToIndex(col);
        }
    }
}

void InitBackground(void)
{
    LoadBackgroundBMP("background1.bmp");  //BMP読み込み
}

void UpdateBackground(void)
{

}

void DrawBackground(CHAR_INFO* buffer)
{
    for (int y = 0; y < SCREEN_H; y++)
    {
        for (int x = 0; x < SCREEN_W / 2; x++)
        {
            //背景ドットの横をループさせる
            int bgx = (x + g_scroll) % BACKGROUNDSIZE_X;

            unsigned char c = BackgroundDot[y][bgx];
            if (c == 0) continue;

            int sx = x * 2;
            int sy = y;

            int index1 = sy * SCREEN_W + sx;
            int index2 = sy * SCREEN_W + (sx + 1);

            buffer[index1].Char.AsciiChar = ' ';
            buffer[index1].Attributes = c << 4;

            buffer[index2].Char.AsciiChar = ' ';
            buffer[index2].Attributes = c << 4;
        }
    }
}

void EndBackground(void)
{

}