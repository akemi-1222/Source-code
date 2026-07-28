//star.h
#pragma once

//==== インクルード ====
#include "main.h"

//==== プロトタイプ宣言 ====
void InitStar();    //初期化
void UninitStar();  //終了処理
void UpdateStar();  //更新処理
void DrawStar();    //描画処理

void EraseStar(int starIndex);  //星を消す処理
bool CheckCollisionPlayer(int starIndex);  //プレイヤーとの当たり判定

//float GetRamdomStarX();  //X軸のランダム設定
