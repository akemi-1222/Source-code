/*
* @file	        Dot.h
* @summary      BMPで書いた絵を数字に変換し画面に出力する
* @summary      このヘッダファイルは未完成のため絶対にincludeしないでください。
* @summary      説明書のように参考とコピペのみで使用するようお願いします。
* @author       HAL名古屋　AT11C 黒木明美
* @date         2026/02/18
*/
#include <iostream>
using namespace std;
#include "conioex.h"
#include <windows.h>
#include "main.h"

#define SCREEN_W (5)
#define SCREEN_H  (5)
#pragma once
CHAR_INFO buffer[SCREEN_W * SCREEN_H];

//==== グローバル変数 ====

//--パレットの色設定
extern COLORREF g_ConsolePalette[16];  
//このままコピペしてヘッダファイルに入れてください（main.hなど）
//main.cppなど、g_ConsolePaletteを使うcppには
COLORREF g_ConsolePalette[16];
//をコピペしてグローバル変数欄に書いてください。

//==== プロトタイプ宣言 ====
unsigned char ColorToIndex(COLORREF col);
//main.hにのみコピペして貼ってください。
//恐らくどのファイルでもmain.hはインクルードするのでmain.hを指定しています。

//=====色を設定する関数=====
void SetColor()
{
    clrscr();
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFOEX info = { 0 };
    info.cbSize = sizeof(CONSOLE_SCREEN_BUFFER_INFOEX);

    // 現在の設定を取得
    GetConsoleScreenBufferInfoEx(hOut, &info);

    //色番号の変更（設定)16
    info.ColorTable[0] = RGB(0, 0, 0);  //黒
    info.ColorTable[1] = RGB(16, 50, 110);  //青（濃）
    info.ColorTable[2] = RGB(22, 70, 154);  //青（中）
    info.ColorTable[3] = RGB(19, 110, 171);  //青（薄）
    info.ColorTable[4] = RGB(102, 19, 21);  //赤
    info.ColorTable[5] = RGB(255, 201, 14);  //黄
    info.ColorTable[6] = RGB(64, 41, 29);  //茶
    info.ColorTable[7] = RGB(255, 199, 182);  //肌
    info.ColorTable[8] = RGB(24, 57, 50);  //緑（濃）
    info.ColorTable[9] = RGB(43, 148, 46);  //緑（薄）
    info.ColorTable[10] = RGB(111, 75, 130); //紫
    info.ColorTable[11] = RGB(255, 255, 255);  //白
    info.ColorTable[12] = RGB(255, 255, 255);  //白
    info.ColorTable[13] = RGB(255, 255, 255);  //白
    info.ColorTable[14] = RGB(255, 255, 255);  //白
    info.ColorTable[15] = RGB(255, 255, 255);  //白
    //info.ColorTable[16] = RGB(255, 255, 255);  //白

    // 設定を反映
    SetConsoleScreenBufferInfoEx(hOut, &info);
    for (int i = 0; i < 16; i++)
    {
        g_ConsolePalette[i] = info.ColorTable[i];
    }
}
//=====使い方=====
//main.cppの下の方にこの関数をコピペする。（この関数を使うcppにコピペ）
//main関数の中などに SetColor(); と書くことで色を使えるようにする。
//RGBは16色まで使えて、数字を変えることで自分の好きな色に設定できます。
//16色も使わない場合は添え字が大きい数字から、行ごと消して大丈夫です。



//==== BMPの色が完全一致で表示 ====
unsigned char ColorToIndex(COLORREF col)
{
    for (int i = 0; i < 16; i++)
    {
        if (col == g_ConsolePalette[i])
            return (unsigned char)i;
    }
    return 0;
}
//=====使い方=====
//main.cppの下の方にこの関数をコピペする。（この関数を使うcppにコピペ）
//BMPで使っている色とSetColorで指定したRGBの色が異なっていると表示されないので
//完全一致するようにRGBを確認しながらBMPの絵をかいてください。


//画面2次元バッファを一括描画
//WindowsのコンソールAPIを使用
HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);  //windowsの画面出力用ハンドルを取得
SMALL_RECT rect = { 0,0,SCREEN_W - 1,SCREEN_H - 1 };  //描画する画面領域を指定
COORD size = { SCREEN_W, SCREEN_H };  //描画のバッファサイズ
COORD pos = { 0,0 };  //バッファのどこから描画を開始するか（この場合左上から）
WriteConsoleOutput(hConsole, buffer, size, pos, &rect);  //上記をまとめたメインの処理
//=====使い方=====
//main.cppなどSceneを管理しているcppののDraw()の中にコピペ（一番最後部分にかく）
//自分でSCREEN_WとSCREEN_Hをdefineで指定してください。




