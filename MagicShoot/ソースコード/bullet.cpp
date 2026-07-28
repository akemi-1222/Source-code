//bullet.cpp
#include<iostream>
using namespace std;
#define CONIOEX
#include "conioex.h"
#include <windows.h>

#include "bullet.h"
#include "main.h"
#include "player.h"

//==== 定義・マクロ定義 ====
#define LIMIT_LEFT  (2.0f)
#define LIMIT_RIGHT (230.0f)
#define LIMIT_UP    (2.0f)
#define LIMIT_DOWN  (70.0f)
#define EFFECT_TIME (12)

//==== グローバル変数 ====
BULLET g_bullet[MAX_BULLET];

// 0:自機弾(bullet1)  1:effect  2:敵弾(bullet2)
static unsigned char BulletDot[3][BULLETSIZE_Y][BULLETSIZE_X];

//==== BMP読み込み（Windows API）====
static void LoadBulletBMP(int slot, const char* filename)
{
    HBITMAP hBmp = (HBITMAP)LoadImageA(NULL, filename, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
    if (!hBmp) return;

    HDC memdc = CreateCompatibleDC(NULL);
    HGDIOBJ old = SelectObject(memdc, hBmp);

    for (int y = 0; y < BULLETSIZE_Y; y++)
    {
        for (int x = 0; x < BULLETSIZE_X; x++)
        {
            COLORREF col = GetPixel(memdc, x, y);
            BulletDot[slot][y][x] = ColorToIndex(col);
        }
    }

    /*SelectObject(memdc, old);
    DeleteDC(memdc);
    DeleteObject(hBmp);*/
}

//サウンド
static void StartBulletBGM()
{
    if (s_mp3 != 0) return; // 既に開いているなら何もしない

    char fileMP3[50] = "shot1.mp3";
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

static void StartBullet2BGM()
{
    if (s_mp3 != 0) return; // 既に開いているなら何もしない

    char fileMP3[50] = "shot2.mp3";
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

void InitBullet(void)
{
    for (int i = 0; i < MAX_BULLET; i++)
    {
        BULLET* p = &g_bullet[i];

        p->fPosX = p->fOldPosX = 0.0f;
        p->fPosY = p->fOldPosY = 0.0f;
        p->fMoveX = 0.0f;
        p->fMoveY = 0.0f;
        p->Pdown = 0.0f;

        p->bUse = false;

        p->bEffect = false;
        p->effTimer = 0;

        p->bEnemy = false;
    }

    LoadBulletBMP(0, "bullet1.bmp");
    LoadBulletBMP(1, "effect.bmp");
    LoadBulletBMP(2, "bullet2.bmp");   // ★敵弾
}

void UpdateBullet(void)
{
    for (int i = 0; i < MAX_BULLET; i++)
    {
        BULLET* p = &g_bullet[i];
        if (!p->bUse) continue;

        // ★エフェクト中
        if (p->bEffect)
        {
            p->effTimer--;
            if (p->effTimer <= 0)
            {
                p->bUse = false;
                p->bEffect = false;
                p->bEnemy = false;
            }
            continue;
        }

        //---- 現在座標の退避 ----
        p->fOldPosX = p->fPosX;
        p->fOldPosY = p->fPosY;

        //---- 現在座標の更新 ----
        p->fPosX += p->fMoveX;
        p->fPosY += p->fMoveY;

        // 画面外なら消す（敵弾も同じ）
        if (p->fPosX < LIMIT_LEFT ||
            p->fPosX > LIMIT_RIGHT ||
            p->fPosY < LIMIT_UP ||
            p->fPosY > LIMIT_DOWN)
        {
            p->bUse = false;
            p->bEffect = false;
            p->bEnemy = false;
        }
    }
}

void DrawBullet(CHAR_INFO* buffer)
{
    for (int i = 0; i < MAX_BULLET; i++)
    {
        BULLET* p = &g_bullet[i];
        if (!p->bUse) continue;

        int baseX = (int)p->fPosX;
        int baseY = (int)p->fPosY;

        // スロット決定
        int slot = 0;
        if (p->bEffect) slot = 1;
        else if (p->bEnemy) slot = 2;
        else slot = 0;

        for (int y = 0; y < BULLETSIZE_Y; y++)
        {
            for (int x = 0; x < BULLETSIZE_X; x++)
            {
                int drawX = x;

                // ★自機弾/敵弾は反転（エフェクトは反転しない）
                if (!p->bEffect && p->fMoveX < 0.0f)
                    drawX = (BULLETSIZE_X - 1 - x);

                unsigned char c = BulletDot[slot][y][drawX];
                if (c == 0) continue;

                int sx = baseX + x * 2; //横2倍
                int sy = baseY + y;

                if (sx < 0 || sx + 1 >= SCREEN_W || sy < 0 || sy >= SCREEN_H)
                    continue;

                int idx1 = sy * SCREEN_W + sx;
                int idx2 = sy * SCREEN_W + (sx + 1);

                buffer[idx1].Char.AsciiChar = ' ';
                buffer[idx1].Attributes = c << 4;

                buffer[idx2].Char.AsciiChar = ' ';
                buffer[idx2].Attributes = c << 4;
            }
        }
    }
}

void EndBullet(void)
{
    StopBGM();
}

//==============================
// 自機弾
//==============================
void CreateBullet(float fPosX, float fPosY, float fMoveX, float fMoveY, float Pdown)
{
    StartBulletBGM();

    for (int i = 0; i < MAX_BULLET; i++)
    {
        BULLET* p = &g_bullet[i];
        if (p->bUse) continue;

        p->fPosX = p->fOldPosX = fPosX;
        p->fPosY = p->fOldPosY = fPosY + Pdown;

        p->fMoveX = fMoveX;
        p->fMoveY = fMoveY;

        p->bUse = true;

        p->bEffect = false;
        p->effTimer = 0;

        p->bEnemy = false; // ★自機弾
        break;
    }

    
}

//==============================
// ★敵弾（ボス2用）
//==============================
void CreateEnemyBullet(float fPosX, float fPosY, float fMoveX, float fMoveY)
{
    StartBullet2BGM();

    for (int i = 0; i < MAX_BULLET; i++)
    {
        BULLET* p = &g_bullet[i];
        if (p->bUse) continue;

        p->fPosX = p->fOldPosX = fPosX;
        p->fPosY = p->fOldPosY = fPosY;

        p->fMoveX = fMoveX;
        p->fMoveY = fMoveY;

        p->bUse = true;

        p->bEffect = false;
        p->effTimer = 0;

        p->bEnemy = true; // ★敵弾
        break;
    }
}

//==============================
// エフェクトへ
//==============================
void TurnBulletToEffect(BULLET* b)
{
    if (!b) return;

    b->bEffect = true;
    b->effTimer = EFFECT_TIME;

    // エフェクトは止める
    b->fMoveX = 0.0f;
    b->fMoveY = 0.0f;
}

// ★敵弾 vs プレイヤー
//bool CheckCollisionEnemyBulletPlayer(void)
//{
//    float px = GetPlayerX();
//    float py = GetPlayerY();
//
//    float pX1 = px;
//    float pY1 = py;
//    float pX2 = px + PLAYERSIZE_X * 2.0f;
//    float pY2 = py + PLAYERSIZE_Y;
//
//    for (int i = 0; i < MAX_BULLET; i++)
//    {
//        BULLET* b = &g_bullet[i];
//        if (!b->bUse) continue;
//        if (b->bEffect) continue;
//        if (!b->bEnemy) continue; // ★敵弾だけ判定
//
//        float bx1 = b->fPosX;
//        float by1 = b->fPosY;
//        float bx2 = b->fPosX + BULLETSIZE_X * 2.0f;
//        float by2 = b->fPosY + BULLETSIZE_Y;
//
//        if (pX1 < bx2 && pX2 > bx1 && pY1 < by2 && pY2 > by1)
//        {
//            TurnBulletToEffect(b);
//            return true;
//        }
//    }
//    return false;
//}

BULLET* GetBullet(void)
{
    return g_bullet;
}