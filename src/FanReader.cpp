#include "FanReader.h"

#include <QDir>
#include <QFile>

FanReader::FanReader()
{
}

QString FanReader::findFanDevice() const
{
    QDir hwmonDir("/sys/class/hwmon");

    const QStringList devices =
        hwmonDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);

    for (const QString &device : devices)
    {
        QString path = hwmonDir.filePath(device + "/name");

        QFile file(path);

        if (file.open(QIODevice::ReadOnly))
        {
            QString name = QString::fromUtf8(file.readAll()).trimmed();

            if (name == "lenovo_wmi_other")
            {
                return hwmonDir.filePath(device);
            }
        }
    }

    return {};
}

int FanReader::readFanRpm(const QString &fan) const
{
    QString device = findFanDevice();

    if (device.isEmpty())
        return -1;

    QFile file(device + "/" + fan + "_input");

    if (!file.open(QIODevice::ReadOnly))
        return -1;

    bool ok = false;

    int rpm = file.readAll().trimmed().toInt(&ok);

    if (!ok)
        return -1;

    return rpm;
}

int FanReader::readCpuTemperature() const
{
    QDir hwmonDir("/sys/class/hwmon");

    const QStringList devices =
        hwmonDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);

    for (const QString &device : devices)
    {
        QString path = hwmonDir.filePath(device + "/name");

        QFile nameFile(path);

        if (nameFile.open(QIODevice::ReadOnly))
        {
            QString name = QString::fromUtf8(nameFile.readAll()).trimmed();

            if (name == "coretemp")
            {
                QFile tempFile(hwmonDir.filePath(device + "/temp1_input"));

                if (!tempFile.open(QIODevice::ReadOnly))
                    return -1;

                bool ok = false;
                int temperature = tempFile.readAll().trimmed().toInt(&ok);

                if (!ok)
                    return -1;

                return temperature / 1000;
            }
        }
    }

    return -1;
}

int FanReader::readFanMaxRpm(const QString &fan) const
{
    QString device = findFanDevice();

    if (device.isEmpty())
        return -1;

    QFile file(device + "/" + fan + "_max");

    if (!file.open(QIODevice::ReadOnly))
        return -1;

    bool ok = false;
    int rpm = file.readAll().trimmed().toInt(&ok);

    if (!ok)
        return -1;

    return rpm;
}