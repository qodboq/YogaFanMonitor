#include "FanMonitor.h"

FanMonitor::FanMonitor(QObject *parent)
    : QObject(parent)
{
    connect(&m_timer, &QTimer::timeout,
        this, &FanMonitor::updateReadings);

m_fan1MaxRpm = m_reader.readFanMaxRpm("fan1");
m_fan2MaxRpm = m_reader.readFanMaxRpm("fan2");

updateReadings();
m_timer.start(1000);
}

int FanMonitor::fan1Rpm() const
{
    return m_fan1Rpm;
}

int FanMonitor::fan2Rpm() const
{
    return m_fan2Rpm;
}

int FanMonitor::cpuTemperature() const
{
    return m_cpuTemperature;
}

int FanMonitor::fan1MaxRpm() const
{
    return m_fan1MaxRpm;
}

int FanMonitor::fan2MaxRpm() const
{
    return m_fan2MaxRpm;
}

void FanMonitor::updateReadings()
{
    int fan1 = m_reader.readFanRpm("fan1");
    int fan2 = m_reader.readFanRpm("fan2");
    int temperature = m_reader.readCpuTemperature();

    if (fan1 != m_fan1Rpm ||
        fan2 != m_fan2Rpm ||
        temperature != m_cpuTemperature)
    {
        m_fan1Rpm = fan1;
        m_fan2Rpm = fan2;
        m_cpuTemperature = temperature;

        emit readingsChanged();
    }
}

