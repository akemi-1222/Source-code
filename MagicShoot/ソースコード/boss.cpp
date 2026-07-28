//boss.cpp
#include <iostream>
using namespace std;
#define CONIOEX
#include "conioex.h"
#include <windows.h>
#include <math.h>

#include "boss.h"
#include "main.h"
#include "bullet.h"
#include "player.h"
#include "key.h"

//==================================================
// グローバル
//==================================================
BOSS g_boss;

// boss1: boss1.bmp / boss2.bmp
// boss2: boss3.bmp / boss4.bmp
unsigned char BossDot[4][SIZE][SIZE];

//==================================================
// 内部プロトタイプ
//==================================================
static void LoadBossBMP(int frame, const char* filename);
static void DrawBossHPBar(CHAR_INFO* buffer, const BOSS* b);

static void StartBossJump(float targetX);
static void UpdateBossJump(void);

static bool TryBiteHitPlayer(const BOSS* b);
static bool CheckCollisionBossBullet(BOSS* boss);

// ★ボス2用：弾発射
static void ShootBoss2Bullet(void);

//==================================================
// ステート（共通で使う）
//==================================================
enum
{
    BOSS_APPEAR = 0,   // 登場
    BOSS_WAIT = 1,     // 待機
    BOSS_RUSH = 2,     // 突進（ボス1用）
    BOSS_BITE = 3,     // 噛み（ボス1用）
    BOSS_BACK = 4,     // 戻る（ボス1用）
    BOSS_DEAD = 5,     // 死亡演出

    BOSS_JUMP_L = 6,   // ジャンプで左へ（ボス1用）
    BOSS_JUMP_R = 7,   // ジャンプで右へ（ボス1用）

    BOSS2_FLY = 20     // ★ボス2：飛行中
};

