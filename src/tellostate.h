#pragma once

#include <QString>

struct TelloState {
    int pitch = 0;
    int roll = 0;
    int yaw = 0;
    int vgx = 0;
    int vgy = 0;
    int vgz = 0;
    int templ = 0;
    int temph = 0;
    int tof = 0;
    int height = 0;
    int battery = 0;
    float barometer = 0.0f;
    int time = 0;
    float agx = 0.0f;
    float agy = 0.0f;
    float agz = 0.0f;
    bool valid = false;

    QString toDisplayString() const;
};
