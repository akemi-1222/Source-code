//player.cpp
#include <iostream>
using namespace std;
//#define CONIOEX
//#include "conioex.h"
#include <windows.h>
#include "player.h"
#include "main.h"
#include "background.h"

//==== 定義・マクロ定義 ====
#define PLAYERSIZE_Y (23)
#define PLAYERSIZE_X (21)
#define STARTPOS_X (10.0f)
#define LIMIT_LEFT (14.0f)
#define LIMIT_RIGHT (70.0f)
#define LIMIT_DOWN (42.0f)
#define VAL_GRAVITY (0.06f)
#define ANIM_INTERVA (12)　

//==== 構造体定義 ====
typedef struct
{
	float fPosX, fPosY;         //プレイヤー座標（現在）
	float fOldPosX, fOldPosY;   //プレイヤー座標（過去）
	float fMoveX, fMoveY;       //移動量 
	float fDirect;              //キャラクターの向き（方向）
	bool  bJump;                //ジャンプ中フラグ
}PLAYER;

//==== グローバル宣言 ====
PLAYER g_player;                    //プレイヤーの実体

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
void InitPlayer(void)
{
	g_player.fPosX = g_player.fOldPosX = STARTPOS_X;
	g_player.fPosY = g_player.fOldPosY = LIMIT_DOWN;
	g_player.fMoveX = 0.0f;
	g_player.fMoveY = 0.0f;
	g_player.fDirect = 1.0f;
	g_player.bJump = false;

	LoadPlayerBMP("player1.bmp");  //BMP読み込み
}

//==== 更新 ====
void UpdatePlayer(void)
{
	//---- 現在座標の退避 -----
	g_player.fOldPosX = g_player.fPosX;
	g_player.fOldPosY = g_player.fPosY;

	//---- 移動量のリセット ----
	g_player.fMoveX = 0.0f;

	//「押しっぱなし」を判定(左右）
	bool right = GetAsyncKeyState(VK_RIGHT);
	bool left = GetAsyncKeyState(VK_LEFT);
	bool moving = right || left;

	//---- スクロールの速度 ----
	static int scrollTimer = 0;
	static int scrollSpeed = 2; //数値を大きくすると遅くなる
	scrollTimer++;

	//---- アニメーションの管理 ----
	static int animTimer = 0;
	static int animFrame = 0; // 0:player1  1:player2

	//---- キー操作 -----
	if (scrollTimer >= scrollSpeed)
	{
		if (right)  //右カーソル押下
		{

			if (g_player.fPosX <= LIMIT_RIGHT)
				g_player.fMoveX += 1.5f;  //0.75f
			else
				g_scroll++;	

			g_player.fDirect = 1.0f;
		}
		if (left)  //左カーソル押下
		{

			if (g_player.fPosX >= LIMIT_LEFT)
				g_player.fMoveX -= 1.5f;
			else
				g_scroll--;
			if (g_scroll < 0) g_scroll = 0;

			g_player.fDirect = -1.0f;	
		}
		if (GetAsyncKeyState(VK_UP))  //左カーソル押下
		{
			if (!g_player.bJump)
			{
				g_player.fMoveY -= 1.2f;
				g_player.bJump = true;
			}
		}
		scrollTimer = 0;
	}

	//---- アニメ切り替え（moving中だけ）----  //★
	if (moving)
	{
		animTimer++;
		if (animTimer >= 18)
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
	g_player.fMoveY += VAL_GRAVITY;

	//---- 座標の更新 ----
	g_player.fPosX += g_player.fMoveX;
	g_player.fPosY += g_player.fMoveY;

	//---- 座標の補正 ----
	if (g_player.fPosY > LIMIT_DOWN)
	{
		g_player.fPosY = LIMIT_DOWN;
		g_player.fMoveY = 0.0f;
		g_player.bJump = false;
		//scrollSpeed = 2;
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

			//右向きのとき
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
