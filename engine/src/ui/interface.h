#pragma once

#include "global_constants.h"
#include <raylib.h>
#include <cassert>

namespace
{
    using namespace Constants;
    using CanvasData::binaryImage;

    uint8_t scaleByFactor(float input)
    {
        return static_cast<uint8_t>(input) / SCALING_FACTOR;
    }

    void shadeRows(uint8_t col, uint8_t startRow, uint8_t endRow)
    {
        const uint16_t startIndex = col * SCALED_WIDTH + startRow;
        binaryImage[startIndex] = 1;
        for (uint16_t i{1}; i < endRow-startRow+1; ++i)
        {
            uint16_t idx = startIndex + i;
            assert(idx < SCALED_HEIGHT*SCALED_WIDTH);
            binaryImage[idx] = 1;
        }
    }
}

void inline processStroke(float xStart, float yStart, float xEnd, float yEnd, float strokeSize);

void drawStroke(
        const Vector2& pos1,
        const Vector2& pos2,
        RenderTexture2D& target,
        float strokeSize,
        Color color = BLACK
);
