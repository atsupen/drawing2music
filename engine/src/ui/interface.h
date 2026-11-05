#ifndef INTERFACE_H
#define INTERFACE_H

#include <raylib.h>
#include "constants.h"

using namespace Constants;

void drawStroke(const Vector2& pos1, const Vector2& pos2, 
        RenderTexture2D target, float stroke_size, Color color = BLACK);
bool isPlayRequested();
vector<unsigned char> getCanvasPixelData(Texture2D& Canvas);
vector<unsigned char> toBinaryArray(vector<unsigned char>& inputImage);

#endif