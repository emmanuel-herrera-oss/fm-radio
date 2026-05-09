#define ALSA_IMPLEMENTATION
#include "sound.h"
#include <stdexcept>
#include <format>
#include "constants.h"

Sound::Sound(int card, int device) {
    auto alsa_open_result = alsa_open(&ctx, card, device, SNDRV_PCM_FORMAT_FLOAT_LE, Constants::audio_sample_rate, 1);
    if(alsa_open_result < 0) {
        throw std::runtime_error("Could not open sound device");
    }
}
Sound::~Sound(){
    alsa_close(&ctx);
}
void Sound::play_audio(std::span<float> audio_samples) {
    int sound_result = alsa_write(&ctx, audio_samples.data(), audio_samples.size());
    if(sound_result < 0) {
        throw std::runtime_error(std::format("ioctl failed with errno: {}", errno));
    }
}
