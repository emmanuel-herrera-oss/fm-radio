#ifndef RADIO_H
#define RADIO_H

#include <array>
#include <rtl-sdr.h>
#include <thread>
#include <optional>
#include <future>
#include "fir_filter.h"
#include "constants.h"
#include "sound.h"

class Radio
{
public:
    Radio();
    void init_audio(int card, int device);
    void start(int starting_frequency, float starting_volume);

    void tune(int hertz);
    void set_volume(float volume);
    void mute();
    void unmute();

    std::future<float> get_noise_power();



private:
    std::unique_ptr<Sound> sound;
    std::promise<float> noise_power_promise;
    float average_noise_power = 0;
    int noise_power_sample_count = Constants::noise_power_sample_count;

    FirFilter fm_filter;
    FirFilter audio_filter;
    FirFilter noise_filter;

    rtlsdr_dev_t* dev = NULL;
    std::array<uint8_t, 2 * Constants::radio_buffer_size> raw_iq_samples;
    std::array<uint8_t, 2 * Constants::radio_buffer_size> raw_iq_samples_copy;
    std::array<float, Constants::audio_buffer_size> audio_samples;
    std::array<float, Constants::audio_buffer_size> audio_samples_copy;
    std::array<float, Constants::audio_buffer_size> noise_samples;

    std::array<float, Constants::audio_buffer_size> no_sound {};

    void sample(std::stop_token st);
    void process_samples(std::stop_token st);
    void play_audio(std::stop_token st);

    float volume = 1.0f;
    bool muted = {false};

    std::mutex mut_sound, mut_raw_samples;
    std::condition_variable cv_sound, cv_raw_samples;
    bool sound_ready = false;
    bool raw_samples_ready = false;

    std::jthread sampling_thread;
    std::jthread processing_thread;
    std::jthread sound_thread;
};

#endif // RADIO_H
