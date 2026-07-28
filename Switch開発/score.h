//score.h
#pragma once

//==== プロトタイプ宣言 ====
void InitScore();    //初期化
void UninitScore();  //終了処理
void DrawScore();    //描画処理
void DrawScoreResult();  //結果画面のスコアの描画

void AddScore(int score);  //加算処理
int  GetScore();  //取得処理
int  SaveScore();  //スコアの保存