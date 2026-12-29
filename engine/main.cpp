#include <iostream>

#include "audio.h"
#include "interface.h"
#include <raymath.h>

using namespace Constants;
using std::vector;

int main(void)
{
    Synth mainSynth(Wavetype::WAVETYPE_SINE, 50, 500, 0.8, 250);
    MidiScheduler scheduler;
    scheduler.init_device(&mainSynth);
    float strokeSize = 5.0f;

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "drawing2music");
    SetTargetFPS(60);
    RenderTexture2D Canvas = LoadRenderTexture(WINDOW_WIDTH, WINDOW_HEIGHT);
    BeginTextureMode(Canvas);
    ClearBackground(WHITE);
    EndTextureMode();
    
    Vector2 MousePosPrevious = GetMousePosition();

    bool audioIsPlaying = false;
    while(!WindowShouldClose())
    {   
        BeginDrawing();
        ClearBackground(WHITE);
        DrawTextureRec(Canvas.texture, (Rectangle){ 0, 0, (float)Canvas.texture.width, (float)-Canvas.texture.height }, (Vector2) { 0, 0 }, WHITE);
        /*
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            uint16_t yPos = WINDOW_HEIGHT - GetMouseY();
            yPos = Clamp(yPos, 0, WINDOW_HEIGHT-1);
            uint8_t midiNumber = 128 * yPos / WINDOW_HEIGHT;
            mainSynth.assignNote(midiNumber, 100, 1000);
            }
            */
       
        if (audioIsPlaying)
        {
            uint32_t playhead_pos = scheduler.getPlayheadPos();
            DrawLine(playhead_pos, 0, playhead_pos, WINDOW_HEIGHT, BLACK);
            DrawLine(playhead_pos+1, 0, playhead_pos+1, WINDOW_HEIGHT, BLACK);
        }
        else 
        {
            DrawCircleLinesV(GetMousePosition(), strokeSize, BLACK);
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
            {
                Vector2 MousePosCurrent = GetMousePosition();
                drawStroke(MousePosPrevious, MousePosCurrent, Canvas, strokeSize);
            }
            if (IsKeyPressed(KEY_C))
            {
                BeginTextureMode(Canvas);
                ClearBackground(WHITE);
                EndTextureMode();
            }
            strokeSize += GetMouseWheelMove();
            strokeSize = Clamp(strokeSize, 2.0f, 25.0f);
            MousePosPrevious = GetMousePosition();
        }

        if (IsKeyPressed(KEY_SPACE))
        {
            scheduler.togglePlay();
            audioIsPlaying = !audioIsPlaying;
        }
 
        EndDrawing();
    }
    
    scheduler.uninit_device();
    CloseWindow();

    return 0;
}