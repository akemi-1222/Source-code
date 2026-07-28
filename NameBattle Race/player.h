//player.h
#pragma once

void InitPlayer(void);
void UpdatePlayer(void);
float GetPlayerX(void);
void UpdateEnemy(int enemyX);
void DrawPlayerAll(void);
void SetPlayerColor(int color);  //プレイヤーの色を設定する
void SetEnemyColor(int color);  //エネミーの色を設定する