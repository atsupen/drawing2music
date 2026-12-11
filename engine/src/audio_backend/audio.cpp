#include "audio.h"
#include "voice.h"

using namespace Constants;

void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount)
{
    float* pOutput_float = static_cast<float*>(pOutput);
    static_cast<Synth*>(pDevice->pUserData)->computeFrames(pOutput_float, frameCount);
    (void) pInput;
}
    