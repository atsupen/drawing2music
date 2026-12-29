#include "interface.h"
#include <algorithm>

using namespace std;
using namespace Constants;

void processStroke(float xStart, float yStart, float xEnd, float yEnd, float strokeSize)
{
    const float lineSlope = (yEnd - yStart) / (xEnd - xStart);
    
    const uint8_t xStartGrid = scaleByFactor(xStart), xEndGrid = scaleByFactor(xEnd);
    const uint8_t xSpacesCovered = xEndGrid - xStartGrid + 1;

    const uint8_t yStartGrid = scaleByFactor(yStart), yEndGrid = scaleByFactor(yEnd);
    uint8_t yCurrent = yStartGrid, 
    yNext = static_cast<uint8_t>(yStart + lineSlope * (static_cast<float>(xStartGrid+1)-xStart));

    for (uint8_t iSpace{}; iSpace < xSpacesCovered; ++iSpace)
    {
        uint8_t rowStart, rowEnd;
        if (lineSlope < 0.0f) 
        {
            yNext = min(yEndGrid, yNext);
            rowStart = yNext, rowEnd = yCurrent;
        }
        else
        {
            yNext = max(yEndGrid, yNext);
            rowStart = yCurrent, rowEnd = yNext;
        }
        assert(xStartGrid + iSpace < SCALED_WIDTH);
        assert(rowStart < SCALED_HEIGHT && rowEnd < SCALED_HEIGHT);
        assert(rowStart <= rowEnd);
        shadeRows(xStartGrid + iSpace, rowStart, rowEnd);
        yCurrent = yNext;
        yNext += lineSlope;
    }
}

void drawStroke(
        const Vector2& pos1,
        const Vector2& pos2,
        RenderTexture2D& target,
        float strokeSize,
        Color color
)
{
    BeginTextureMode(target);
    DrawCircleV(pos1, strokeSize, color);
    DrawCircleV(pos2, strokeSize, color);
    DrawLineEx(pos1, pos2, 2.0f * strokeSize, color);
    EndTextureMode();

    float xStart, xEnd, yStart, yEnd;
    if (pos1.x < pos2.y) {xStart = pos1.x, xEnd = pos2.y, yStart = pos1.y, yEnd = pos2.y;}
    else {xStart = pos2.x, xEnd = pos1.y, yStart = pos2.y, yEnd = pos1.y;}

    processStroke(xStart, xEnd, yStart, yEnd, strokeSize);
}