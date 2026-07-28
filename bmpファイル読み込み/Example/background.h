//background.h
#pragma once

#include <windows.h>

extern int g_scroll;

void InitBackground(void);
void UpdateBackground(void);
void DrawBackground(CHAR_INFO* buffer);
void EndBackground(void);