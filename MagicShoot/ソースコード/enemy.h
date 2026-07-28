//enemy.h
#pragma once

//==== 定義・マクロ定義 ====
#define MAX_ENEMY (100)
#define ENEMYSIZE_X (14) //14
#define ENEMYSIZE_Y (14)  //8

//==== 構造体定義 ====
typedef struct
{
	float fPosX, fPosY;         //敵座標（現在）
	float fOldPosX, fOldPosY;   //敵座標（過去）
	//int   nScore;               //得点
	float fMoveX, fMoveY;       //移動量 
	//float fDirect;              //敵の向き（方向）
	//bool  bJump;                //ジャンプ中フラグ
	//bool  bLand;                //地形に乗っている最中フラグ
	//bool  bShot;                //弾打ったフラグ
	bool bUse;                  //利用フラグ
	int type;                  //敵の種類
	int animTimer;   //敵ごとのアニメタイマー
	int animFrame;   //敵ごとのアニメフレーム(0/1)
}ENEMY;

void LoadEnemyBMP(int type, int frame, const char* filename);

void InitEnemy(void);
void UpdateEnemy(void);
void DrawEnemy(CHAR_INFO* buffer);
void EndEnemy(void);

void CreateEnemy(float fPosX, float fPosY, int type);

ENEMY* GetEnemy(void); 