//boss.h
#pragma once

#define MAX_BOSS 1
#define SIZE (36)


typedef struct
{
    float fPosX, fPosY;
    float fMoveX, fMoveY;
    float fDirect;   // ★追加：向き 1=右向き, -1=左向き
    float homeX;

    float groundY;   // 着地Y（生成時のY）
    float startX;    // ジャンプ開始X
    float targetX;   // ジャンプ目標X
    float jumpVy;    // ジャンプY速度

    int   hp;
    int   maxhp;
    bool  bUse;

    int   action;    // 行動パターン用（0:噛み, 1:ジャンプ左, 2:ジャンプ右...）
    int shotTimer;

    int   state;      // 行動パターン
    int   timer;      // 汎用タイマー
    int animFrame;        // ★0/1
    int animTimer;
} BOSS;

void LoadBossBMP(int frame, const char* filename);

void InitBoss(void);
void UpdateBoss(void);
void UpdateBoss2(void);
void DrawBoss(CHAR_INFO* buffer);
void CreateBoss(float x, float y);
void CreateBoss2(float x, float y);
void EndBoss(void);
BOSS* GetBoss(void);
