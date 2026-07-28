//treasure.h
#pragma once

void LoadTreasureBMP(int m, const char* filename);

void InitTreasure(void);
void UpdateTreasure(void);
void DrawTreasure(CHAR_INFO* buffer);
void EndTreasure(void);