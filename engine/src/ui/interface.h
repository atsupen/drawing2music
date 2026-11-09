#ifndef INTERFACE_H
#define INTERFACE_H

#include <iostream>
#include <array>
#include <cstdio>
#include <vector>
#include <algorithm>

#include <raylib.h>
#include <raymath.h>
#include "constants.h"

using std::vector;
using std::array;
using namespace Constants;

typedef array<unsigned char, 4 * SCALED_HEIGHT * SCALED_WIDTH> pixels_RGBA;
typedef array<unsigned char, SCALED_HEIGHT * SCALED_WIDTH> pixels_greyscale;

using namespace Constants;

void drawStroke(const Vector2& pos1, const Vector2& pos2, 
        RenderTexture2D target, float stroke_size, Color color = BLACK);
pixels_RGBA getCanvasPixelData(const Texture2D& Canvas);
pixels_greyscale toBinaryArray(const pixels_RGBA& inputImage);

#endif