//stage1
#pragma once

extern int g_scroll;
extern bool g_bossSpawned;
//extern bool isstage1;

void LoadStage1BMP(const char* filename);

void InitStage1(void);
void UpdateStage1(void);
void DrawStage1(CHAR_INFO* buffer);
void EndStage1(void);