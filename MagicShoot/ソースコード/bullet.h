////bullet.h
#pragma once
#include <windows.h>
#include "main.h"

//==== 定数・マクロ定義 ====
#define MAX_BULLET (100)
#define BULLETSIZE_X (9)
#define BULLETSIZE_Y (6)

//==== 構造体定義 ====
typedef struct
{
    float fPosX, fPosY;
    float fOldPosX, fOldPosY;
    float fMoveX, fMoveY;
    float Pdown;
    bool bUse;

    bool bEffect;     // 当たってエフェクト表示中か
    int  effTimer;    // エフェクト残りフレーム

    bool bEnemy;      // ★敵弾フラグ（ボス2など）
} BULLET;

void InitBullet(void);
void UpdateBullet(void);
void DrawBullet(CHAR_INFO* buffer);
void EndBullet(void);

// 自機弾
void CreateBullet(float fPosX, float fPosY, float fMoveX, float fMoveY, float Pdown);

// ★敵弾（ボス2）
void CreateEnemyBullet(float fPosX, float fPosY, float fMoveX, float fMoveY);

// エフェクトへ切り替え
void TurnBulletToEffect(BULLET* b);

BULLET* GetBullet(void);

// ★敵弾がプレイヤーに当たったか（当たったら true）
//bool CheckCollisionEnemyBulletPlayer(void);