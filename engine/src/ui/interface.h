#pragma once

#include <raylib.h>

void drawStroke(
        const Vector2& pos1,
        const Vector2& pos2,
        RenderTexture2D target,
        float strokeSize,
        Color color = BLACK
);
