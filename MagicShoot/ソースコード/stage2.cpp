//stage2.cpp
#include <iostream>
using namespace std;
#define CONIOEX
#include "conioex.h"
#include <windows.h>
#include "stage2.h"
#include "main.h"
#include "enemy.h"
#include "boss.h"

#define STAGE1SIZE_X (52)

//==== グローバル宣言 ====
int g_scroll2 = 0;
bool g_bossSpawned2 = false;   // ★追加（static禁止）

typedef struct {
    int trigger;
    float y;
    int type;
    bool done;
} SPAWN;

// ★スポーン表もグローバルに（Initでdoneを戻せる）
static SPAWN g_spawns[] = {
    { 30,  57.0f, 2, false },
    { 60,  57.0f, 2, false },
    { 100, 40.0f, 3, false },
    { 130, 57.0f, 2, false },
    { 170, 57.0f, 2, false },
    { 180, 40.0f, 3, false },
    { 190, 40.0f, 3, false },
    { 200, 57.0f, 2, false },
    { 220, 40.0f, 3, false },
    { 250, 40.0f, 3, false },
    { 250, 57.0f, 2, false },
    { 260, 40.0f, 3, false },
    /*{ 280, 57.0f, 2, false },
    { 290, 40.0f, 3, false },
    { 330, 40.0f, 3, false },
    { 330, 57.0f, 2, false },
    { 350, 57.0f, 2, false },
    { 360, 40.0f, 3, false },
    { 380, 57.0f, 2, false },
    { 400, 57.0f, 2, false },
    { 410, 40.0f, 3, false },
    { 420, 57.0f, 2, false },
    { 440, 40.0f, 3, false },
    { 460, 40.0f, 3, false },
    { 480, 57.0f, 2, false },*/
};

unsigned char Stage2Dot[SCREEN_H][STAGE1SIZE_X];

void LoadStage2BMP(const char* filename)
{
    HBITMAP hBmp = (HBITMAP)LoadImageA(NULL, filename, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
    if (!hBmp) return;

    HDC memdc = CreateCompatibleDC(NULL);
    HGDIOBJ old = SelectObject(memdc, hBmp);

    for (int y = 0; y < SCREEN_H; y++)
    {
        for (int x = 0; x < STAGE1SIZE_X; x++)
        {
            COLORREF col = GetPixel(memdc, x, y);
            Stage2Dot[y][x] = ColorToIndex(col);
        }
    }

    SelectObject(memdc, old);
    DeleteDC(memdc);
    DeleteObject(hBmp);
}

//サウンド
static void StartStage2BGM()
{
    if (s_mp3 != 0) return; // 既に開いているなら何もしない

    char fileMP3[50] = "stage2.mp3";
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

void InitStage2(void)
{
    LoadStage2BMP("stage2.bmp");

    // ★リトライで必ず戻す
    g_scroll2 = 0;
    g_bossSpawned2 = false;
    //isstage2 = true;

    // ★スポーンのdoneを全部戻す
    for (int i = 0; i < (int)(sizeof(g_spawns) / sizeof(g_spawns[0])); i++)
    {
        g_spawns[i].done = false;
    }
}

void UpdateStage2(void)
{
    StartStage2BGM();

    // ボス出たら雑魚を止めたいなら if (!g_bossSpawned) を付ける
    for (int i = 0; i < (int)(sizeof(g_spawns) / sizeof(g_spawns[0])); i++)
    {
        if (!g_spawns[i].done && g_scroll2 >= g_spawns[i].trigger)
        {
            CreateEnemy(SCREEN_W, g_spawns[i].y, g_spawns[i].type);
            g_spawns[i].done = true;
        }
    }

    if (g_scroll2 >= 300 && !g_bossSpawned2)
    {
        CreateBoss(SCREEN_W, 30.0f);
        g_bossSpawned2 = true;
    }

#ifdef _DEBUG

    if (inport(PK_D))
    {
        g_scroll2 = 450;
    }

#endif
}

void DrawStage2(CHAR_INFO* buffer)
{
    for (int y = 0; y < SCREEN_H; y++)
    {
        for (int x = 0; x < SCREEN_W / 2; x++)
        {
            int bgx = (x + g_scroll2) % STAGE1SIZE_X;

            unsigned char c = Stage2Dot[y][bgx];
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

void EndStage2(void)
{
    StopBGM();
}