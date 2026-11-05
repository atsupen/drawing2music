#ifndef AUDIO_H
#define AUDIO_H

#include <cstdio>
#include <vector>
#include <utility>
#include <chrono>
#include <thread>

#include <miniaudio.h>
#include <SPSCQueue.h>

#include "constants.h"

using std::vector;
using std::array;
using std::string;
using std::pair;
typedef pair<int, pair<int, int>> Note_instruction;

extern ma_node_graph g_nodeGraph;

double note2freq(int note_number);

struct sound_node
{
    ma_data_source_node node;
    ma_decoder decoder;
};

ma_device initAudioDevice(ma_device_config* device_config);

struct WaveBase
{
    vector<ma_waveform> waveSources;
    vector<ma_data_source_config> dataSourceConfigs;
    vector<ma_data_source_node> dataSourceNodes;
    
    void new_wave();
    ma_result init_waves(ma_result result, ma_waveform_config* config);
    ma_result config_and_init_nodes(ma_node_graph* g_node_graph);
};

ma_result CreateNode(ma_node_graph_config* config);

void conductOsc(ma_waveform* target, const vector<Note_instruction>& instructions,
                const std::chrono::steady_clock::time_point startTime);

void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount);

void set_audio_device_config(ma_device_config& device_config);

#endif