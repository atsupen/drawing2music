#include <cstdio>
#include <vector>
#include <utility>
#include <chrono>
#include <thread>

#include <miniaudio.h>
#include <SPSCQueue.h>

#include "constants.h"

using namespace Constants;
using std::vector;
using std::pair;
typedef pair<int, pair<int, int>> Note_instruction;

// AUDIO
static const double conversionConst = TUNING_FREQ / 53.8173705762; // used to convert distance from tuning-note to frequency



ma_node_graph g_nodeGraph;

double note2freq(int note_number)
{
    double freq = conversionConst * exp2f(note_number / 12.0);
    return freq;
}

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

ma_device initAudioDevice(ma_device_config* device_config)
{
    ma_device device;
    if (ma_device_init(NULL, device_config, &device) != MA_SUCCESS) 
    {
        printf("FAILED TO INITIALISE DEVICE!!!!!!");
        exit(-1);
    }

    return device;
}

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

void conductOsc(ma_waveform* target, const vector<Note_instruction>& instructions,
                const std::chrono::steady_clock::time_point startTime)
{
    rigtorp::SPSCQueue<Note_instruction> queue(4);

    auto player = std::thread([&startTime, &queue, &target, &instructions]
    {
        for (size_t i{}; i < instructions.size();)
        {
            if (queue.front() != nullptr)
            {
                auto* note = queue.front();
                
                std::this_thread::sleep_until(startTime + std::chrono::milliseconds(note->second.first));
                ma_waveform_set_amplitude(target, 0.5);
                ma_waveform_set_frequency(target, note2freq(note->first));

                std::this_thread::sleep_for(std::chrono::milliseconds(note->second.second));
                ma_waveform_set_amplitude(target, 0.0);
                queue.pop();
                ++i;
            }
        }
    });

    auto conductor = std::thread([&instructions, &queue]
    {
        for (auto& inst : instructions)
            queue.emplace(inst);
    });

    conductor.join();
    player.join();
}

void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount)
{
    ma_node_graph_read_pcm_frames(&g_nodeGraph, pOutput, frameCount, NULL);
    
    (void) pDevice;
    (void) pInput;
}

void set_audio_device_config(ma_device_config& device_config)
{
    device_config.playback.format   = ma_format_f32;
    device_config.playback.channels = CHANNEL_COUNT;
    device_config.sampleRate        = SAMPLE_RATE;
    device_config.dataCallback      = data_callback;
    device_config.pUserData         = nullptr;
}

/*
vector<Note_instruction> instructions = {
    {69, {500, 450}},
    {71, {1000, 200}},
    {72, {1250, 200}}
};
auto startTime = std::chrono::steady_clock::now();
std::thread t1(conductOsc, &waveform, std::ref(instructions), startTime);
t1.join();
*/
    