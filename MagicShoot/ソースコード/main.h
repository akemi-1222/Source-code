//main.h
#pragma once

//==== 定数・マクロ定義 ====
#define SCREEN_W (230)  //画面の横の長さ
#define SCREEN_H (70)   //画面の縦の長さ

//==== グローバル変数 ====
extern COLORREF g_ConsolePalette[16];  //パレットの色設定
extern bool ShowPress;                 //pressxの文字の表示フラグ
extern bool ShowMsg;                   //メッセージ表示フラグ
extern bool ShowMsg2;				   //メッセージ表示フラグ
extern bool ShowMsg3;				   //メッセージ表示フラグ
extern bool ShowMsg4;				   //メッセージ表示フラグ
extern bool stage1;					   //ステージ１のフラグ
extern bool stage2;					   //ステージ２のフラグ
extern bool map;					   //マップのフラグ
extern bool open;
extern bool Boss1Dead;				   //ボス１の死のフラグ
extern bool Boss2Dead;				   //ボス2の死のフラグ
extern bool ShowChange;                //トランザクション表示フラグ
extern float Lifenum;                  //ライフの値

typedef enum  //列拳型
{
	MODE_TITLE = 1,
	MODE_MAP,
	MODE_GAME,
	MODE_GAME2,
	MODE_GAMEOVER,
	MODE_CLEAR
}mode;

//エフェクトサウンド
static INT_PTR s_mp3 = 0;

static void StartSelectBGM()
{
    if (s_mp3 != 0) return; // 既に開いているなら何もしない

    char fileMP3[50] = "select.mp3";
    s_mp3 = opensound(fileMP3);
    if (s_mp3 == 0)
    {
        // 失敗してもゲーム終了しない（不安定になるので）
        // printf("MP3 open failed.\n");
        return;
    }

    // ループしたいなら playsound(s_mp3, 1);
    // 1回だけなら 0
    playsound(s_mp3, 0); //タイトルはループ
}

static void StopBGM()
{
    if (s_mp3 == 0) return;
    stopsound(s_mp3);
    closesound(s_mp3);
    s_mp3 = 0;
}

//==== プロトタイプ宣言 ====
unsigned char ColorToIndex(COLORREF col);  //RGB→パレット番号変換

void SetSize();  //画面、文字サイズ設定
void SetColor();  //色の設定（16色）
void SetMode(mode);  //ゲームモード変更


