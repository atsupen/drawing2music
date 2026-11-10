#include <miniaudio.h>
#include "constants.h"
#include "voice.h"

using namespace Constants;


void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount)
{
    synth_read_pcm_frames((Synth*)pDevice->pUserData, pOutput, frameCount);
    (void) pInput;
}
    