//==================================================
// BMP読み込み
//==================================================
static void LoadBossBMP(int frame, const char* filename)
{
    HBITMAP hBmp = (HBITMAP)LoadImageA(NULL, filename, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
    if (!hBmp) return;

    HDC memdc = CreateCompatibleDC(NULL);
    HGDIOBJ old = SelectObject(memdc, hBmp);

    for (int y = 0; y < SIZE; y++)
    {
        for (int x = 0; x < SIZE; x++)
        {
            COLORREF col = GetPixel(memdc, x, y);
            BossDot[frame][y][x] = ColorToIndex(col);
        }
    }

    SelectObject(memdc, old);
    DeleteDC(memdc);
    DeleteObject(hBmp);
}

//==================================================
// 噛み判定（ボス1用）
//==================================================
static bool TryBiteHitPlayer(const BOSS* b)
{
    float px = GetPlayerX();
    float py = GetPlayerY();

    float mouthX1 = b->fPosX - 10.0f;
    float mouthY1 = b->fPosY + 8.0f;
    float mouthX2 = b->fPosX + 30.0f;
    float mouthY2 = b->fPosY + 28.0f;

    float pX1 = px;
    float pY1 = py;
    float pX2 = px + PLAYERSIZE_X * 2.0f;
    float pY2 = py + PLAYERSIZE_Y;

    if (mouthX1 < pX2 && mouthX2 > pX1 && mouthY1 < pY2 && mouthY2 > pY1)
        return true;

    return false;
}

//==================================================
// ジャンプ開始（ボス1用）
//==================================================
static void StartBossJump(float targetX)
{
    g_boss.startX = g_boss.fPosX;
    g_boss.targetX = targetX;

    g_boss.state = (targetX < g_boss.fPosX) ? BOSS_JUMP_L : BOSS_JUMP_R;
    g_boss.timer = 0;

    g_boss.jumpVy = -2.2f;

    // ジャンプ中は通常絵
    g_boss.animFrame = 0;
    g_boss.animTimer = 0;

    // ★ジャンプ開始時に向きを移動方向へ（ここ大事）
    g_boss.fDirect = (targetX < g_boss.fPosX) ? -1.0f : 1.0f;
}

//==================================================
// ジャンプ更新（ボス1用）
//==================================================
static void UpdateBossJump(void)
{
    const float GRAVITY = 0.09f;
    const int   JUMP_TIME = 40;

    g_boss.timer++;

    float t = (float)g_boss.timer / (float)JUMP_TIME;
    if (t > 1.0f) t = 1.0f;

    g_boss.fPosX = g_boss.startX + (g_boss.targetX - g_boss.startX) * t;

    g_boss.fPosY += g_boss.jumpVy;
    g_boss.jumpVy += GRAVITY;

    if (g_boss.fPosY >= g_boss.groundY)
    {
        g_boss.fPosY = g_boss.groundY;
        g_boss.jumpVy = 0.0f;

        // ★ジャンプの移動方向で向きを決める（これが一番ズレない）
        if (g_boss.targetX < g_boss.startX) g_boss.fDirect = 1.0f; // 左へ飛んだ→左向き
        else                                g_boss.fDirect = -1.0f; // 右へ飛んだ→右向き

        g_boss.state = BOSS_WAIT;
        g_boss.timer = 0;
    }
}

//==================================================
// 初期化
//==================================================
void InitBoss(void)
{
    g_boss.bUse = false;

    LoadBossBMP(0, "boss1.bmp"); // ボス1通常
    LoadBossBMP(1, "boss2.bmp"); // ボス1噛み
    LoadBossBMP(2, "boss3.bmp"); // ボス2飛行1
    LoadBossBMP(3, "boss4.bmp"); // ボス2飛行2
}

//==================================================
// 生成（共通）
//  ※ステージ1でもステージ2でもこれを使う（画像はUpdateで切替）
//==================================================
void CreateBoss(float x, float y)
{
    g_boss.fPosX = x;
    g_boss.fPosY = y;
    g_boss.fMoveX = 0.0f;
    g_boss.fMoveY = 0.0f;
    g_boss.fDirect = -1.0f;

    g_boss.homeX = 140.0f;
    g_boss.groundY = y;
    g_boss.startX = x;
    g_boss.targetX = x;
    g_boss.jumpVy = 0.0f;

    g_boss.maxhp = 10;//20
    g_boss.hp = 10;//20

    g_boss.state = BOSS_APPEAR;
    g_boss.timer = 0;

    g_boss.animFrame = 0;
    g_boss.animTimer = 0;

    g_boss.action = 0;
    g_boss.bUse = true;
}

void CreateBoss2(float x, float y)
{
    CreateBoss(x, y);          // 共通初期化を使う
    g_boss.animFrame = 2;      // ★最初からboss2絵にする
    g_boss.animTimer = 0;
    g_boss.fDirect = -1.0f;    // 好みでOK
    g_boss.shotTimer = 0;

    // ★登場中でもboss2絵を保つために、stateはそのままAPPEARでOK
}

//==================================================
// ★ボス1（ステージ1）更新：ジャンプ＋噛み（あなたの元の流れ）
//==================================================
void UpdateBoss(void)
{
    if (!g_boss.bUse) return;

    CheckCollisionBossBullet(&g_boss);

    // 死亡演出（ボス1）
    if (g_boss.state == BOSS_DEAD)
    {
        g_boss.timer++;

        if (g_boss.timer % 6 == 0) g_boss.animFrame ^= 1;

        if (g_boss.timer >= 120)
        {
            g_boss.bUse = false;
            Boss1Dead = true;
            canScroll = false;
            key1 = true;
        }
        return;
    }

    // 登場
    if (g_boss.state == BOSS_APPEAR)
    {
        g_boss.fPosX -= 1.0f;
        if (g_boss.fPosX <= g_boss.homeX)
        {
            g_boss.fPosX = g_boss.homeX;
            g_boss.state = BOSS_WAIT;
            g_boss.timer = 0;
        }
        return;
    }

    // 待機
    if (g_boss.state == BOSS_WAIT)
    {
        g_boss.timer++;
        g_boss.animFrame = 0;

        if (g_boss.timer >= 120)
        {
            g_boss.timer = 0;

            int a = g_boss.action % 3;

            if (a == 0)
            {
                g_boss.state = BOSS_RUSH;
            }
            else if (a == 1)
            {
                StartBossJump(10.0f);
            }
            else
            {
                StartBossJump(g_boss.homeX);
            }

            g_boss.action++;
        }
        return;
    }

    // ジャンプ
    if (g_boss.state == BOSS_JUMP_L || g_boss.state == BOSS_JUMP_R)
    {
        UpdateBossJump();
        return;
    }

    // 突進
    if (g_boss.state == BOSS_RUSH)
    {
        g_boss.timer++;

        g_boss.fPosX -= 4.0f;
        g_boss.fDirect = -1.0f; // 突進中は左向きでOK

        if (g_boss.timer >= 15)
        {
            g_boss.timer = 0;
            g_boss.state = BOSS_BITE;
        }
        return;
    }

    // 噛み
    if (g_boss.state == BOSS_BITE)
    {
        g_boss.timer++;

        g_boss.animTimer++;
        if (g_boss.animTimer >= 6)
        {
            g_boss.animTimer = 0;
            g_boss.animFrame ^= 1; // 0<->1
        }

        if (g_boss.timer == 6)
        {
            if (TryBiteHitPlayer(&g_boss))
            {
            }
        }

        if (g_boss.timer >= 30)
        {
            g_boss.timer = 0;
            g_boss.animFrame = 0;
            g_boss.state = BOSS_BACK;
        }
        return;
    }

    // 戻る
    if (g_boss.state == BOSS_BACK)
    {
        g_boss.fPosX += 4.0f;
        //g_boss.fDirect = 1.0f; // 戻る時は右向きでOK

        if (g_boss.fPosX >= g_boss.homeX)
        {
            g_boss.fPosX = g_boss.homeX;
            g_boss.state = BOSS_WAIT;
            g_boss.timer = 0;
        }
        return;
    }


}

//==================================================
// ★ボス2（ステージ2）更新：飛行＋弾幕
//  - boss3/boss4 をパタパタ
//  - 左右に飛びながら、一定時間ごとに弾を撃つ
//==================================================
void UpdateBoss2(void)
{
    if (!g_boss.bUse) return;

    CheckCollisionBossBullet(&g_boss);

    // 死亡演出（ボス2）
    if (g_boss.state == BOSS_DEAD)
    {
        g_boss.timer++;

        // 2<->3 点滅
        if (g_boss.timer % 6 == 0)
        {
            g_boss.animFrame = (g_boss.animFrame == 2) ? 3 : 2;
        }

        if (g_boss.timer >= 120)
        {
            g_boss.bUse = false;
            Boss2Dead = true;
            canScroll = false;
            key2 = true;
        }
        return;
    }

    // 登場（同じ）
    if (g_boss.state == BOSS_APPEAR)
    {
        g_boss.animFrame = 2;   // ★登場中は必ずboss2絵
        g_boss.animTimer = 0;

        g_boss.fPosX -= 1.0f;
        if (g_boss.fPosX <= g_boss.homeX)
        {
            g_boss.fPosX = g_boss.homeX;

            // ★飛行開始へ
            g_boss.state = BOSS2_FLY;
            g_boss.timer = 0;

            // ★飛行アニメ開始
            g_boss.animFrame = 2;
            g_boss.animTimer = 0;

            // ★飛行初期向き
            g_boss.fDirect = -1.0f;
        }
        return;
    }

    //=========================
    // 飛行＋弾撃ち
    //=========================
    if (g_boss.state == BOSS2_FLY)
    {
        g_boss.timer++;

        //=========================
        // 移動（少し遅く）
        //=========================
        float moveSpd = 0.8f;              // ←ボス2本体の左右スピード（遅くした）
        g_boss.fPosX += moveSpd * g_boss.fDirect;

        if (g_boss.fPosX < 20.0f)
        {
            g_boss.fPosX = 20.0f;
            g_boss.fDirect = 1.0f;
        }
        if (g_boss.fPosX > (float)(SCREEN_W - 60))
        {
            g_boss.fPosX = (float)(SCREEN_W - 60);
            g_boss.fDirect = -1.0f;
        }

        //=========================
        // 高さ（下がりすぎ防止 + たまに少し下がる）
        //=========================
        float baseY = g_boss.groundY - 26.0f;    // ←基本は高め（数値を大きくすると上へ）
        float ampY = 2.0f;                      // ←揺れは小さめ

        // たまにだけ「少し下がる」イベント（乱数なし）
        float down = 0.0f;
        int phase = (g_boss.timer % 300);        // 約5秒周期
        if (phase >= 200 && phase <= 260)        // 1秒くらいの間だけ下がる
        {
            down = 4.0f;                         // ←下がる量（小さめにした）
        }

        g_boss.fPosY = baseY + sinf(g_boss.timer * 0.08f) * ampY + down;

        // 下限（これより下に行かない）
        float minY = g_boss.groundY - 22.0f;
        if (g_boss.fPosY > minY) g_boss.fPosY = minY;

        //=========================
        // 飛行アニメ（そのまま）
        //=========================
        g_boss.animTimer++;
        if (g_boss.animTimer >= 8)              // ←アニメも少しゆっくり
        {
            g_boss.animTimer = 0;
            g_boss.animFrame = (g_boss.animFrame == 2) ? 3 : 2;
        }

        //=========================
        // 弾（発射間隔を長く＆二重発射をやめる）
        //=========================
        g_boss.shotTimer++;
        if (g_boss.shotTimer >= 220)            // ←発射間隔（大きいほど弾が減る）
        {
            g_boss.shotTimer = 0;
            ShootBoss2Bullet();
        }

        return;
    }
}

//==================================================
// ★ボス2の弾（プレイヤー方向へ）
//  - bullet側に CreateEnemyBullet を用意して使う想定
//==================================================
static void ShootBoss2Bullet(void)
{
    float px = GetPlayerX();
    float py = GetPlayerY();

    // 発射位置（ボス中心付近）
    float sx = g_boss.fPosX + SIZE;
    float sy = g_boss.fPosY + SIZE / 2.0f;

    float dx = px - sx;
    float dy = py - sy;

    float len = sqrtf(dx * dx + dy * dy);
    if (len < 0.01f) len = 0.01f;

    dx /= len;
    dy /= len;

    // 速度（好みで調整）
    float spd = 1.5f;

    EndBullet();
    CreateEnemyBullet(sx, sy, dx * spd, dy * spd);
}

//==================================================
// HPバー描画（共通）
//==================================================
static void DrawBossHPBar(CHAR_INFO* buffer, const BOSS* b)
{
    int barY = (int)b->fPosY - 2;
    if (barY < 0) return;

    const int barCells = 40;

    int barX = (int)b->fPosX + (int)(SIZE * 2 - barCells) / 2;

    if (barX < 0) barX = 0;
    if (barX + barCells >= SCREEN_W) barX = SCREEN_W - barCells - 1;

    float ratio = 0.0f;
    if (b->maxhp > 0) ratio = (float)b->hp / (float)b->maxhp;
    if (ratio < 0.0f) ratio = 0.0f;
    if (ratio > 1.0f) ratio = 1.0f;

    int fill = (int)(barCells * ratio);

    unsigned char frameCol = 14;
    unsigned char fillCol = 9;
    unsigned char emptyCol = 0;

    int topY = barY - 1;
    if (topY >= 0)
    {
        for (int i = 0; i < barCells; i++)
        {
            int sx = barX + i;
            if (sx < 0 || sx >= SCREEN_W) continue;
            int idx = topY * SCREEN_W + sx;
            buffer[idx].Char.AsciiChar = ' ';
            buffer[idx].Attributes = frameCol << 4;
        }
    }

    for (int i = 0; i < barCells; i++)
    {
        int sx = barX + i;
        if (sx < 0 || sx >= SCREEN_W) continue;
        int idx = barY * SCREEN_W + sx;

        buffer[idx].Char.AsciiChar = ' ';
        buffer[idx].Attributes = (i < fill ? fillCol : emptyCol) << 4;
    }
}

//==================================================
// 描画（共通）
//==================================================
void DrawBoss(CHAR_INFO* buffer)
{
    if (!g_boss.bUse) return;

    int baseX = (int)g_boss.fPosX;
    int baseY = (int)g_boss.fPosY;

    for (int y = 0; y < SIZE; y++)
    {
        for (int x = 0; x < SIZE; x++)
        {
            int drawX = x;

            if (g_boss.fDirect > 0)
                drawX = SIZE - 1 - x;

            unsigned char c = BossDot[g_boss.animFrame][y][drawX];
            if (c == 0) continue;

            int sx = baseX + x * 2;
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

    DrawBossHPBar(buffer, &g_boss);
}

void EndBoss(void)
{
}

//==================================================
// 弾当たり判定（あなたの形を維持）
//==================================================
static bool CheckCollisionBossBullet(BOSS* boss)
{
    BULLET* b = GetBullet();

    float bx1 = boss->fPosX;
    float by1 = boss->fPosY;
    float bx2 = boss->fPosX + SIZE * 2.0f;
    float by2 = boss->fPosY + SIZE;

    for (int i = 0; i < MAX_BULLET; i++, b++)
    {
        if (!b->bUse) continue;
        if (b->bEffect) continue;

        // ★自分（敵弾）を食らわない（bullet側に bEnemy がある想定）
        if (b->bEnemy) continue;

        float px1 = b->fPosX;
        float py1 = b->fPosY;
        float px2 = b->fPosX + BULLETSIZE_X * 2.0f;
        float py2 = b->fPosY + BULLETSIZE_Y;

        if (bx1 < px2 && bx2 > px1 && by1 < py2 && by2 > py1)
        {
            TurnBulletToEffect(b);

            if (boss->state == BOSS_DEAD) return true;

            boss->hp -= 1;
            if (boss->hp < 0) boss->hp = 0;

            if (boss->hp == 0)
            {
                boss->state = BOSS_DEAD;
                boss->timer = 0;
                boss->animTimer = 0;

                // 死亡演出の開始絵
                if (boss->animFrame >= 2)   // ボス2は2,3を使っている
                    boss->animFrame = 2;
                else
                    boss->animFrame = 0;
            }
            return true;
        }
    }
    return false;
}

//==================================================
BOSS* GetBoss(void)
{
    return &g_boss;
}