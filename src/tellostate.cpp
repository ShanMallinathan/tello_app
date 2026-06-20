#include "tellostate.h"

#include <QStringList>

QString TelloState::toDisplayString() const
{
    if (!valid) {
        return "Waiting for telemetry...";
    }

    QStringList lines;
    lines
        << QString("Battery: %1%").arg(battery)
        << QString("Height: %1 dm").arg(height)
        << QString("TOF: %1 cm").arg(tof)
        << QString("Flight time: %1 s").arg(time)
        << QString("Pitch/Roll/Yaw: %1 / %2 / %3").arg(pitch).arg(roll).arg(yaw)
        << QString("Velocity XYZ: %1 / %2 / %3 cm/s").arg(vgx).arg(vgy).arg(vgz)
        << QString("Acceleration XYZ: %1 / %2 / %3").arg(agx, 0, 'f', 2).arg(agy, 0, 'f', 2).arg(agz, 0, 'f', 2)
        << QString("Temp: %1 - %2 C").arg(templ).arg(temph)
        << QString("Barometer: %1 m").arg(barometer, 0, 'f', 2);

    return lines.join('\n');
}
