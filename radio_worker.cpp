#include "radio_worker.h"

RadioWorker::RadioWorker(QObject *parent): QObject{parent} {
    SI_Error rc = cfg.LoadFile(cfgFilename);
    if(rc < 0) {
        throw std::runtime_error("Could not open configuration file.");
    }
}

void RadioWorker::stationChanged(int frequency) {
    radio.tune(frequency);
    cfg.SetLongValue("radio", "station", frequency);
}
void RadioWorker::start() {
    auto cfg_station = cfg.GetLongValue("radio", "station", 99100000L);
    auto cfg_volume = cfg.GetDoubleValue("radio", "volume", 0.5);
    auto is_muted = cfg.GetBoolValue("radio", "muted", false);
    emit stationChanged(cfg_station);
    emit stationLoaded(cfg_station);
    emit volumeLoaded(cfg_volume);
    emit muteLoaded(is_muted);
    for(int i = 0;i < 6;i++) {
        emit presetLoaded(i, cfg.GetLongValue("radio", std::format("presets_{}", i).c_str()));
    }
    radio.init_audio(1, 0); // TODO: Handle different devices...
    radio.start(cfg_station, cfg_volume);
    if(is_muted) radio.mute();
}

void RadioWorker::volumeChanged(float volume) {
    radio.set_volume(volume);
    cfg.SetDoubleValue("radio", "volume", volume);
}

void RadioWorker::muted() {
    radio.mute();
    cfg.SetBoolValue("radio", "muted", true);
}
void RadioWorker::unmuted() {
    radio.unmute();
    cfg.SetBoolValue("radio", "muted", false);
}

void RadioWorker::presetStored(int idx, int frequency) {
    cfg.SetLongValue("radio", (std::string("presets_") + std::to_string(idx)).c_str(), frequency);
}
void RadioWorker::seekStarted(int currentStation){
    seek = std::make_unique<Seek>(&this->radio);
    seek->start(currentStation, [this](int frequency) {
        cfg.SetLongValue("radio", "station", frequency);
        emit stationLoaded(frequency);
    });
}
void RadioWorker::seekStopped(){
    seek->stop();
}

#include <iostream>
RadioWorker::~RadioWorker() {
    cfg.SaveFile(cfgFilename);
    std::cout << "RadioWorker destructor" << std::endl;
}
