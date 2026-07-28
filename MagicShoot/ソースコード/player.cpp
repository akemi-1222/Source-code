//player.cpp
#include <iostream>
using namespace std;
#define CONIOEX
#include "conioex.h"
#include <windows.h>
#include "player.h"
#include "main.h"
#include "stage1.h"
#include "stage2.h"
#include "bullet.h"
#include "enemy.h"
#include "boss.h"
#include "msg.h"
#include "key.h"

//==== 定義・マクロ定義 ====
#define STARTPOS_X (40.0f)
#define STARTPOS_Y (20.0f)
#define LIMIT_LEFT (14.0f)
#define GAMELIMIT_RIGHT (70.0f)
#define MAPLIMIT_RIGHT (185.0f)
#define GAMELIMIT_DOWN (42.0f)
#define MAPLIMIT_DOWN (22.0f)
#define MAPLIMIT_UP (10.0f)
#define VAL_GRAVITY (0.06f)
#define ANIM_INTERVAL (18)

//==== グローバル変数 ====
bool canScroll = true;

//==== 構造体定義 ====
typedef struct
{
	float fPosX, fPosY;         //プレイヤー座標（現在）
	float fOldPosX, fOldPosY;   //プレイヤー座標（過去）
	float fMoveX, fMoveY;       //移動量 
	float Pdown;
	float fDirect;              //キャラクターの向き（方向）
	bool  bJump;                //ジャンプ中フラグ
	bool  bShot;                //弾打ったフラグ
	int invTimer;   // ★追加：無敵タイマー（フレーム）
}PLAYER;

//==== グローバル宣言 ====
PLAYER g_player;                    //プレイヤーの実体
float GetPlayerX(void) { return g_player.fPosX; }
float GetPlayerY(void) { return g_player.fPosY; }

//==== プロトタイプ宣言 ====
bool CheckCollisionEnemy(PLAYER*);
bool CheckCollisionBoss(PLAYER*);
bool CheckCollisionEnemyBullet(PLAYER*);

//BMP → 数字ドット変換用
unsigned char PlayerDot[PLAYERSIZE_Y][PLAYERSIZE_X];

//==== BMP読み込み（Windows API）====
void LoadPlayerBMP(const char* filename)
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
	SelectObject(memdc, hBmp);

	for (int y = 0; y < PLAYERSIZE_Y; y++)
	{
		for (int x = 0; x < PLAYERSIZE_X; x++)
		{
			COLORREF col = GetPixel(memdc, x, y);
			PlayerDot[y][x] = ColorToIndex(col);
		}
	}
}

//==== 初期化 ====
void InitPlayer(mode m)
{
	if (MODE_MAP == m)
	{
		g_player.fPosX = g_player.fOldPosX = STARTPOS_X;
		g_player.fPosY = g_player.fOldPosY = STARTPOS_Y;
	}
	if (MODE_GAME == m || MODE_GAME2 == m)
	{
		g_player.fPosX = g_player.fOldPosX = STARTPOS_X;
		g_player.fPosY = g_player.fOldPosY = GAMELIMIT_DOWN;
	}
	g_player.fMoveX = 0.0f;
	g_player.fMoveY = 0.0f;
	g_player.fDirect = 1.0f;
	g_player.bJump = false;
	g_player.bShot = false;
	g_player.invTimer = 0;   // ★追加

	LoadPlayerBMP("player1.bmp");  //BMP読み込み
}

