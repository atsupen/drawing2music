#pragma once
#include <raylib.h>

void copyCanvasPixelData(const Texture2D& Canvas, uint8_t* pOut);
void toBinaryArray(const uint8_t* pInput, uint8_t* pOut);
