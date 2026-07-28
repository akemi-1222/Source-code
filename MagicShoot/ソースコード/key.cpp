//key.cpp
#include <iostream>
using namespace std;
#define CONIOEX
#include "conioex.h"
#include <windows.h> 
#include "key.h"
#include "main.h"
#include "change.h"

//==== 定義・マクロ定義 ====
#define SIZE_X (28)
#define SIZE_Y (16)

//==== グローバル（extern の実体）====
bool key1 = false; //表示するフラグ
bool key2 = false;
bool getkey1 = false;  //持ってるフラグ
bool getkey2 = false;

//BMP → 数字ドット変換用
unsigned char KeyDot[2][SIZE_Y][SIZE_X];

void LoadKeyBMP(int m, const char* filename)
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
            KeyDot[m][y][x] = ColorToIndex(col);
        }
    }
}

void InitKey(void)
{
    key1 = false;
    key2 = false;
    //getkey1 = false;
    //getkey2 = false;

    LoadKeyBMP(0, "key1.bmp"); // 初期表示
    LoadKeyBMP(1, "key2.bmp"); // 初期表示
}

void UpdateKey(void)
{
    if (key1 || key2)
    {
        if (inport(PJ1_BTNS) == 1)
        {
            StopBGM();
            StartSelectBGM();
            if (key1) getkey1 = true;
            if (key2) getkey2 = true;

            map = true;
            ShowChange = true;
            DrawChange();
        }
    }
}

void DrawKey(CHAR_INFO* buffer)
{
    // 表示する鍵がないなら描かない
    //if ((!key1 || getkey1) && (!key2 || getkey2)) return;

    int baseX = 100;
    int baseY = 50;

    int m = 0;

    /*if (key1 && !getkey1) m = 0;
    if (key2 && !getkey2) m = 1;*/
    if (key2) m = 1;      // key2優先
    //else if (key1/* && !getkey1*/) m = 0;

    /*m = 0;*/

    for (int y = 0; y < SIZE_Y; y++)
    {
        for (int x = 0; x < SIZE_X; x++)
        {
            unsigned char c = KeyDot[m][y][x];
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

void EndKey(void)
{

}