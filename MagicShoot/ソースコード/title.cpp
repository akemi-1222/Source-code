//=============================
// title.cpp
//=============================
#include <iostream>
using namespace std;
#define CONIOEX
#include "conioex.h"
#include <windows.h>

#include "title.h"
#include "main.h"

//==================================================
// 4フレーム分のドット
//==================================================
static unsigned char TitleDot[4][SCREEN_H][SCREEN_W];

//==================================================
// 内部：BMP読み込み（frame指定）
//==================================================
static void LoadTitleBMP(int frame, const char* filename)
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
    HGDIOBJ old = SelectObject(memdc, hBmp);

    for (int y = 0; y < SCREEN_H; y++)
    {
        for (int x = 0; x < SCREEN_W; x++)
        {
            COLORREF col = GetPixel(memdc, x, y);
            TitleDot[frame][y][x] = ColorToIndex(col);
        }
    }

    SelectObject(memdc, old);
    DeleteDC(memdc);
    DeleteObject(hBmp);
}

//==================================================
// タイトル状態
// 0: intro再生（1->4 1回だけ）
// 1: idle（3<->4 交互）
// 2: 押下後の待ち（title4固定→少し待ってMAP）
//==================================================
static int  s_state = 0;
static int  s_frame = 0;     // 0..3
static int  s_timer = 0;

// 押しっぱなし対策
static bool s_prevPress = false;
static bool s_waitRelease = true; // 一度ボタンを離すまで開始を受け付けない
static int  s_inputLockTimer = 0; // タイトル復帰直後の数フレーム無視（保険）

// 好みで調整
static const int INTRO_INTERVAL = 10;   // introのフレーム間隔
static const int IDLE_INTERVAL = 22;   // idleで3/4を切り替える間隔
static const int START_DELAY = 30;   // 押してからMAPへ行くまでの待ち

//サウンド
static void StartTitleBGM()
{
    if (s_mp3 != 0) return; // 既に開いているなら何もしない

    char fileMP3[50] = "title.mp3";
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

void InitTitle(void)
{
    LoadTitleBMP(0, "title1.bmp");
    LoadTitleBMP(1, "title2.bmp");
    LoadTitleBMP(2, "title3.bmp");
    LoadTitleBMP(3, "title4.bmp");

    s_state = 0;
    s_frame = 0;
    s_timer = 0;

    bool nowPress = (inport(PJ1_BTNS) == 4);

    // 押してたら離すまで待つ
    s_waitRelease = nowPress;

    // タイトル直後の入力無視（保険）
    s_inputLockTimer = 10;

    // エッジ判定用
    s_prevPress = nowPress;

    reinport();

    StartTitleBGM();
}

void UpdateTitle(void)
{
    bool nowPress = (inport(PJ1_BTNS) == 4);

    // タイトルに戻った直後の保険：少しだけ入力無視
    if (s_inputLockTimer > 0)
    {
        s_inputLockTimer--;
        s_prevPress = nowPress;
        return;
    }

    // 押しっぱなし対策：一度「離す」まで開始を受け付けない
    if (s_waitRelease)
    {
        if (!nowPress) s_waitRelease = false;
        s_prevPress = nowPress;
        return;
    }

    bool pressEdge = (nowPress && !s_prevPress);
    s_prevPress = nowPress;

    // 押されたら：いつでもtitle4固定 → 少し待ってMAP
    if (pressEdge)
    {
        StopBGM();
        StartSelectBGM();
        s_state = 2;
        s_frame = 3;
        s_timer = 0;

        // 押した直後は、次は離すまで受け付けない（戻ってきた時の事故防止）
        s_waitRelease = true;

        reinport();
    }

    if (s_state == 0)
    {
        s_timer++;
        if (s_timer >= INTRO_INTERVAL)
        {
            s_timer = 0;
            if (s_frame < 3) s_frame++;

            if (s_frame >= 3)
            {
                s_state = 1;
                s_timer = 0;
                s_frame = 2;
            }
        }
        return;
    }

    if (s_state == 1)
    {
        s_timer++;
        if (s_timer >= IDLE_INTERVAL)
        {
            s_timer = 0;
            s_frame = (s_frame == 2) ? 3 : 2;
        }
        return;
    }

    if (s_state == 2)
    {
        s_timer++;
        if (s_timer >= START_DELAY)
        {
            StopBGM();
            SetMode(MODE_MAP);
            clrscr();
            reinport();
        }
        return;
    }
}

void DrawTitle(CHAR_INFO* buffer)
{
    int f = s_frame;
    if (f < 0) f = 0;
    if (f > 3) f = 3;

    for (int y = 0; y < SCREEN_H; y++)
    {
        for (int x = 0; x < SCREEN_W; x++)
        {
            unsigned char c = TitleDot[f][y][x];
            if (c == 0) continue;

            // 横2倍（※完全に表示したいなら main側も幅2倍が必要）
            int sx = x * 2;
            int sy = y;

            // はみ出しガード（これで落ちはしないが右側は欠ける）
            if (sx < 0 || sx + 1 >= SCREEN_W) continue;

            int index1 = sy * SCREEN_W + sx;
            int index2 = sy * SCREEN_W + (sx + 1);

            buffer[index1].Char.AsciiChar = ' ';
            buffer[index1].Attributes = c << 4;

            buffer[index2].Char.AsciiChar = ' ';
            buffer[index2].Attributes = c << 4;
        }
    }
}

void EndTitle(void)
{
}