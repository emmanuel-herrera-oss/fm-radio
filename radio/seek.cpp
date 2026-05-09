#include "seek.h"
#include "filters.h"
#include <cmath>
#include <numeric>
#include <functional>

Seek::Seek(Radio* radio) {
    this->radio = radio;
}

void Seek::seek(std::stop_token st) {
    while(!st.stop_requested()) {
        current_station += 200000;
        if(current_station > 107900000) {
            current_station = 87900000;
        }
        radio->mute();
        radio->tune(current_station);
        onStationChanged(current_station);
        auto powerFuture = radio->get_noise_power();
        powerFuture.wait();
        auto power = powerFuture.get();
        if(power < Constants::seek_noise_power_threshold) {
            radio->unmute();
            std::this_thread::sleep_for(std::chrono::seconds(Constants::seek_listen_seconds));
        }
    }
    radio->unmute();
}

void Seek::start(int starting_station, std::function<void(int)> onStationChanged) {
    this->current_station = starting_station;
    this->onStationChanged = onStationChanged;
    worker = std::jthread(std::bind_front(&Seek::seek, this));
}
void Seek::stop() {
    worker.request_stop();
}
