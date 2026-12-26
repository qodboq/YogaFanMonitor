#ifndef FANREADER_H
#define FANREADER_H
#include <QString>

class FanReader
{
public:
    FanReader();

    QString findFanDevice() const;
    int readFanRpm(const QString &fan) const;
    int readCpuTemperature() const;
    int readFanMaxRpm(const QString &fan) const;
};

#endif // FANREADER_H