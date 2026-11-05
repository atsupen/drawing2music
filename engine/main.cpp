#include <audio.h>
#include <interface.h>

using namespace Constants;

int main(void)
{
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

    ma_device_config device_config = ma_device_config_init(ma_device_type_playback);
    set_audio_device_config(device_config);
    ma_device device = initAudioDevice(&device_config);
    
    while(!WindowShouldClose())
    {   
        BeginDrawing();

        ClearBackground(WHITE);
        DrawTextureRec(Canvas.texture, (Rectangle){ 0, 0, (float)Canvas.texture.width, (float)-Canvas.texture.height }, (Vector2) { 0, 0 }, WHITE);
        
        DrawCircleLinesV(GetMousePosition(), strokeSize, BLACK);
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
            drawStroke(MousePosPrevious, GetMousePosition(), Canvas, strokeSize);

        MousePosPrevious = GetMousePosition();

        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
        {
            currentCanvasPixels = getCanvasPixelData(Canvas.texture);
            // auto yeah = toBinaryArray(currentCanvasPixels);
        }

        if (isPlayRequested()) 
        {
            if (!isAudioDeviceOn) ma_device_start(&device);
            else ma_device_stop(&device);
            isAudioDeviceOn = !isAudioDeviceOn;
        }

        EndDrawing();
    }
    
    ma_device_uninit(&device);
    // ExportImage(currentBuffer, "image.png");
    // UnloadImage(currentBuffer);
    CloseWindow();
    
    return 0;
}