//BMP → 数字ドット変換用
unsigned char PlayerDot[PLAYERSIZE_Y][PLAYERSIZE_X];
//=====使い方=====
//BMPを読み込むのに必要です。
//PLAYERSIZE_XとYはプレイヤーのbmpの大きさを自分でdefineで指定してください。
//プレイヤーのcppのグローバル変数の下に書いてください。
//（プレイヤーではなく背景の場合も同様です。BackgroundDot[Y][X] のようにする）



//==== BMP読み込み（Windows API）====
void LoadPlayerBMP(const char* filename)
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

    for (int y = 0; y < PLAYERSIZE_Y; y++)
    {
        for (int x = 0; x < PLAYERSIZE_X; x++)
        {
            COLORREF col = GetPixel(memdc, x, y);
            PlayerDot[y][x] = ColorToIndex(col);
        }
    }
}
//=====使い方=====
//BMPを読み込みます。
//プレイヤーのcppのInitの前などにこのままコピペして書いてください。
//UpdatePlayer()などで使いたい場面で LoadPlayerBMP("player1.bmp"); と書いてください。
//初期化でも同様に最初使いたい絵を LoadPlayerBMP("使いたい絵のファイル名")とする。
//（プレイヤーではなく背景の場合も同様です。
// 関数名をLoadBGDotに改名してPLAYERSIZE_X,Yを使いたいサイズにする。）

//=======================================================================================
//この下はあくまでも例ですがプレイヤーと背景のDrawを書いています。
//自分の作りたい動きに合わせて編集してみてください。

//==== プレイヤーのDraw例 =====
void DrawPlayer(CHAR_INFO* buffer)
{
    int baseX = (int)g_player.fPosX;
    int baseY = (int)g_player.fPosY;

    for (int y = 0; y < PLAYERSIZE_Y; y++)
    {
        for (int x = 0; x < PLAYERSIZE_X; x++)
        {
            int drawX = x;
            int dotPosSetting = 0;

            //右向きのとき
            if (g_player.fDirect == -1)
            {
                drawX = PLAYERSIZE_X - 1 - x;
                dotPosSetting = -12;
            }

            unsigned char c = PlayerDot[y][drawX];
            if (c == 0) continue;

            int sx = baseX + x * 2;   //横を2倍
            int sy = baseY + y;

            if (sx < 0 || sx + 1 >= SCREEN_W ||
                sy < 0 || sy >= SCREEN_H)
                continue;

            int index1 = sy * SCREEN_W + sx + dotPosSetting;
            int index2 = sy * SCREEN_W + (sx + 1) + dotPosSetting;

            buffer[index1].Char.AsciiChar = ' ';
            buffer[index1].Attributes = c << 4;

            buffer[index2].Char.AsciiChar = ' ';
            buffer[index2].Attributes = c << 4;
        }
    }

}

//=====使い方=====
//ヘッダファイルでプロトタイプ宣言をし、
//mainなどのSceneManagerのDraw関数の中にDrawPlayer(buffer);と書く。
//この時必ず背景を先に書いてください。
//(例)
void Draw(void)
{
    // バッファクリア
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++)
    {
        buffer[i].Char.AsciiChar = ' ';
        buffer[i].Attributes = 0;
    }

    switch (g_mode)
    {
    case MODE_TITLE:
        DrawTitle();
        break;
    case MODE_GAME:
        DrawBackground(buffer);
        DrawPlayer(buffer);
        break;
    }
}



//==== 背景====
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
//=====使い方=====
//プレイヤーと同じ使い方です。
//SCREEN_H, SCREEN_Wには画面のサイズを
//BACKGROUNDSIZE_X には背景の横の長さを書いてください。
//今回は1枚をループさせていますが、端がつながるようにbmpを書いた場合は
//3枚とかでもループさせられるので背景を大きく変えたい人はやってみてください。



//最後に1例として、main.cpp/h , player.cpp/h, background.cpp/h の
//サンプルをファイルに入れてあるので、書き方が分からない時にご参照ください。