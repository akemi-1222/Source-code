//gameover.cpp
#include <iostream>
using namespace std;
#define CONIOEX
#include "conioex.h"
#include <windows.h>
#include "gameover.h"

#include "main.h"
#include "title.h"
#include "map.h"
#include "msg.h"
#include "change.h"
#include "stage1.h"
#include "stage2.h"
#include "player.h"
#include "life.h"
#include "enemy.h"
#include "boss.h"
#include "bullet.h"

//==== 定義・マクロ定義 ====
#define SIZE_X (79)
#define SIZE_Y (27)

static mode g_retryMode = MODE_GAME;

//BMP → 数字ドット変換用
unsigned char GameoverDot[SIZE_Y][SIZE_X];

//==== BMP読み込み（Windows API）====
void LoadGameoverBMP(const char* filename)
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
            GameoverDot[y][x] = ColorToIndex(col);
        }
    }
}

void SetRetryMode(mode m)
{
    if (m == MODE_GAME || m == MODE_GAME2)
        g_retryMode = m;
}

//再挑戦/戻る時に使う「初期化まとめ」
void ResetForRetry(mode nextMode)
{
    reinport();          //入力の押しっぱなし対策
    ShowPress = false;
    ShowMsg = false;
    ShowMsg2 = false;
    ShowMsg3 = false;
    ShowMsg4 = false;
    stage1 = false;
    stage2 = false;
    map = false;
    open = false;
    
    //isstage1 = false;
    //isstage2 = false;
    ShowChange = false;

    Lifenum = 0;         //ライフを戻す（あなたは「3でゲームオーバー」なので0へ）
    g_scroll = 0.0f;
    g_scroll2 = 0.0f;

    //ここから「ゲームを最初の状態に戻す初期化」
    InitMap();
    InitMsg();
    InitChange();
    InitStage1();
    InitStage2();
    InitLife();
    InitEnemy();
    InitBoss();
    InitBullet();
    InitPlayer(nextMode);
}

//サウンド
static void StartGameOverBGM()
{
    if (s_mp3 != 0) return; // 既に開いているなら何もしない

    char fileMP3[50] = "gameover.mp3";
    s_mp3 = opensound(fileMP3);
    if (s_mp3 == 0)
    {
        // 失敗してもゲーム終了しない（不安定になるので）
        // printf("MP3 open failed.\n");
        return;
    }

    // ループしたいなら playsound(s_mp3, 1);
    // 1回だけなら 0
    playsound(s_mp3, 1); //ループ
}

void InitGameOver()
{
    LoadGameoverBMP("gameover.bmp");  //BMP読み込み
}

void UpdateGameOver()
{
    StartGameOverBGM();

    //ゲームオーバー開始直後の初期化（1回だけ）
    static bool inited = false;
    static int waitTimer = 0;

    if (!inited)
    {
        inited = true;
        waitTimer = 0;

        // 押しっぱなし事故防止もここで初期化
        reinport();
    }

    // ★待ち時間（60 = 約1秒 / 120 = 約2秒）
    const int WAIT_FRAMES = 60;

    if (waitTimer < WAIT_FRAMES)
    {
        waitTimer++;
        return; // ★まだ入力を受け付けない
    }

    // ここから下は「待ち時間が終わったら」動く

    static bool oldX = false;
    static bool oldO = false;

    bool nowX = (inport(PJ1_BTNS) == 2); // ×
    bool nowO = (inport(PJ1_BTNS) == 4); // ○

    // × 再挑戦
    if (nowX && !oldX)
    {
        // 次回ゲームオーバーのために初期化フラグを戻す
        inited = false;

        ResetForRetry(g_retryMode);

        if (g_retryMode == MODE_GAME)  InitStage1();
        if (g_retryMode == MODE_GAME2) InitStage2();

        SetMode(g_retryMode);
        return;
    }

    // ○ マップへ戻る
    if (nowO && !oldO)
    {
        inited = false;

        ResetForRetry(MODE_MAP);
        SetMode(MODE_MAP);
   
        return;
    }

    oldX = nowX;
    oldO = nowO;
}

void DrawGameOver(CHAR_INFO* buffer)
{
    int baseX = 35;
    int baseY = 20;

    for (int y = 0; y < SIZE_Y; y++)
    {
        for (int x = 0; x < SIZE_X; x++)
        {
            unsigned char c = GameoverDot[y][x];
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

void EndGameOver()
{
    StopBGM();
}