//==== 更新 ====
void UpdatePlayer(mode m)
{
	
	//if (m == MODE_GAME || m == MODE_GAME2)
	//{
	//	BOSS* boss = GetBoss();
	//	if (boss && boss->bUse) canScroll = false;   // ボス出たらスクロール停止
	//}
	BOSS* boss = GetBoss();
	if (boss && boss->bUse)
	{
		canScroll = false;   // ボス戦中はスクロール停止
	}
	else
	{
		canScroll = true;    // ボスがいないなら必ずスクロール可
	}

	static int shotCool = 0;          // 発射クールタイム
	const int SHOT_INTERVAL = 24;     // 12フレーム = 約0.2秒(60fps)
	if (shotCool > 0) shotCool--;

	if (g_player.invTimer > 0) g_player.invTimer--;  // ★追加：毎フレーム減らす

	//---- 現在座標の退避 -----
	g_player.fOldPosX = g_player.fPosX;
	g_player.fOldPosY = g_player.fPosY;

	//---- 移動量のリセット ----
	g_player.fMoveX = 0.0f;
	if (m == MODE_MAP) g_player.fMoveY = 0.0f; // MAPは慣性なし

	//「押しっぱなし」を判定(左右）
	bool right = inport(PK_RIGHT); //右キー
	bool left = inport(PK_LEFT);   //左キー
	int dirX = inport(PJ1_XPOS);   // 左スティックX
	int dirY = inport(PJ1_YPOS);   // 左スティックY

	bool stickR = false;
	bool stickL = false;
	bool stickU = false;
	bool stickD = false;

	if (dirX != -1)
	{
		if (dirX > CONTROLLER_CENTER + DEADZONE) stickR = true;
		if (dirX < CONTROLLER_CENTER - DEADZONE) stickL = true;
	}
	if (dirY != -1)
	{
		if (dirY < CONTROLLER_CENTER - DEADZONE) stickU = true;
		if (dirY > CONTROLLER_CENTER + DEADZONE) stickD = true;
	}

	bool moving = right || left || stickR || stickL || stickU || stickD; //|| dirX;

	//---- スクロールの速度 ----
	static int scrollTimer = 0;
	static int scrollSpeed = 2; //数値を大きくすると遅くなる
	scrollTimer++;

	//---- アニメーションの管理 ----
	static int animTimer = 0;
	static int animFrame = 0; // 0:player1  1:player2

	//---- キー操作 -----
	if (scrollTimer >= scrollSpeed /*&& dirX != -1*/)
	{
		if (!ShowMsg && !ShowMsg2 && !ShowMsg3 && !ShowMsg4)

			if (inport(PK_Z) || inport(PJ1_BTNS) == 128)
			{//弾発射（生成）
				// クールタイムが終わっていたら撃てる
				if (shotCool == 0)
				{
					// 弾の位置設定（元の式を維持）
					float bulletDir = 0.0f;
					if (g_player.fDirect < 0) bulletDir = 55.0f;

					float bulletX = g_player.fPosX + 34.0f - bulletDir;
					float bulletY = g_player.fPosY + 8.0f;

					// 弾速度：向きに応じて「ちゃんと速く」する（おすすめ）
					float vx = g_player.fDirect * 2.5f;

					EndBullet();

					CreateBullet(
						bulletX,
						bulletY,
						vx,
						0.0f,
						g_player.Pdown);

					// 次に撃てるまで待つ
					shotCool = SHOT_INTERVAL;


				}

			}
			else
			{
				g_player.bShot = false;
			}
		CheckCollisionEnemy(&g_player);
		CheckCollisionBoss(&g_player);
		CheckCollisionEnemyBullet(&g_player);
		{
			if (right || stickR)  //右カーソル押下
			{
				float limitright = 0.0f; 

				/*if (MODE_GAME == m) limitright = GAMELIMIT_RIGHT;
				if (MODE_GAME2 == m) limitright = GAMELIMIT_RIGHT;*/
				if (MODE_MAP == m) limitright = MAPLIMIT_RIGHT;
				if (MODE_GAME == m || MODE_GAME2 == m)
				{
					if (canScroll)
					{
						// 通常戦闘：右端で止めてスクロール
						limitright = GAMELIMIT_RIGHT;
					}
					else
					{
						// ★ボス戦：スクロールしないので、画面右端まで歩ける
						// 画面内に収める最大X（横2倍描画）
						limitright = (float)(SCREEN_W - (PLAYERSIZE_X * 2) - 2);
					}
				}

				if (g_player.fPosX <= limitright)
					g_player.fMoveX += 1.5f;  //0.75f
				else
				{
					if (canScroll)
					{
						if (m == MODE_GAME)  g_scroll++;
						if (m == MODE_GAME2) g_scroll2++;
					}
				}

				g_player.fDirect = 1.0f;
				g_player.Pdown = 0.0f;
			}
			if (left || stickL)  //左カーソル押下
			{
				if (g_player.fPosX >= LIMIT_LEFT)
					g_player.fMoveX -= 1.5f;
				else
				{
					if (canScroll)
					{
						if (m == MODE_GAME)  g_scroll--;
						if (m == MODE_GAME2) g_scroll2--;
					}
				}		
				if (g_scroll < 0) g_scroll = 0;
				if (g_scroll2 < 0) g_scroll2 = 0;

				g_player.fDirect = -1.0f;
				g_player.Pdown = 0.0f;
			}
		}
		if (MODE_MAP == m)
		{
			if (!ShowMsg && !ShowMsg2 && !ShowMsg3 && !ShowMsg4)
			{
				if (inport(PK_UP) || stickU)
				{
					if (g_player.fPosY > MAPLIMIT_UP)   //上限より下にいるなら上へ
						g_player.fMoveY -= 1.2f;
				}
				if (inport(PK_DOWN) || stickD)
				{
					if (g_player.fPosY < MAPLIMIT_DOWN) //下限より上にいるなら下へ
						g_player.fMoveY += 1.2f;
				}
			}
		}
		if (MODE_GAME == m || MODE_GAME2 == m)
		{ 
			if (!ShowMsg && !ShowMsg2 && !ShowMsg3 && !ShowMsg4)
			{
				if (inport(PK_X) || inport(PJ1_BTNS) == 4)  //しゃがむ
				{
					LoadPlayerBMP("player3.bmp");
					g_player.Pdown = 5.0f;
				}
				if (inport(PK_SP) || inport(PJ1_BTNS) == 2)  //左カーソル押下
				{
					if (!g_player.bJump)
					{
						g_player.fMoveY -= 1.2f;
						g_player.bJump = true;
						g_player.Pdown = 0.0f;
					}
				}
				
			}
			
		}
		scrollTimer = 0;
	}

	//---- アニメ切り替え（moving中だけ）----  
	if ((moving && !ShowMsg) || (moving && !ShowMsg2) || (moving && !ShowMsg3) || (moving && !ShowMsg4))
	{
		animTimer++;
		if (animTimer >= ANIM_INTERVAL)
		{
			animTimer = 0;
			animFrame ^= 1; // 0<->1 を切り替え

			if (animFrame == 0) 
				LoadPlayerBMP("player1.bmp");
			else                
				LoadPlayerBMP("player2.bmp");
		}
	}
	else
	{
		// 止まってる時は通常絵に戻す（毎フレーム読まない）
		animTimer = 0;
		if (animFrame != 0)
		{
			animFrame = 0;
			LoadPlayerBMP("player1.bmp");
		}
	}

	//---- 移動量の更新 ----
	if (MODE_GAME == m) g_player.fMoveY += VAL_GRAVITY;
	if (MODE_GAME2 == m) g_player.fMoveY += VAL_GRAVITY;
	//if (MODE_MAP == m)  g_player.fMoveY = 0.0f;
	
	//---- 座標の更新 ----
	g_player.fPosX += g_player.fMoveX;
	g_player.fPosY += g_player.fMoveY;
	
	//---- 座標の補正 ----
	if (MODE_GAME == m || MODE_GAME2 == m)
	{
		if (g_player.fPosY > GAMELIMIT_DOWN)
		{
			g_player.fPosY = GAMELIMIT_DOWN;
			g_player.fMoveY = 0.0f;
			g_player.bJump = false;
		}
	}
	if (MODE_MAP == m)
	{
		if (g_player.fPosY > MAPLIMIT_DOWN)
		{
			g_player.fPosY = MAPLIMIT_DOWN;
			g_player.fMoveY = 0.0f;
		}
		if (g_player.fPosY < MAPLIMIT_UP)
		{
			g_player.fPosY = MAPLIMIT_UP;
			g_player.fMoveY = 0.0f;
		}

		static bool old = false;
		bool now = (inport(PK_X) || (inport(PJ1_BTNS) == 2));

		if (g_player.fPosX >= MAPLIMIT_RIGHT - 2.0f && !getkey1)
		{
			ShowPress = true;
			if (now && !old)
			{
				ShowMsg = true;
			}

		}
		else if (g_player.fPosX <= 20.0f && !getkey2)
		{
			ShowPress = true;
			if (now && !old)
			{
				ShowMsg2 = true;
			}
		}
		else if (g_player.fPosX >= 85.0f && g_player.fPosX <= 110.0f && g_player.fPosY <= 15.0f)
		{
			ShowPress = true;
			
			if(now && !old)
			{
				if (!getkey1 || !getkey2)
				{
					ShowMsg3 = true;
				}
				if(getkey1 && getkey2)
				{
					ShowMsg4 = true;
				}
			}
			/*if (now && !old && getkey1 && getkey2)
			{
				ShowMsg4 = true;
			}*/
		}
		else ShowPress = false;

		old = now;
	}
}

