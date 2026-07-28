//player.h
#pragma once
#include "main.h"

//==== 定義・マクロ定義 ====
#define CONTROLLER_CENTER (32767)
#define DEADZONE (8000)  //スティックの無視エリア
#define PLAYERSIZE_Y (23)
#define PLAYERSIZE_X (21)

extern bool canScroll;

float GetPlayerX(void);
float GetPlayerY(void);

void LoadPlayerBMP(const char* filename);

void InitPlayer(mode m);
void UpdatePlayer(mode m);
void DrawPlayer(CHAR_INFO* buffer);
void EndPlayer(void);