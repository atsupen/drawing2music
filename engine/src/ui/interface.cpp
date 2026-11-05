#include <iostream>
#include <raylib.h>
#include <array>
#include "constants.h"
#include <cstdio>
#include <vector>

using std::vector;
using std::printf;
using namespace Constants;

// INPUT DETECTION
void readInput(const Vector2& pos, const Vector2& posPrevious, RenderTexture2D target, float stroke_size)
{
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            BeginTextureMode(target);
            DrawCircleV(posPrevious, stroke_size, BLACK);
            DrawCircleV(pos, stroke_size, BLACK);
            DrawLineEx(posPrevious, pos, 2.0f * stroke_size, BLACK);
            EndTextureMode();
        }
}

bool isPlayRequested()
{
    return (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_K));
}

// IMAGE PROCESSING
vector<unsigned char> getCanvasPixelData(Texture2D& Canvas)
{   
    int total_pixels = 4 * SCALED_HEIGHT * SCALED_WIDTH;
    Image newBuffer = LoadImageFromTexture(Canvas);
    ImageFlipVertical(&newBuffer);
    ImageResizeNN(&newBuffer, SCALED_WIDTH, SCALED_HEIGHT);
    
    unsigned char* pixel_arr = (unsigned char *)newBuffer.data;
    vector<unsigned char> output_arr;
    output_arr.reserve(total_pixels);

    for (int i{}; i < total_pixels; ++i)
    {
        unsigned char p = pixel_arr[i];
        output_arr.push_back(p);
    }
    // ExportImage(newBuffer, "image.png");
    UnloadImage(newBuffer);
    return output_arr;
}

vector<unsigned char> toBinaryArray(vector<unsigned char>& inputImage)
{
    vector<unsigned char> output_arr(SCALED_HEIGHT * SCALED_WIDTH);
    
    for (int y{}; y < SCALED_HEIGHT; ++y)
    {
        for (int x{}; x < SCALED_WIDTH; ++x)
        {
            int index = (y * SCALED_WIDTH + x) * 4, out_index = y * SCALED_WIDTH + x;
            unsigned char R = inputImage[index], G = inputImage[index+1], B = inputImage[index+2];

            if (R < 255 || G < 255 || B < 255) {output_arr[out_index] = 1;}
            else {output_arr[out_index] = 0;}
        }
    }

    // for (int i{}; i < 25; ++i) printf("%d\n", output_arr[i]);

    return output_arr;
}

void getNoteInstructions(const ScaledPixelData& pixel_arr)
{

}