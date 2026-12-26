#ifndef FANMONITOR_H
#define FANMONITOR_H

#include <QObject>
#include <QTimer>
#include <QtQml/qqmlregistration.h>

#include "FanReader.h"

class FanMonitor : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(int fan1Rpm READ fan1Rpm NOTIFY readingsChanged)
    Q_PROPERTY(int fan2Rpm READ fan2Rpm NOTIFY readingsChanged)
    Q_PROPERTY(int cpuTemperature READ cpuTemperature NOTIFY readingsChanged)
    Q_PROPERTY(int fan1MaxRpm READ fan1MaxRpm CONSTANT)
    Q_PROPERTY(int fan2MaxRpm READ fan2MaxRpm CONSTANT)

public:
    explicit FanMonitor(QObject *parent = nullptr);

    int fan1Rpm() const;
    int fan2Rpm() const;
    int cpuTemperature() const;
    int fan1MaxRpm() const;
    int fan2MaxRpm() const;

signals:
    void readingsChanged();

private:
    void updateReadings();

    FanReader m_reader;
    QTimer m_timer;

    int m_fan1Rpm = -1;
    int m_fan2Rpm = -1;
    int m_cpuTemperature = -1;
    int m_fan1MaxRpm = -1;
    int m_fan2MaxRpm = -1;
};

#endif // FANMONITOR_H