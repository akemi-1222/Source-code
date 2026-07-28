//map.h
#pragma once

void LoadMapBMP(const char* filename);

void InitMap(void);
void UpdateMap(void);
void DrawMap(CHAR_INFO* buffer);
void EndMap(void);