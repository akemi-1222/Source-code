//enemy.cpp
#include <iostream>
using namespace std;
#define CONIOEX
#include "conioex.h"
#include <windows.h>
#include "enemy.h"
#include "bullet.h"
#include "player.h"
#include "main.h"

//==== 定義・マクロ定義 ====
#define ENEMY_SPEED (0.7f)
#define ANIM_INTERVAL (15)

//===== グローバル宣言 ====
ENEMY g_enemy[MAX_ENEMY];

//==== プロトタイプ宣言 ====
bool CheckCollisionBullet(ENEMY*);

//BMP → 数字ドット変換用
// [type][frame][y][x]
unsigned char EnemyDot[4][2][ENEMYSIZE_Y][ENEMYSIZE_X];

void LoadEnemyBMP(int type, int frame, const char* filename)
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
	//SelectObject(memdc, hBmp);
	HGDIOBJ old = SelectObject(memdc, hBmp);

	for (int y = 0; y < ENEMYSIZE_Y; y++)
	{
		for (int x = 0; x < ENEMYSIZE_X; x++)
		{
			COLORREF col = GetPixel(memdc, x, y);
			EnemyDot[type][frame][y][x] = ColorToIndex(col);
		}
	}
}

void InitEnemy(void)
{
	/*ENEMY* p;
	int i;*/

	for (int i = 0/*, p = g_enemy*/; i < MAX_ENEMY; i++/*, p++*/)
	{
		/*p->fPosX = p->fOldPosX = 0.0f;
		p->fPosY = p->fOldPosY = 0.0f;
		p->fMoveX = 0.0f;
		p->fMoveY = 0.0f;
		g_enemy[i].bUse = false;*/
		ENEMY* p = &g_enemy[i];
		p->bUse = false;
		p->type = 0;
		p->animTimer = 0;
		p->animFrame = 0;
	}
	//type=0 (敵A)
	LoadEnemyBMP(0, 0, "enemy1.bmp");
	LoadEnemyBMP(0, 1, "enemy1-2.bmp");
	//type=1 (敵B)
	LoadEnemyBMP(1, 0, "enemy2.bmp");
	LoadEnemyBMP(1, 1, "enemy2-2.bmp");
	//type=3 (敵c)
	LoadEnemyBMP(2, 0, "enemy3.bmp");
	LoadEnemyBMP(2, 1, "enemy3-2.bmp");
	//type=4 (敵d)
	LoadEnemyBMP(3, 0, "enemy4.bmp");
	LoadEnemyBMP(3, 1, "enemy4-2.bmp");

}

void UpdateEnemy(void)
{
	//ENEMY* p;

	for (int i = 0; i < MAX_ENEMY; i++)
	{
		//---- アニメーションの管理 ----
		static int animTimer = 0;
		static int animFrame = 0; // 0:enemy1  1:enemy1-2

		ENEMY* p = &g_enemy[i];
		if (!p->bUse) continue;

		//弾との当たり判定
		if (CheckCollisionBullet(p))
		{
			p->bUse = false;   //敵を消す（倒した）
			continue;          //この敵の更新を終わる
		}

		// 退避
		p->fOldPosX = p->fPosX;
		p->fOldPosY = p->fPosY;

		// 左へ移動
		p->fPosX -= ENEMY_SPEED;

		// 画面外に出た少し後に消す
		if (p->fPosX < -40.0f)
		{
			p->bUse = false;
			continue; ///★
		}

		p->animTimer++;
		if (p->animTimer >= ANIM_INTERVAL)
		{
			p->animTimer = 0;
			p->animFrame ^= 1;
		}
	}
	
}

void DrawEnemy(CHAR_INFO* buffer)
{
	//ENEMY* p;

	for (int i = 0; i < MAX_ENEMY; i++)
	{
		ENEMY* p = &g_enemy[i];
		if (!p->bUse) continue;

		int baseX = (int)p->fPosX;
		int baseY = (int)p->fPosY;

		for (int y = 0; y < ENEMYSIZE_Y; y++)
		{
			for (int x = 0; x < ENEMYSIZE_X; x++)
			{
				unsigned char c = EnemyDot[p->type][p->animFrame][y][x];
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

void EndEnemy(void)
{

}

void CreateEnemy(float fPosX, float fPosY, int type)
{
	//ENEMY* p;
	//p->type = type;

	//if(type == 1) LoadEnemyBMP("enemy1.bmp");

	for (int i = 0; i < MAX_ENEMY; i++)
	{
		ENEMY* p = &g_enemy[i];
		if (p->bUse) continue;   //使ってる所は飛ばす 複数体出るようになる

		p->fPosX = p->fOldPosX = fPosX;
		p->fPosY = p->fOldPosY = fPosY;
		p->bUse = true;

		p->type = type;        //★ここで保存
		p->animTimer = 0;      //★初期化
		p->animFrame = 0;

		break;
	}
}

bool CheckCollisionBullet(ENEMY* e)
{
	BULLET* b = GetBullet();

	// 敵の当たり判定（横2倍描画）
	float ex1 = e->fPosX;
	float ey1 = e->fPosY;
	float ex2 = e->fPosX + ENEMYSIZE_X * 2.0f;
	float ey2 = e->fPosY + ENEMYSIZE_Y;

	for (int i = 0; i < MAX_BULLET; i++, b++)
	{
		if (!b->bUse) continue;

		// 弾の当たり判定（横2倍描画）
		float bx1 = b->fPosX;
		float by1 = b->fPosY;
		float bx2 = b->fPosX + BULLETSIZE_X * 2.0f;
		float by2 = b->fPosY + BULLETSIZE_Y;

		// AABB当たり判定
		if (ex1 < bx2 && ex2 > bx1 && ey1 < by2 && ey2 > by1)
		{
			//b->bUse = false;
			TurnBulletToEffect(b);
			return true;
		}
	}
	return false;
}

ENEMY* GetEnemy(void)
{
	return g_enemy;
}