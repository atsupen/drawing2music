#ifndef AUDIO_H
#define AUDIO_H

#include <miniaudio.h>
#include "note_manager.h"

void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount);

#endif