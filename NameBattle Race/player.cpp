//player.cpp
#include <iostream>
using namespace std;
#define CONIOEX
#include "conioex.h"
#include "player.h"

//==== 定義・マクロ定義 ====
#define LIMIT_LEFT (2.0f)
#define LIMIT_RIGHT (48.0f)
#define DOT_SIZE_X (4)
#define DOT_SIZE_Y (5)

//==== 構造体定義 ====
typedef struct
{
	float fPosX, fPosY; //プレイヤー座標（現在）
	float fOldPosX, fOldPosY; //プレイヤー座標（過去）
	int   nColor;  //プレイヤーの色
} DRIVER;

//==== ドット絵 ====
int CarDot[DOT_SIZE_Y][DOT_SIZE_X] =
{
	{ 0,3,3,0},   
	{ 2,1,1,2},  
	{ 0,1,1,0},
	{ 2,1,1,2},
	{ 4,4,4,4}
};

//==== グローバル宣言 ====
DRIVER g_player;    //プレイヤーの実体
DRIVER g_enemy;

//========================
//初期化関数
//========================
void InitPlayer()
{
	// プレイヤー
	g_player.fPosX = g_player.fOldPosX = 10.0f;
	g_player.fPosY = g_player.fOldPosY = 12.0f;
	// 敵
	g_enemy.fPosX = g_enemy.fOldPosX = 30.0f;
	g_enemy.fPosY = g_enemy.fOldPosY = 12.0f;
}
////////////////////////////
//描画関数
///////////////////////////
void UpdatePlayer(void)
{
	if (inport(PK_RIGHT))  //右カーソル押下
	{
		g_player.fPosX += 0.75f;
	}
	if (inport(PK_LEFT))  //左カーソル押下
	{
		g_player.fPosX -= 0.75f;
	}

	//==== 座標の補正 ====
	if (g_player.fPosX < LIMIT_LEFT) g_player.fPosX = LIMIT_LEFT;
	if (g_player.fPosX > LIMIT_RIGHT) g_player.fPosX = LIMIT_RIGHT;
}

float GetPlayerX(void)
{
	return g_player.fPosX;
}

void UpdateEnemy(int enemyX)
{
	g_enemy.fPosX = enemyX;
}

void ErasePlayer(DRIVER* car)
{
	for (int y = 0; y < DOT_SIZE_Y; y++)
	{
		for (int x = 0; x < DOT_SIZE_X; x++)
		{
			if (CarDot[y][x] != 0)
			{
				gotoxy(car->fOldPosX + x * 2, car->fOldPosY + y);
				cout << "　";
			}
		}
	}
}

void DrawPlayer(DRIVER* car)
{
	// 古い車を消す
	ErasePlayer(car);

	for (int y = 0; y < DOT_SIZE_Y; y++)
	{
		for (int x = 0; x < DOT_SIZE_X; x++)
		{
			gotoxy(car->fPosX + x * 2, car->fPosY + y);
			if (CarDot[y][x] == 1)
			{
				textattr(car->nColor | DARKGRAY << 4);
				cout << "■";
			}if (CarDot[y][x] == 2)
			{
				textattr(BLACK | DARKGRAY << 4);
				cout << "■";
			}
			if (CarDot[y][x] == 3)
			{
				textattr(YELLOW | DARKGRAY << 4);
				cout << "二";
			}
			if (CarDot[y][x] == 4)
			{
				textattr(RED | DARKGRAY << 4);
				cout << "Ｗ";
			}
		}
	}

	// 現在座標を保存
	car->fOldPosX = car->fPosX;
	car->fOldPosY = car->fPosY;
}

void DrawPlayerAll(void)
{
	DrawPlayer(&g_player);
	DrawPlayer(&g_enemy);
}

void SetPlayerColor(int color)
{
	g_player.nColor = color;
}

void SetEnemyColor(int color)
{
	g_enemy.nColor = color;
}
