//clear.h
#pragma once
#include "conioex.h"

void LoadClearBMP(const char* filename);

void InitClear(void);
void UpdateClear(void);
void DrawClear(CHAR_INFO* buffer);
void EndClear(void);