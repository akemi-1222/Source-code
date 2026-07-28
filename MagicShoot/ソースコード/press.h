//press.h
#pragma once

void LoadPressBMP(const char* filename);

void InitPress(void);
void UpdatePress(void);
void DrawPress(CHAR_INFO* buffer);
void EndPress(void);