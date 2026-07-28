//map.cpp
#include <iostream>
using namespace std;
#define CONIOEX
#include "conioex.h"
#include <windows.h>
#include "map.h"
#include "main.h"

//==== 定義・マクロ定義 ====
#define MAPSIZE_X (52)

//BMP → 数字ドット変換用
unsigned char MapDot[SCREEN_H][MAPSIZE_X];

//==== BMP読み込み（Windows API）====
void LoadMapBMP(const char* filename)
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
        for (int x = 0; x < MAPSIZE_X; x++)
        {
            COLORREF col = GetPixel(memdc, x, y);
            MapDot[y][x] = ColorToIndex(col);
        }
    }
}

//サウンド
static void StartMapBGM()
{
    if (s_mp3 != 0) return; // 既に開いているなら何もしない

    char fileMP3[50] = "map.mp3";
    s_mp3 = opensound(fileMP3);
    if (s_mp3 == 0)
    {
        // 失敗してもゲーム終了しない（不安定になるので）
        // printf("MP3 open failed.\n");
        return;
    }

    // ループしたいなら playsound(s_mp3, 1);
    // 1回だけなら 0
    playsound(s_mp3, 1); //タイトルはループ
}

void InitMap(void)
{
    LoadMapBMP("map.bmp");  //BMP読み込み
}

void UpdateMap(void)
{
    StartMapBGM();
    
}

void DrawMap(CHAR_INFO* buffer)
{
    for (int y = 0; y < SCREEN_H; y++)
    {
        for (int x = 0; x < SCREEN_W / 2; x++)
        {
            //背景ドットの横をループさせる
            int bgx = x % MAPSIZE_X;

            unsigned char c = MapDot[y][bgx];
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

void EndMap(void)
{
    StopBGM();
}
