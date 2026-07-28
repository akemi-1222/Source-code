//object.h
//開発履歴
//2026.05.22  ファイル分割してオブジェクト単位のソースにする

#pragma once

//==== インクルード ====
#include "main.h"

//==== プロトタイプ宣言 ====
void InitObject();    //初期化
void UninitObject();  //終了処理
void UpdateObject();  //更新処理
void DrawObject();    //描画処理