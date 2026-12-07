#include "audio.h"
#include "voice.h"

using namespace Constants;

void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount)
{
    float* pOutput_float = (float*)pOutput;
    synth_read_pcm_frames((Synth*)pDevice->pUserData, pOutput_float, frameCount);
    (void) pInput;
}
    