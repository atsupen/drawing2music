#ifndef INTERFACE_H
#define INTERFACE_H

#include <raylib.h>
#include "constants.h"

using namespace Constants;

void readInput(const Vector2& pos, const Vector2& posPrevious, RenderTexture2D target, float stroke_size);
bool isPlayRequested();
vector<unsigned char> getCanvasPixelData(Texture2D& Canvas);
vector<unsigned char> toBinaryArray(vector<unsigned char>& inputImage);

#endif