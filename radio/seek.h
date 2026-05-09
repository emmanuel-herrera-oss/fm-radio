#ifndef SEEK_H
#define SEEK_H

#include "radio.h"
#include <thread>
#include <functional>

class Seek
{
public:
    Seek(Radio* radio);
    void start(int starting_station, std::function<void(int)> onStationChanged);
    void stop();
private:
    Radio* radio;
    void seek(std::stop_token st);
    int current_station = 0;
    std::jthread worker;
    std::function<void(int)> onStationChanged;

};

#endif // SEEK_H
