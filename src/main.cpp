
#include <QApplication>
#include <QLabel>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QProgressBar>
#include <QIcon>
#include "FanMonitor.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setWindowIcon(QIcon("plasma-widget/contents/icon.png"));

    QWidget window;
    window.setWindowTitle("Yoga Fan Monitor");
    window.resize(420, 300);

    window.setStyleSheet(R"(
        QWidget {
            background-color: #252a34;
            color: white;
            font-family: sans-serif;
        }

        QLabel#title {
            font-size: 20px;
            font-weight: bold;
        }

        QWidget#card {
            background-color: #343b49;
            border-radius: 10px;
        }

        QProgressBar {
            background-color: #414957;
            border: none;
            border-radius: 5px;
            height: 10px;
        }

        QProgressBar::chunk {
            background-color: #55d6a5;
            border-radius: 5px;
        }
    )");

    auto *layout = new QVBoxLayout(&window);
    layout->setContentsMargins(18, 18, 18, 18);
    layout->setSpacing(14);

    auto *title = new QLabel("Yoga Fan Monitor");
    title->setObjectName("title");

    auto *cpuLabel = new QLabel("CPU Temperature: -- °C");
    cpuLabel->setStyleSheet(
        "font-size: 22px; font-weight: bold; color: #55d6a5;"
    );

    layout->addWidget(title);
    layout->addWidget(cpuLabel);

    auto *fan1Label = new QLabel("Fan 1: -- RPM");
    auto *fan1Bar = new QProgressBar;
    fan1Bar->setTextVisible(false);

    auto *fan2Label = new QLabel("Fan 2: -- RPM");
    auto *fan2Bar = new QProgressBar;
    fan2Bar->setTextVisible(false);

    layout->addWidget(fan1Label);
    layout->addWidget(fan1Bar);
    layout->addWidget(fan2Label);
    layout->addWidget(fan2Bar);

    FanMonitor monitor;

    fan1Bar->setRange(0, monitor.fan1MaxRpm() > 0
        ? monitor.fan1MaxRpm() : 1);

    fan2Bar->setRange(0, monitor.fan2MaxRpm() > 0
        ? monitor.fan2MaxRpm() : 1);

    auto updateFan = [](QLabel *label,
                        QProgressBar *bar,
                        int rpm,
                        int maxRpm,
                        const QString &name)
    {
        if (rpm < 0 || maxRpm <= 0)
        {
            label->setText(name + ": unavailable");
            bar->setValue(0);
            return;
        }

        label->setText(
            QString("%1: %2 / %3 RPM")
                .arg(name)
                .arg(rpm)
                .arg(maxRpm)
        );

        bar->setValue(rpm);

        double ratio = static_cast<double>(rpm) / maxRpm;

        QString color = ratio >= 0.75 ? "#ff625c"
                      : ratio >= 0.50 ? "#ffb454"
                      : "#55d6a5";

        bar->setStyleSheet(QString(R"(
            QProgressBar {
                background-color: #414957;
                border: none;
                border-radius: 5px;
                height: 10px;
            }

            QProgressBar::chunk {
                background-color: %1;
                border-radius: 5px;
            }
        )").arg(color));
    };

    auto updateDisplay = [&]()
    {
        int temperature = monitor.cpuTemperature();

        cpuLabel->setText(
    temperature < 0
        ? "CPU Temperature: unavailable"
        : QString("CPU Temperature: %1 °C").arg(temperature)
);

QString cpuColor = temperature < 0 ? "#777777"
                 : temperature >= 85 ? "#ff625c"
                 : temperature >= 70 ? "#ffb454"
                 : "#55d6a5";

cpuLabel->setStyleSheet(
    QString("font-size: 22px; font-weight: bold; color: %1;")
        .arg(cpuColor)
);

        updateFan(fan1Label, fan1Bar,
                  monitor.fan1Rpm(), monitor.fan1MaxRpm(), "Fan 1");

        updateFan(fan2Label, fan2Bar,
                  monitor.fan2Rpm(), monitor.fan2MaxRpm(), "Fan 2");
    };

    QObject::connect(
        &monitor,
        &FanMonitor::readingsChanged,
        &window,
        updateDisplay
    );

    updateDisplay();

    window.show();

    return app.exec();
}
