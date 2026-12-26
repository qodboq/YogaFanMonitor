# YogaFanMonitor

A lightweight fan speed and CPU temperature monitor for Lenovo Yoga laptops running Linux.

YogaFanMonitor provides two interfaces:

- **Desktop application** – a standalone Qt 6 application.
- **KDE Plasma widget** – displays live fan speeds and CPU temperature directly on the desktop.

## Features

- Live CPU temperature monitoring.
- Fan 1 and Fan 2 RPM monitoring.
- Hardware-reported maximum fan speeds.
- Dynamic progress bars with color indicators.
- Automatic sensor updates every second.
- Native Qt 6 interface.
- Designed for Lenovo Yoga laptops.

## Screenshots

![YogaFanMonitor Desktop Application](screenshots/desktop-app.png)

![YogaFanMonitor KDE Plasma Widget](screenshots/plasma-widget.png)

## Hardware

Initially developed and tested on:

- Lenovo Yoga Slim 7 Ultra 14IPH11
- Intel Panther Lake platform
- Lenovo WMI fan sensors (`lenovo_wmi_other`)
- Linux `coretemp` CPU temperature sensor

Other Lenovo models may require different sensor support.

## Requirements

### Common build dependencies

- Linux
- C++20 compatible compiler (GCC or Clang)
- CMake 3.20 or newer
- Qt 6.8 or newer:
  - Qt Widgets
  - Qt QML
  - Qt Quick

### Additional requirements for KDE Plasma widget

- KDE Plasma 6
- Qt QML runtime
- `kpackagetool6`

## Build on NixOS

This project was developed using a shared Nix development environment.

Enter the development shell:

```bash
nix develop ~/Projects/cpp
```

Configure and build:

```bash
cmake -S . -B build
cmake --build build
```

Run the desktop application:

```bash
./build/YogaFanMonitor
```

**Note:** The Nix development environment described above is specific to the original developer's setup. Other users should use their own Nix development environment or install the dependencies listed below.

## Build on Other Linux Distributions

Install the required dependencies using your distribution's package manager.

### Ubuntu / Debian

```bash
sudo apt install build-essential cmake ninja-build qt6-base-dev qt6-declarative-dev qt6-tools-dev
```

### Fedora

```bash
sudo dnf install gcc-c++ cmake ninja-build qt6-qtbase-devel qt6-qtdeclarative-devel qt6-qttools-devel
```

### Arch Linux

```bash
sudo pacman -S base-devel cmake ninja qt6-base qt6-declarative qt6-tools
```

Package names and available Qt versions may vary between distribution releases. Make sure Qt 6.8 or newer is available.

Configure and build:

```bash
cmake -S . -B build
cmake --build build
```

Run:

```bash
./build/YogaFanMonitor
```

## Install KDE Plasma Widget

After building the project, copy the QML module libraries into the widget:

```bash
cp build/qml/Erik/FanMonitor/* plasma-widget/contents/lib/Erik/FanMonitor/
cp build/libFanMonitorModule.so plasma-widget/contents/lib/Erik/FanMonitor/
```

Install the widget:

```bash
kpackagetool6 --type Plasma/Applet --install ./plasma-widget
```

To update an existing installation:

```bash
kpackagetool6 --type Plasma/Applet --upgrade ./plasma-widget
```

Restart Plasma Shell if necessary:

```bash
systemctl --user restart plasma-plasmashell.service
```

## Project Status

Work in progress.

## License

GPL-3.0-or-later