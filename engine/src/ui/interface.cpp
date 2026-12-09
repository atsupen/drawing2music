#include "interface.h"

using namespace Constants;

void drawStroke(
        const Vector2& pos1,
        const Vector2& pos2,
        RenderTexture2D target,
        float strokeSize,
        Color color = BLACK
)
{
    BeginTextureMode(target);
    DrawCircleV(pos1, strokeSize, color);
    DrawCircleV(pos2, strokeSize, color);
    DrawLineEx(pos1, pos2, 2.0f * strokeSize, color);
    EndTextureMode();
}