//==== 描画 ====
void DrawPlayer(CHAR_INFO* buffer)
{
	int baseX = (int)g_player.fPosX;
	int baseY = (int)g_player.fPosY;

	for (int y = 0; y < PLAYERSIZE_Y; y++)
	{
		for (int x = 0; x < PLAYERSIZE_X; x++)
		{
			int drawX = x; 
			int dotPosSetting = 0;

			//左向きのとき
			if (g_player.fDirect == -1)   
			{
				drawX = PLAYERSIZE_X - 1 - x;
				dotPosSetting = -12;
			}

			unsigned char c = PlayerDot[y][drawX];
			if (c == 0) continue;

			int sx = baseX + x * 2;   //横を2倍
			int sy = baseY + y;

			if (sx < 0 || sx + 1 >= SCREEN_W ||
				sy < 0 || sy >= SCREEN_H)
				continue;

			int index1 = sy * SCREEN_W + sx + dotPosSetting;
			int index2 = sy * SCREEN_W + (sx + 1) + dotPosSetting;

			buffer[index1].Char.AsciiChar = ' ';
			buffer[index1].Attributes = c << 4;

			buffer[index2].Char.AsciiChar = ' ';
			buffer[index2].Attributes = c << 4;
		}
	}
	
}

//==== 終了 ====
void EndPlayer(void)
{

} 

