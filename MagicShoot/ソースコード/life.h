//life.h
#pragma once

void LoadLifeBMP(const char* filename);

void InitLife(void);
void UpdateLife(void);
void DrawLife(CHAR_INFO* buffer);
void EndLife(void);