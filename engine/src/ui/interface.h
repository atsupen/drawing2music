#ifndef INTERFACE_H
#define INTERFACE_H

#include <array>
#include <raylib.h>
#include "global_constants.h"

using pixels_RGBA = std::array<unsigned char, 4 * Constants::SCALED_HEIGHT * Constants::SCALED_WIDTH>;
using pixels_greyscale = std::array<unsigned char, Constants::SCALED_HEIGHT * Constants::SCALED_WIDTH>;

void drawStroke(const Vector2& pos1, const Vector2& pos2, 
        RenderTexture2D target, float stroke_size, Color color = BLACK);
pixels_RGBA getCanvasPixelData(const Texture2D& Canvas);
pixels_greyscale toBinaryArray(const pixels_RGBA& inputImage);

#endif