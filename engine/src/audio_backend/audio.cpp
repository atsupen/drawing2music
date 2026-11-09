#include <cstdio>
#include <vector>
#include <utility>
#include <chrono>
#include <thread>

#include <miniaudio.h>
#include <SPSCQueue.h>

#include "constants.h"
#include "voice.h"

using namespace Constants;
using std::vector;
using std::pair;
typedef pair<int, pair<int, int>> Note_instruction;

ma_node_graph g_nodeGraph;

ma_waveform_config wave_config = ma_waveform_config_init(
    ma_format_f32,
    CHANNEL_COUNT,
    SAMPLE_RATE,
    ma_waveform_type_sine,
    0.0,
    440.0
);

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
    
    void new_wave()
    {
        ma_waveform wave;
        waveSources.push_back(wave);
    }

    ma_result init_waves(ma_result result, ma_waveform_config* config)
    {
        ma_result final_result;
        
        for (auto& wave : waveSources)
            final_result = ma_waveform_init(config, &wave);
        
        return final_result;
    }

    ma_result config_and_init_nodes(ma_node_graph* g_nodeGraph)
    {
        ma_result final_result;

        for (auto& wave : waveSources)
        {
            ma_data_source_node dataSourceNode;
            dataSourceNodes.push_back(dataSourceNode);
            ma_data_source_node_config data_source_config = ma_data_source_node_config_init(&wave);
            
            final_result = ma_data_source_node_init(g_nodeGraph, &data_source_config, NULL, &dataSourceNode);
            if (final_result != MA_SUCCESS) {printf("FAILED TO CREATE SOURCE NODE!");}
            final_result = ma_node_attach_output_bus(&dataSourceNode, 0, ma_node_graph_get_endpoint(g_nodeGraph), 0);
        }

        return final_result;
    }
};

ma_result initGraph(ma_node_graph_config* config, ma_node_graph* g_nodeGraph)
{
    ma_result final_result;
    final_result = ma_node_graph_init(config, NULL, g_nodeGraph);
    if (final_result != MA_SUCCESS) 
    {
        printf("ERROR: Failed to initialize node graph!!!!!");
        exit(-1);
    }
    
    return final_result;
}

void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount)
{
    synth_read_pcm_frames((Synth*)pDevice->pUserData, pOutput, frameCount);
    (void) pInput;
}
    