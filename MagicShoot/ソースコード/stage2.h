//stage2.h
#pragma once

extern int g_scroll2;
extern bool g_bossSpawned2;
//extern bool isstage2;

void LoadStage2BMP(const char* filename);

void InitStage2(void);
void UpdateStage2(void);
void DrawStage2(CHAR_INFO* buffer);
void EndStage2(void);