#ifndef SOUND_H
#define SOUND_H

#include "nanoalsa.h"
#include <span>

class Sound
{
public:
    Sound(int card, int device);
    ~Sound();
    void play_audio(std::span<float> audio);

private:
    alsa_t ctx;
};

#endif // SOUND_H
