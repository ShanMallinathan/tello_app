#pragma once

#include "tellostate.h"

#include <QObject>
#include <QTimer>
#include <QUdpSocket>

class TelloClient : public QObject {
    Q_OBJECT

public:
    explicit TelloClient(QObject *parent = nullptr);

    void connectToDrone(const QString &host = "192.168.10.1");
    void disconnectFromDrone();

    void sendCommandMode();
    void startVideo();
    void stopVideo();
    void takeOff();
    void land();
    void emergency();
    void flipLeft();
    void flipRight();
    void setSpeed(int speedCmPerSecond);
    void sendRcControl(int leftRight, int forwardBack, int upDown, int yaw);

    [[nodiscard]] bool isConnected() const;
    [[nodiscard]] TelloState latestState() const;

Q_SIGNALS:
    void connectedChanged(bool connected);
    void logMessage(const QString &message);
    void telemetryUpdated(const TelloState &state);
    void commandReply(const QString &reply);

private Q_SLOTS:
    void processCommandSocket();
    void processStateSocket();
    void sendKeepAlive();

private:
    void sendCommand(const QString &command);
    void bindSockets();
    TelloState parseStateDatagram(const QByteArray &datagram) const;

    QUdpSocket m_commandSocket;
    QUdpSocket m_stateSocket;
    QTimer m_keepAliveTimer;
    QString m_host = "192.168.10.1";
    bool m_connected = false;
    TelloState m_latestState;
};