bool CheckCollisionEnemy(PLAYER* p)
{
	// ★プレイヤー共有の無敵時間
	if (p->invTimer > 0) return false;

	ENEMY* pEnemy = GetEnemy();

	// すでにダメージ直後なら判定しない（無敵時間）
	/*static int invTimer = 0;
	if (invTimer > 0)
	{
		invTimer--;
		return false;
	}*/

	// プレイヤー中心（横2倍描画：幅 = PLAYERSIZE_X*2 なので中心オフセット = PLAYERSIZE_X）
	float px = p->fPosX + PLAYERSIZE_X;
	float py = p->fPosY + (PLAYERSIZE_Y * 0.5f);

	// 当たり判定半径（まずは控えめから調整）
	float rPlayer = 18.0f;
	float rEnemy = 20.0f;

	for (int i = 0; i < MAX_ENEMY; i++, pEnemy++)
	{
		if (!pEnemy->bUse) continue;   // ★これ超重要

		// 敵中心
		float ex = pEnemy->fPosX + ENEMYSIZE_X;
		float ey = pEnemy->fPosY + (ENEMYSIZE_Y * 0.5f);

		float dx = px - ex;
		float dy = py - ey;
		float dist2 = dx * dx + dy * dy;

		float r = rPlayer + rEnemy;
		if (dist2 < r * r)
		{
			// ここが「当たった瞬間だけ」1回だけ実行される
			Lifenum += 1;                 // 本当は減らしたいなら Lifenum -= 1
			LoadPlayerBMP("player3.bmp"); // ダメージ絵

			p->invTimer = 120;                // ★無敵 30フレーム（約0.5秒）
			return true;
		}
	}
	return false;
}

bool CheckCollisionBoss(PLAYER* p)
{
	// ★プレイヤー共有の無敵時間
	if (p->invTimer > 0) return false;

	BOSS* boss = GetBoss();
	if (!boss) return false;
	if (!boss->bUse) return false;

	float px = p->fPosX + PLAYERSIZE_X;
	float py = p->fPosY + (PLAYERSIZE_Y * 0.5f);

	float bx = boss->fPosX + SIZE;
	float by = boss->fPosY + (SIZE * 0.5f);

	float rPlayer = 7.0f;
	float rBoss = 20.0f;

	float dx = px - bx;
	float dy = py - by;
	float dist2 = dx * dx + dy * dy;

	float r = rPlayer + rBoss;
	if (dist2 < r * r)
	{
		Lifenum += 1;
		LoadPlayerBMP("player3.bmp");

		p->invTimer = 120;   // ★ここも同じ
		return true;
	}

	return false;
}

bool CheckCollisionEnemyBullet(PLAYER* p)
{
	// ★プレイヤー共有の無敵時間
	if (p->invTimer > 0) return false;

	BULLET* b = GetBullet();

	// プレイヤー中心（横2倍描画：幅 = PLAYERSIZE_X*2 なので中心オフセット = PLAYERSIZE_X）
	float px = p->fPosX + PLAYERSIZE_X;
	float py = p->fPosY + (PLAYERSIZE_Y * 0.5f);

	// 当たり判定半径（まずは調整用。小さければ当たりにくい）
	float rPlayer = 7.0f;
	float rBullet = 5.0f;   // 弾は小さめでOK（調整してね）

	for (int i = 0; i < MAX_BULLET; i++, b++)
	{
		if (!b->bUse) continue;
		if (b->bEffect) continue;

		// ★敵弾だけ判定（ボス2弾）
		if (!b->bEnemy) continue;

		// 弾中心（横2倍描画）
		float bx = b->fPosX + BULLETSIZE_X;            // *2幅の中心 = +BULLETSIZE_X
		float by = b->fPosY + (BULLETSIZE_Y * 0.5f);

		float dx = px - bx;
		float dy = py - by;
		float dist2 = dx * dx + dy * dy;

		float r = rPlayer + rBullet;
		if (dist2 < r * r)
		{
			// ★当たった瞬間の処理（あなたの書き方に合わせる）
			Lifenum += 1;
			LoadPlayerBMP("player3.bmp");

			// ★無敵
			p->invTimer = 120;

			// ★弾はエフェクトにして消す
			TurnBulletToEffect(b);

			return true;
		}
	}
	return false;
}
