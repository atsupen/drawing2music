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
using std::printf;
using namespace Constants;

typedef array<unsigned char, 4 * SCALED_HEIGHT * SCALED_WIDTH> pixels_RGBA;
typedef array<unsigned char, SCALED_HEIGHT * SCALED_WIDTH> pixels_greyscale;

// USER INPUT
void drawStroke(const Vector2& pos1, const Vector2& pos2, 
        RenderTexture2D target, float stroke_size, Color color = BLACK)
{
    BeginTextureMode(target);
    DrawCircleV(pos1, stroke_size, color);
    DrawCircleV(pos2, stroke_size, color);
    DrawLineEx(pos1, pos2, 2.0f * stroke_size, color);
    EndTextureMode();
}

// IMAGE PROCESSING
pixels_RGBA getCanvasPixelData(const Texture2D& Canvas)
{   
    const size_t total_pixels = 4 * SCALED_HEIGHT * SCALED_WIDTH;
    Image newBuffer = LoadImageFromTexture(Canvas);
    ImageFlipVertical(&newBuffer);
    ImageResizeNN(&newBuffer, SCALED_WIDTH, SCALED_HEIGHT);
    
    unsigned char* pixel_arr = (unsigned char *)newBuffer.data;
    array<unsigned char, total_pixels> output_arr;
    std::copy_n(pixel_arr, total_pixels, output_arr.begin());
    UnloadImage(newBuffer);
    // ExportImage(newBuffer, "image.png");
    return output_arr;
}

pixels_greyscale toBinaryArray(const pixels_RGBA& inputImage)
{
    array<unsigned char, SCALED_HEIGHT * SCALED_WIDTH> output_arr;
    
    for (size_t y{}; y < SCALED_HEIGHT; ++y)
    {
        for (size_t x{}; x < SCALED_WIDTH; ++x)
        {
            size_t index = (y * SCALED_WIDTH + x) * 4, out_index = y * SCALED_WIDTH + x;
            unsigned char R = inputImage[index], G = inputImage[index+1], B = inputImage[index+2];
            bool isPixelFilled = R < 255 || G < 255 || B < 255; // basically, not a white pixel
            output_arr[out_index] = isPixelFilled ? 1 : 0;
        }
    }
    // for (int i{}; i < 25; ++i) printf("%d\n", output_arr[i]);
    return output_arr;
}

void getNoteInstructions()
{

}