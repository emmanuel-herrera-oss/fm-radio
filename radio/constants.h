#ifndef CONSTANTS_H
#define CONSTANTS_H

namespace Constants {
    inline constexpr int radio_sample_rate = 1536000;
    inline constexpr int radio_buffer_size = 32768;
    inline constexpr int audio_sample_rate = 48000;
    inline constexpr int audio_decimation_factor = radio_sample_rate / audio_sample_rate;
    inline constexpr int fm_decimation_factor = 8;
    inline constexpr int fm_deviation = 75000;
    inline constexpr int audio_buffer_size = radio_buffer_size / audio_decimation_factor;
    inline constexpr int noise_power_sample_count = audio_sample_rate / 4; // 250 ms
    inline constexpr float seek_noise_power_threshold = 0.00003f;
    inline constexpr int seek_listen_seconds = 5;
}
#endif // CONSTANTS_H
