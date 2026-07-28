//main.cpp
#pragma comment(lib, "winmm.lib")
#include <iostream>
using namespace std;
//#include "conioex.h"
#include <windows.h>
#include "main.h"

#include "background.h"
#include "player.h"

//==== 定数・マクロ定義 ====
#define FONTSIZE (10)   //文字サイズ  
#define FRAMERATE (1000 / 60)

//==== プロトタイプ宣言 ====
void Update(void);
void Draw(void);

//==== グロバール宣言 ====
mode g_mode = MODE_GAME;

CHAR_INFO buffer[SCREEN_W * SCREEN_H];

COLORREF g_ConsolePalette[16];  //パレット

//==== メイン ====
int main(void)
{
    int nExecLastTime;  //最終実行時間
    int nCurrentTime;   //現在時刻

    timeBeginPeriod(1); //分解能（1ミリ秒）

    SetColor();  //色の設定
    SetSize();  //画面、文字サイズの設定

    //==== 初期化処理 ====
    //システム時刻の取得
    nExecLastTime = nCurrentTime = timeGetTime();

    InitBackground();
    InitPlayer();

    while (!GetAsyncKeyState(VK_ESCAPE))
    {
        nCurrentTime = timeGetTime();  //現在時刻の更新

        //--- フレームレートの管理 ---
        if (nCurrentTime - nExecLastTime > FRAMERATE)
        {//待ち時間経過
            nExecLastTime = nCurrentTime;

            //==== 更新処理 ====
            Update();

            //==== 描画処理 =====
            Draw();
        }
    }

    //==== 終了処理 ====
    EndPlayer();

    cout << "終了します" << endl;
    rewind(stdin);
    getchar();

    return 0;
}

void Update(void)
{
    switch (g_mode)
    {
    case MODE_GAME:
        UpdatePlayer();
        break;
    }
}

void Draw(void)
{
    // バッファクリア
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++)
    {
        buffer[i].Char.AsciiChar = ' ';
        buffer[i].Attributes = 0;
    }

    //DrawPlayer();
    switch (g_mode)
    {
    case MODE_GAME:
            DrawBackground(buffer);
            DrawPlayer(buffer);
        break;
    }

    //最後に一括描画
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    SMALL_RECT rect = { 0,0,SCREEN_W - 1,SCREEN_H - 1 };
    COORD size = { SCREEN_W, SCREEN_H };
    COORD pos = { 0,0 };

    WriteConsoleOutput(hConsole, buffer, size, pos, &rect);
}

void SetMode(mode data)
{
    g_mode = data;
}

void SetSize()
{
    // カーソル非表示
    HideCursor();

    // 文字サイズ固定
    SetFontSize(FONTSIZE);

    // 画面サイズ固定（横 × 縦）
    SetConsoleSize(SCREEN_W, SCREEN_H);

    // 画面クリア
    ClearConsole();
}

void HideCursor()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_CURSOR_INFO info;
    info.dwSize = 1;
    info.bVisible = FALSE;

    SetConsoleCursorInfo(hConsole, &info);
}

void SetFontSize(int size)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_FONT_INFOEX cfi = {};
    cfi.cbSize = sizeof(cfi);

    cfi.dwFontSize.X = size;
    cfi.dwFontSize.Y = size;

    wcscpy_s(cfi.FaceName, L"Consolas");

    SetCurrentConsoleFontEx(hConsole, FALSE, &cfi);
}

void SetConsoleSize(short width, short height)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    COORD size = { width, height };
    SetConsoleScreenBufferSize(hConsole, size);

    SMALL_RECT rect = { 0,0,width - 1,height - 1 };
    SetConsoleWindowInfo(hConsole, TRUE, &rect);
}

void ClearConsole()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsole, &csbi);

    DWORD written;
    DWORD cells = csbi.dwSize.X * csbi.dwSize.Y;

    FillConsoleOutputCharacter(
        hConsole,
        ' ',
        cells,
        { 0,0 },
        &written);

    FillConsoleOutputAttribute(
        hConsole,
        csbi.wAttributes,
        cells,
        { 0,0 },
        &written);

    SetConsoleCursorPosition(hConsole, { 0,0 });
}

void SetColor()
{
    ClearConsole();

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_SCREEN_BUFFER_INFOEX info = { 0 };
    info.cbSize = sizeof(CONSOLE_SCREEN_BUFFER_INFOEX);

    // 現在の設定を取得
    GetConsoleScreenBufferInfoEx(hOut, &info);

    //色番号の変更（設定)
    info.ColorTable[0] = RGB( 15,  33,  22);  //黒
    info.ColorTable[1] = RGB( 16,  50, 110);  //青（濃）
    info.ColorTable[2] = RGB( 22,  70, 154);  //青（中）
    info.ColorTable[3] = RGB( 19, 110, 171);  //青（薄）
    info.ColorTable[4] = RGB(102,  19,  21);  //赤
    info.ColorTable[5] = RGB(255, 201,  14);  //黄
    info.ColorTable[6] = RGB( 64,  41,  29);  //茶
    info.ColorTable[7] = RGB(255, 199, 182);  //肌
    info.ColorTable[8] = RGB( 24,  57,  50);  //緑（濃）
    info.ColorTable[9] = RGB( 43, 148,  46);  //緑（薄）
    info.ColorTable[10] = RGB(111,  75, 130); //紫

    // 設定を反映
    SetConsoleScreenBufferInfoEx(hOut, &info);
    for (int i = 0; i < 16; i++)
    {
        g_ConsolePalette[i] = info.ColorTable[i];
    }
}

//BMPの色が完全一致で表示
unsigned char ColorToIndex(COLORREF col)
{
    for (int i = 0; i < 16; i++)
    {
        if (col == g_ConsolePalette[i])
            return (unsigned char)i;
    }
    return 0;
}