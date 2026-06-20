# Tello Qt Controller

A Qt 6 desktop application for controlling a DJI Tello drone with:

- realtime keyboard flight controls
- live H.264 video streaming in the desktop window
- UDP-based Tello SDK command handling
- live telemetry display and command log

## Features

- Connects to the Tello SDK command endpoint on `192.168.10.1:8889`
- Reads drone state telemetry from UDP `8890`
- Displays the Tello camera stream from UDP `11111`
- Supports takeoff, landing, emergency stop, flips, and speed changes
- Sends `rc` control packets every 100 ms for responsive motion

## Project Layout

```text
tello_app/
├── CMakeLists.txt
├── README.md
└── src/
    ├── main.cpp
    ├── mainwindow.cpp
    ├── mainwindow.h
    ├── telloclient.cpp
    ├── telloclient.h
    ├── tellostate.cpp
    └── tellostate.h
```

## Dependencies

This app targets Ubuntu with Qt 6.

Required packages:

```bash
sudo apt-get update
sudo apt-get install -y \
  build-essential \
  cmake \
  qt6-base-dev \
  qt6-base-dev-tools \
  qt6-multimedia-dev \
  qt6-multimedia-dev-tools \
  libgl1-mesa-dev
```

If your Qt Multimedia backend has trouble opening the UDP stream, install GStreamer plugins too:

```bash
sudo apt-get install -y \
  gstreamer1.0-tools \
  gstreamer1.0-plugins-base \
  gstreamer1.0-plugins-good \
  gstreamer1.0-plugins-bad
```

## Build

```bash
cd /home/vichu/vichu/trello_app/tello_app
cmake -S . -B build
cmake --build build -j
```

## Run

```bash
./build/tello_app
```

## How To Operate

1. Power on the Tello drone.
2. Connect your computer to the Tello Wi-Fi network.
3. Launch the app.
4. Click `Connect`.
5. Wait for `Status: Connected`.
6. The app will request command mode and start the video stream.
7. Use `Take Off` once the stream and telemetry are live.

Keyboard controls while the app window is focused:

- `W` / `S`: forward / backward
- `A` / `D`: strafe left / right
- `Up` / `Down`: rise / descend
- `Left` / `Right`: yaw left / yaw right

Buttons:

- `Take Off`: lift off
- `Land`: controlled landing
- `Start Stream`: enable video streaming
- `Stop Stream`: disable video streaming
- `Flip Left` / `Flip Right`: flip commands
- `Emergency`: immediately stop motors

## Notes

- The Tello video stream is H.264 over UDP on port `11111`.
- The app expects the drone IP to be `192.168.10.1`, which is the Tello default.
- For safe operation, test indoors with propeller guards or in a clear open space.
- `Emergency` is intentionally dangerous. Use it only when you need an immediate motor stop.

## Current Limitation In This Workspace

This workspace did not provide the system privileges needed to install Qt packages, so the source code is prepared and documented, but the build was not fully verified here. Once the packages above are installed on your machine, the project should configure with CMake and build normally.
