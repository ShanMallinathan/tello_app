#include "telloclient.h"

#include <QHostAddress>
#include <QStringList>

namespace {
constexpr quint16 kCommandPort = 8889;
constexpr quint16 kStatePort = 8890;
}

TelloClient::TelloClient(QObject *parent)
    : QObject(parent)
{
    connect(&m_commandSocket, &QUdpSocket::readyRead, this, &TelloClient::processCommandSocket);
    connect(&m_stateSocket, &QUdpSocket::readyRead, this, &TelloClient::processStateSocket);

    m_keepAliveTimer.setInterval(10000);
    connect(&m_keepAliveTimer, &QTimer::timeout, this, &TelloClient::sendKeepAlive);
}

void TelloClient::connectToDrone(const QString &host)
{
    m_host = host.trimmed().isEmpty() ? QStringLiteral("192.168.10.1") : host.trimmed();
    bindSockets();
    sendCommandMode();
}

void TelloClient::disconnectFromDrone()
{
    m_keepAliveTimer.stop();
    if (m_connected) {
        Q_EMIT connectedChanged(false);
    }
    m_connected = false;
    m_commandSocket.close();
    m_stateSocket.close();
    Q_EMIT logMessage("Disconnected sockets.");
}

void TelloClient::sendCommandMode()
{
    sendCommand("command");
}

void TelloClient::startVideo()
{
    sendCommand("streamon");
}

void TelloClient::stopVideo()
{
    sendCommand("streamoff");
}

void TelloClient::takeOff()
{
    sendCommand("takeoff");
}

void TelloClient::land()
{
    sendCommand("land");
}

void TelloClient::emergency()
{
    sendCommand("emergency");
}

void TelloClient::flipLeft()
{
    sendCommand("flip l");
}

void TelloClient::flipRight()
{
    sendCommand("flip r");
}

void TelloClient::setSpeed(int speedCmPerSecond)
{
    sendCommand(QString("speed %1").arg(speedCmPerSecond));
}

void TelloClient::sendRcControl(int leftRight, int forwardBack, int upDown, int yaw)
{
    sendCommand(QString("rc %1 %2 %3 %4")
                    .arg(leftRight)
                    .arg(forwardBack)
                    .arg(upDown)
                    .arg(yaw));
}

bool TelloClient::isConnected() const
{
    return m_connected;
}

TelloState TelloClient::latestState() const
{
    return m_latestState;
}

void TelloClient::processCommandSocket()
{
    while (m_commandSocket.hasPendingDatagrams()) {
        QByteArray datagram;
        datagram.resize(static_cast<int>(m_commandSocket.pendingDatagramSize()));
        QHostAddress sender;
        quint16 senderPort = 0;
        m_commandSocket.readDatagram(datagram.data(), datagram.size(), &sender, &senderPort);

        const QString reply = QString::fromUtf8(datagram).trimmed();
        Q_EMIT commandReply(reply);
        Q_EMIT logMessage(QString("Command reply from %1:%2 -> %3").arg(sender.toString()).arg(senderPort).arg(reply));

        if (!m_connected && reply.compare("ok", Qt::CaseInsensitive) == 0) {
            m_connected = true;
            m_keepAliveTimer.start();
            Q_EMIT connectedChanged(true);
        }
    }
}

void TelloClient::processStateSocket()
{
    while (m_stateSocket.hasPendingDatagrams()) {
        QByteArray datagram;
        datagram.resize(static_cast<int>(m_stateSocket.pendingDatagramSize()));
        m_stateSocket.readDatagram(datagram.data(), datagram.size());
        m_latestState = parseStateDatagram(datagram);
        Q_EMIT telemetryUpdated(m_latestState);
    }
}

void TelloClient::sendKeepAlive()
{
    if (m_connected) {
        sendCommand("command");
    }
}

void TelloClient::sendCommand(const QString &command)
{
    if (m_commandSocket.state() == QAbstractSocket::UnconnectedState) {
        bindSockets();
    }

    const QByteArray data = command.toUtf8();
    const auto bytesWritten = m_commandSocket.writeDatagram(data, QHostAddress(m_host), kCommandPort);
    if (bytesWritten == -1) {
        Q_EMIT logMessage(QString("Failed to send command '%1': %2").arg(command, m_commandSocket.errorString()));
        return;
    }

    Q_EMIT logMessage(QString("Sent: %1").arg(command));
}

void TelloClient::bindSockets()
{
    if (m_commandSocket.state() == QAbstractSocket::BoundState) {
        return;
    }

    if (!m_commandSocket.bind(QHostAddress::AnyIPv4, 0, QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint)) {
        Q_EMIT logMessage(QString("Command socket bind failed: %1").arg(m_commandSocket.errorString()));
    }

    if (!m_stateSocket.bind(QHostAddress::AnyIPv4, kStatePort, QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint)) {
        Q_EMIT logMessage(QString("State socket bind failed: %1").arg(m_stateSocket.errorString()));
    } else {
        Q_EMIT logMessage(QString("Listening for telemetry on UDP %1").arg(kStatePort));
    }
}

TelloState TelloClient::parseStateDatagram(const QByteArray &datagram) const
{
    TelloState state;
    const QString payload = QString::fromUtf8(datagram).trimmed();
    const QStringList fields = payload.split(';', Qt::SkipEmptyParts);

    for (const QString &field : fields) {
        const int sep = field.indexOf(':');
        if (sep <= 0) {
            continue;
        }

        const QString key = field.left(sep);
        const QString value = field.mid(sep + 1);

        if (key == "pitch") state.pitch = value.toInt();
        else if (key == "roll") state.roll = value.toInt();
        else if (key == "yaw") state.yaw = value.toInt();
        else if (key == "vgx") state.vgx = value.toInt();
        else if (key == "vgy") state.vgy = value.toInt();
        else if (key == "vgz") state.vgz = value.toInt();
        else if (key == "templ") state.templ = value.toInt();
        else if (key == "temph") state.temph = value.toInt();
        else if (key == "tof") state.tof = value.toInt();
        else if (key == "h") state.height = value.toInt();
        else if (key == "bat") state.battery = value.toInt();
        else if (key == "baro") state.barometer = value.toFloat();
        else if (key == "time") state.time = value.toInt();
        else if (key == "agx") state.agx = value.toFloat();
        else if (key == "agy") state.agy = value.toFloat();
        else if (key == "agz") state.agz = value.toFloat();
    }

    state.valid = !fields.isEmpty();
    return state;
}
