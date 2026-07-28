//=============================
// clear.cpp
//=============================
#include <iostream>
using namespace std;
#define CONIOEX
#include "conioex.h"
#include <windows.h>

#include "clear.h"
#include "main.h"
#include "title.h"

// ★宣言（main.cpp に実体がある想定）
void ResetAllForNewGameFromOutside(void);

//=============================
// clear.bmp サイズ（必要なら変更）
//=============================
static const int CLEAR_W = 88;   // bmpの横（ピクセル）
static const int CLEAR_H = 20;   // bmpの縦（ピクセル）

// BMP → 数字ドット
static unsigned char ClearDot[CLEAR_H][CLEAR_W];

// 演出用
static float g_clearY = 0.0f;
static float g_clearSpeed = 1.0f;
static bool  g_clearFixed = false;
static int   g_afterFixTimer = 0;  // 固定後の経過フレーム

//=============================
// 押しっぱなし対策（Clear専用）
//=============================
static bool s_prevPress = false;
static bool s_waitRelease = true;   // 一度離すまで受け付けない
static int  s_inputLockTimer = 0;   // クリア突入直後の無視（保険）

//=============================
// BMP読み込み
//=============================
void LoadClearBMP(const char* filename)
{
    HBITMAP hBmp = (HBITMAP)LoadImageA(
        NULL, filename, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE
    );
    if (!hBmp) return;

    HDC memdc = CreateCompatibleDC(NULL);
    HGDIOBJ old = SelectObject(memdc, hBmp);

    for (int y = 0; y < CLEAR_H; y++)
    {
        for (int x = 0; x < CLEAR_W; x++)
        {
            COLORREF col = GetPixel(memdc, x, y);
            ClearDot[y][x] = ColorToIndex(col);
        }
    }

    //// ★必ず解放（リーク防止）
    //SelectObject(memdc, old);
    //DeleteDC(memdc);
    //DeleteObject(hBmp);
}

//サウンド
static void StartClearBGM()
{
    if (s_mp3 != 0) return; // 既に開いているなら何もしない

    char fileMP3[50] = "clear.mp3";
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


//=============================
// 初期化
//=============================
void InitClear(void)
{
    LoadClearBMP("clear.bmp");

    // 画面の上から落ちてくる
    g_clearY = (float)(-CLEAR_H);
    g_clearSpeed = 1.2f;      // 落下速度（好みで）
    g_clearFixed = false;
    g_afterFixTimer = 0;

    // 入力対策初期化
    bool nowPress = (inport(PJ1_BTNS) == 4);

    // 押してたら「離すまで待つ」
    s_waitRelease = nowPress;
    s_prevPress = nowPress;

    // クリア突入直後は少し無視
    s_inputLockTimer = 10;

    reinport();
}

//=============================
// 更新
//=============================
void UpdateClear(void)
{
    StartClearBGM();

    bool nowPress = (inport(PJ1_BTNS) == 4);

    // ★突入直後の保険：少しだけ入力無視
    if (s_inputLockTimer > 0)
    {
        s_inputLockTimer--;
        s_prevPress = nowPress;
        return;
    }

    // 押しっぱなし対策：一度「離す」まで受け付けない
    if (s_waitRelease)
    {
        if (!nowPress) s_waitRelease = false; // 離したら解除
        s_prevPress = nowPress;
        return;
    }

    // 押した瞬間だけ true
    bool pressEdge = (nowPress && !s_prevPress);
    s_prevPress = nowPress;

    // 目標位置（真ん中よりちょい上）
    int targetY = (SCREEN_H / 2) - (CLEAR_H / 2) + 10;
    if (targetY < 0) targetY = 0;

    if (!g_clearFixed)
    {
        g_clearY += g_clearSpeed;

        if ((int)g_clearY >= targetY)
        {
            g_clearY = (float)targetY;
            g_clearFixed = true;
            g_afterFixTimer = 0;

            // 固定した瞬間に押してたら、離すまで待つ（事故防止）
            s_waitRelease = nowPress;
        }
    }
    else
    {
        // 固定後、少し経過（必要なら演出待ち）
        g_afterFixTimer++;

        // 固定後に「押した瞬間」でタイトルへ（＋全リセット）
        if (pressEdge)
        {
            ResetAllForNewGameFromOutside();
            clrscr();
            reinport();
            SetMode(MODE_TITLE);
            InitTitle(); 
            reinport();
        }
    }
}

//=============================
// 描画（buffer描画）
//=============================
void DrawClear(CHAR_INFO* buffer)
{
    // 横2倍表示なので中央寄せ（収まらない場合は左右が欠ける）
    int baseX = (SCREEN_W - (CLEAR_W * 2)) / 2;
    int baseY = (int)g_clearY;

    for (int y = 0; y < CLEAR_H; y++)
    {
        int sy = baseY + y;
        if (sy < 0 || sy >= SCREEN_H) continue;

        for (int x = 0; x < CLEAR_W; x++)
        {
            unsigned char c = ClearDot[y][x];
            if (c == 0) continue;

            int sx = baseX + x * 2; // 横2倍
            if (sx < 0 || sx + 1 >= SCREEN_W) continue;

            int idx1 = sy * SCREEN_W + sx;
            int idx2 = sy * SCREEN_W + (sx + 1);

            buffer[idx1].Char.AsciiChar = ' ';
            buffer[idx1].Attributes = c << 4;

            buffer[idx2].Char.AsciiChar = ' ';
            buffer[idx2].Attributes = c << 4;
        }
    }
}

void EndClear(void)
{
    StopBGM();
}