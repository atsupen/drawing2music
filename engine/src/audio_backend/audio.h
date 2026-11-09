#ifndef AUDIO_H
#define AUDIO_H

#include <vector>
#include <utility>
#include <chrono>
#include <thread>

#include <miniaudio.h>
#include <SPSCQueue.h>

#include "constants.h"
#include "voice.h"

using std::vector;
using std::array;
using std::string;
using std::pair;

extern ma_node_graph g_nodeGraph;

struct sound_node
{
    ma_data_source_node node;
    ma_decoder decoder;
};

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

void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount);

#endif