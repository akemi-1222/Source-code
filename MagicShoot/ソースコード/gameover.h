//gameover.h
#pragma once
#include "main.h"

void LoadGameoverBMP(const char* filename);

void InitGameOver();
void UpdateGameOver();
void DrawGameOver(CHAR_INFO* buffer);
void EndGameOver();

void SetRetryMode(mode m);