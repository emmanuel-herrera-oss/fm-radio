#ifndef RADIO_WORKER_H
#define RADIO_WORKER_H

#include <QObject>
#include "radio.h"
#include "seek.h"
#include "SimpleIni.h"

class RadioWorker : public QObject
{
    Q_OBJECT
public:
    explicit RadioWorker(QObject *parent = nullptr);
    ~RadioWorker();

public slots:
    void start();
    void presetStored(int idx, int frequency);
    void muted();
    void unmuted();
    void stationChanged(int frequency);
    void volumeChanged(float volume);
    void seekStarted(int starting_station);
    void seekStopped();
private:
    Radio radio;
    CSimpleIniA cfg;
    const char* cfgFilename = "cfg.ini";
    std::unique_ptr<Seek> seek;
signals:
    void stationLoaded(int frequency);
    void presetLoaded(int index, int frequency);
    void volumeLoaded(float volume);
    void muteLoaded(bool muted);

};

#endif // RADIO_WORKER_H
