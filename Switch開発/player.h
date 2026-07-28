//player.h

#pragma once

//==== インクルード ====
#include "main.h"

//==== プロトタイプ宣言 ====
void InitPlayer();    //初期化
void UninitPlayer();  //終了処理
void UpdatePlayer();  //更新処理
void DrawPlayer();    //描画処理

int GetSkillGauge();     //スキルゲージ取得
void AddSkillGauge();    //スキルゲージを増やす
bool IsSpecialReady();   //スペシャルスキルが発動可能か
bool IsSpecialActive();  //スペシャルスキルが発動中か

Float3 GetPlayerPos();  //位置の値を取得
Float2 GetPlayerSize();  //サイズの値を取得

bool IsJumboStar();     //星が巨大するか（スペシャルスキル）
bool IsCloneActive();   //分身するか（スペシャルスキル）