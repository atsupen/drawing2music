#include <iostream>

#include <audio.h>
#include <interface.h>
#include <raymath.h>
#include "voice.h"

using namespace Constants;
using namespace std::chrono;
using std::vector;

int main(void)
{
    Synth mainSynth(Wavetype::WAVETYPE_SINE, 50, 500, 0.8, 250);

    ma_device device;
    ma_device_config device_config = ma_device_config_init(ma_device_type_playback);
    device_config.playback.format   = ma_format_f32;
    device_config.playback.channels = CHANNEL_COUNT;
    device_config.sampleRate        = SAMPLE_RATE;
    device_config.dataCallback      = data_callback;
    device_config.pUserData         = &mainSynth;

    if (ma_device_init(NULL, &device_config, &device) != MA_SUCCESS) 
    {
        printf("FAILED TO INITIALISE DEVICE!!!!!!");
        exit(-1);
    }

    float strokeSize = 5.0f;

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "drawing2music");
    SetTargetFPS(60);
    RenderTexture2D Canvas = LoadRenderTexture(WINDOW_WIDTH, WINDOW_HEIGHT);
    BeginTextureMode(Canvas);
    ClearBackground(WHITE);
    EndTextureMode();
    
    ma_device_start(&device);
    mainSynth.showInfo();
    // auto ms_LastMouseDown = std::chrono::steady_clock::now();
    // auto globalStart = std::chrono::steady_clock::now();
    
    auto MousePosPrevious = GetMousePosition();

    while(!WindowShouldClose())
    {   
        BeginDrawing();
 
        ClearBackground(WHITE);
        DrawTextureRec(Canvas.texture, (Rectangle){ 0, 0, (float)Canvas.texture.width, (float)-Canvas.texture.height }, (Vector2) { 0, 0 }, WHITE);
        
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            int yPos = WINDOW_HEIGHT - GetMouseY();
            yPos = Clamp(yPos, 0, WINDOW_HEIGHT-1);
            unsigned char midiNumber = 128 * yPos / WINDOW_HEIGHT;
            // std::cout << timeDiff << std::endl;
            mainSynth.assignNote(midiNumber, 100, 1000);
        }
 
 
        DrawCircleLinesV(GetMousePosition(), strokeSize, BLACK);
        /*
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
            drawStroke(MousePosPrevious, GetMousePosition(), Canvas, strokeSize);
        */
 
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
        {
            // currentCanvasPixels = getCanvasPixelData(Canvas.texture);
            // auto yeah = toBinaryArray(currentCanvasPixels);
        }
 
        strokeSize += GetMouseWheelMove();
        strokeSize = Clamp(strokeSize, 2.0f, 50.0f);
 
        MousePosPrevious = GetMousePosition();
        EndDrawing();
    }
    
    ma_device_uninit(&device);
    CloseWindow();

    return 0;
}