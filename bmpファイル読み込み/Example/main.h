//main.h
#pragma once

//==== 定数・マクロ定義 ====
#define SCREEN_W (230)  //画面の横の長さ 
#define SCREEN_H (70)   //画面の縦の長さ

//==== グローバル変数 ====
extern COLORREF g_ConsolePalette[16];  //パレットの色設定

typedef enum  //列拳型
{
	MODE_GAME,
}mode;

//==== プロトタイプ宣言 ====
unsigned char ColorToIndex(COLORREF col);

void SetSize();  //画面、文字サイズ設定
void HideCursor(); //カーソル非表示
void SetConsoleSize(short width, short height);  //コンソールサイズ設定
void SetFontSize(int size);  //文字サイズ設定
void ClearConsole();  //コンソールクリア
void SetColor();  //色の設定（16色）
void SetMode(mode);