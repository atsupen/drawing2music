#include <audio.h>
#include <interface.h>
#include <thread>

using namespace Constants;

int main(void)
{
    Synth mainSynth(WAVETYPE_SINE);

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
    
    vector<unsigned char> currentCanvasPixels;
    float strokeSize = 5.0f;
    bool isAudioDeviceOn = false;
    
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "drawing2music");
    SetTargetFPS(60);
    auto MousePosPrevious = GetMousePosition();

    RenderTexture2D Canvas = LoadRenderTexture(WINDOW_WIDTH, WINDOW_HEIGHT);
    BeginTextureMode(Canvas);
    ClearBackground(WHITE);
    EndTextureMode();
    
    // mainSynth.assignNote(67, 100, 1, 1);
    // std::jthread(&Synth::assignNote, &mainSynth, 71, 100, 1, 1);

    ma_device_start(&device);
    std::chrono::steady_clock::time_point ms_LastMouseDown, ms_LastMouseReleased;
    auto globalStart = std::chrono::steady_clock::now();

    while(!WindowShouldClose())
    {   
        BeginDrawing();

        ClearBackground(WHITE);
        DrawTextureRec(Canvas.texture, (Rectangle){ 0, 0, (float)Canvas.texture.width, (float)-Canvas.texture.height }, (Vector2) { 0, 0 }, WHITE);
        
        DrawCircleLinesV(GetMousePosition(), strokeSize, BLACK);
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            ms_LastMouseDown = std::chrono::steady_clock::now();
            drawStroke(MousePosPrevious, GetMousePosition(), Canvas, strokeSize);
        }

        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
        {
            int yPos = GetMouseY();
            unsigned char midiNumber = 128 * yPos / WINDOW_HEIGHT;
            auto timeDiff = std::chrono::steady_clock::now() - ms_LastMouseDown;
            mainSynth.assignNote(midiNumber, 100, timeDiff.count());
            // currentCanvasPixels = getCanvasPixelData(Canvas.texture);
            // auto yeah = toBinaryArray(currentCanvasPixels);
        }

        if (IsKeyPressed(KEY_SPACE)) 
        {
            mainSynth.showInfo();
            if (!isAudioDeviceOn) ma_device_start(&device);
            else ma_device_stop(&device);
            isAudioDeviceOn = !isAudioDeviceOn;
        }
        
        strokeSize += GetMouseWheelMove();
        strokeSize = Clamp(strokeSize, 2.0f, 50.0f);

        MousePosPrevious = GetMousePosition();
        EndDrawing();
    }
    
    ma_device_uninit(&device);
    // ExportImage(currentBuffer, "image.png");
    // UnloadImage(currentBuffer);
    CloseWindow();
    
    return 0;
}