#include <numeric>
#include "radio.h"
#include "filters.h"
#include <stdexcept>
#include <complex>
#include <algorithm>
#include <condition_variable>

Radio::Radio() :
    fm_filter(Filters::fm_filter, Constants::radio_buffer_size, Constants::fm_decimation_factor),
    audio_filter(Filters::audio_filter, Constants::radio_buffer_size / Constants::fm_decimation_factor, Constants::audio_decimation_factor / Constants::fm_decimation_factor),
    noise_filter(Filters::noise_filter, Constants::audio_buffer_size, 1)
{
}

#include <iostream>
void Radio::init_audio(int card, int device) {
    this->sound = std::make_unique<Sound>(card, device);
}

void Radio::mute() {
    muted = true;
}
void Radio::unmute() {
    muted = false;
}

std::future<float> Radio::get_noise_power() {
    average_noise_power = 0;
    noise_power_sample_count = 0;
    noise_power_promise = std::promise<float>();
    return noise_power_promise.get_future();
}

void Radio::start(int starting_frequency, float starting_volume) {
    int r = rtlsdr_open(&dev, 0);
    if (r < 0 || !dev) {
        throw std::runtime_error("Could not open SDR device.");
    }
    rtlsdr_set_sample_rate(dev, Constants::radio_sample_rate);
    rtlsdr_set_tuner_gain_mode(dev, 0);  // auto gain
    tune(starting_frequency);
    set_volume(starting_volume);

    sampling_thread = std::jthread(&Radio::sample, this);
    processing_thread = std::jthread(&Radio::process_samples, this);
    sound_thread = std::jthread(&Radio::play_audio, this);
}

void Radio::tune(int new_frequency) {
    rtlsdr_set_center_freq(dev, new_frequency);
    rtlsdr_reset_buffer(dev);
}

void Radio::sample(std::stop_token st) {
    while(!st.stop_requested()) {
        int n_read;
        rtlsdr_read_sync(dev, raw_iq_samples.data(), 2 * Constants::radio_buffer_size, &n_read);
        {
            std::lock_guard<std::mutex> raw_samples_lock(mut_raw_samples);
            raw_iq_samples_copy = raw_iq_samples;
            raw_samples_ready = true;
            cv_raw_samples.notify_one();
        }
    }
    std::cout << "sampling stopped" << std::endl;
    rtlsdr_close(dev);
    dev = nullptr;
}

void Radio::process_samples(std::stop_token st) {
    while(!st.stop_requested()) {
        // Wait until there are samples to process
        std::unique_lock raw_samples_lock(mut_raw_samples);
        cv_raw_samples.wait(raw_samples_lock, [this] {
            return raw_samples_ready;
        });
        raw_samples_ready = false;

        // Scale samples and feed them to fm_filter to extract FM content
        for(int i = 0;i < Constants::radio_buffer_size;i++) {
            fm_filter.in_real()[i] = ((float)raw_iq_samples_copy[2*i] - 127.5) / 127.5;
            fm_filter.in_imag()[i] = ((float)raw_iq_samples_copy[2*i+1] - 127.5) / 127.5;
        }
        fm_filter.apply_cplx();

        // Estimate frequency by calculating phase difference between consecutive samples and feed that to audio_filter
        std::complex<float> previous_sample = 0;
        for(int i = 0;i < fm_filter.out_real().size();i++) {
            std::complex<float> current_sample = { fm_filter.out_real()[i], fm_filter.out_imag()[i] };
            auto product = current_sample * previous_sample;
            auto frequency = atan2f(product.imag(), product.real());
            previous_sample = { current_sample.real(),  -current_sample.imag() };
            auto out = frequency * (1.0 * Constants::radio_sample_rate / (2.0 * M_PI * Constants::fm_deviation * Constants::fm_decimation_factor));
            audio_filter.in_real()[i] = out;
        }

        // Scale audio samples by volume and notify sound thread that sound samples are ready
        audio_filter.apply_real();
        for(int i = 0;i < audio_samples.size();i++) {
            audio_samples[i] = this->volume * audio_filter.out_real()[i];
        }
        {
            std::lock_guard<std::mutex> sound_lock(mut_sound);
            audio_samples_copy = audio_samples;
            sound_ready = true;
            cv_sound.notify_one();
        }

        // Calculate noise power if get_noise_power was called
        if(noise_power_sample_count < Constants::noise_power_sample_count) {
            for(int i = 0;i < audio_samples.size();i++) {
                noise_filter.in_real()[i] = audio_filter.out_real()[i];
            }
            noise_filter.apply_real();
            for(auto sample : noise_filter.out_real()){
                average_noise_power += ((sample * sample) - average_noise_power) / (++noise_power_sample_count);
                if(noise_power_sample_count == Constants::noise_power_sample_count) {
                    noise_power_promise.set_value(average_noise_power);
                }
            }
        }
    }
    std::cout << "processing stopped" << std::endl;
}

void Radio::play_audio(std::stop_token st) {
    while(!st.stop_requested()){
        std::unique_lock lock(mut_sound);
        cv_sound.wait(lock, [this] {
            return sound_ready;
        });
        sound_ready = false;
        if(muted) {
            sound->play_audio(no_sound);
        }
        else {
            sound->play_audio(audio_samples_copy);
        }
    }
    std::cout << "sound stopped" << std::endl;
}

void Radio::set_volume(float volume) {
    this->volume = std::clamp(volume, 0.0f, 1.0f);
}
