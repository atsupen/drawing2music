#include "image_proc.h"
#include "global_constants.h"
#include <algorithm>
#include <cstdint>

using namespace Constants;

void copyCanvasPixelData(const Texture2D& Canvas, uint8_t* pOut)
{   
    const uint32_t total_pixels = 4 * SCALED_HEIGHT * SCALED_WIDTH;
    Image newBuffer = LoadImageFromTexture(Canvas);
    ImageFlipVertical(&newBuffer);
    ImageResizeNN(&newBuffer, SCALED_WIDTH, SCALED_HEIGHT);
    
    uint8_t* pixel_arr = static_cast<uint8_t*>(newBuffer.data);
    std::copy_n(pixel_arr, total_pixels, pOut);
    UnloadImage(newBuffer);
    // ExportImage(newBuffer, "image.png");
}

void toBinaryArray(const uint8_t* pInput, uint8_t* pOut)
{
    for (uint32_t y{}; y < SCALED_HEIGHT; ++y)
    {
        for (uint32_t x{}; x < SCALED_WIDTH; ++x)
        {
            uint32_t index_out = y * SCALED_WIDTH + x, index_in = index_out * 4;
            uint8_t R = pInput[index_in], G = pInput[index_in+1], B = pInput[index_in+2];

            if (R < 255 || G < 255 || B < 255) {pOut[index_out] = 1;}
            else {pOut[index_out] = 0;}
        }
    }
}