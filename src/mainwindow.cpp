#include "mainwindow.h"

#include <QAudioOutput>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMediaPlayer>
#include <QPushButton>
#include <QSlider>
#include <QTextEdit>
#include <QTimer>
#include <QUrl>
#include <QVideoWidget>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    buildUi();
    wireSignals();

    m_rcTimer = new QTimer(this);
    m_rcTimer->setInterval(100);
    connect(m_rcTimer, &QTimer::timeout, this, &MainWindow::refreshRcControl);
    m_rcTimer->start();

    setWindowTitle("Tello Qt Controller");
    resize(1280, 820);
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if (event->isAutoRepeat()) {
        QMainWindow::keyPressEvent(event);
        return;
    }

    setKeyState(event->key(), true);
}

void MainWindow::keyReleaseEvent(QKeyEvent *event)
{
    if (event->isAutoRepeat()) {
        QMainWindow::keyReleaseEvent(event);
        return;
    }

    setKeyState(event->key(), false);
}

void MainWindow::connectDrone()
{
    m_tello.connectToDrone(m_hostInput->text());
    m_mediaPlayer->setSource(QUrl("udp://0.0.0.0:11111"));
    m_mediaPlayer->play();
}

void MainWindow::refreshRcControl()
{
    if (!m_tello.isConnected()) {
        return;
    }

    const int leftRight = axisValue(Qt::Key_A, Qt::Key_D);
    const int forwardBack = axisValue(Qt::Key_S, Qt::Key_W);
    const int upDown = axisValue(Qt::Key_Down, Qt::Key_Up);
    const int yaw = axisValue(Qt::Key_Left, Qt::Key_Right);

    m_tello.sendRcControl(leftRight, forwardBack, upDown, yaw);
}

void MainWindow::setConnectedState(bool connected)
{
    m_statusLabel->setText(connected ? "Status: Connected" : "Status: Disconnected");
    if (connected) {
        m_tello.startVideo();
        m_tello.setSpeed(m_speedSlider->value());
    } else {
        m_mediaPlayer->stop();
    }
}

void MainWindow::appendLog(const QString &message)
{
    m_logView->insertItem(0, message);
}

void MainWindow::updateTelemetry(const TelloState &state)
{
    m_telemetryView->setPlainText(state.toDisplayString());
}

void MainWindow::updateReply(const QString &reply)
{
    m_replyLabel->setText(QString("Last reply: %1").arg(reply));
}

void MainWindow::buildUi()
{
    auto *central = new QWidget(this);
    auto *root = new QHBoxLayout(central);

    auto *videoLayout = new QVBoxLayout();
    m_videoWidget = new QVideoWidget(this);
    m_videoWidget->setMinimumSize(840, 630);
    videoLayout->addWidget(m_videoWidget, 1);

    m_statusLabel = new QLabel("Status: Disconnected", this);
    m_replyLabel = new QLabel("Last reply: -", this);
    videoLayout->addWidget(m_statusLabel);
    videoLayout->addWidget(m_replyLabel);

    auto *sidebar = new QVBoxLayout();

    auto *connectionBox = new QGroupBox("Connection", this);
    auto *connectionLayout = new QGridLayout(connectionBox);
    m_hostInput = new QLineEdit("192.168.10.1", connectionBox);
    auto *connectButton = new QPushButton("Connect", connectionBox);
    auto *disconnectButton = new QPushButton("Disconnect", connectionBox);
    connectionLayout->addWidget(new QLabel("Drone IP", connectionBox), 0, 0);
    connectionLayout->addWidget(m_hostInput, 0, 1, 1, 2);
    connectionLayout->addWidget(connectButton, 1, 0);
    connectionLayout->addWidget(disconnectButton, 1, 1);
    sidebar->addWidget(connectionBox);

    auto *flightBox = new QGroupBox("Flight", this);
    auto *flightLayout = new QGridLayout(flightBox);
    auto *takeOffButton = new QPushButton("Take Off", flightBox);
    auto *landButton = new QPushButton("Land", flightBox);
    auto *streamOnButton = new QPushButton("Start Stream", flightBox);
    auto *streamOffButton = new QPushButton("Stop Stream", flightBox);
    auto *flipLeftButton = new QPushButton("Flip Left", flightBox);
    auto *flipRightButton = new QPushButton("Flip Right", flightBox);
    auto *emergencyButton = new QPushButton("Emergency", flightBox);
    flightLayout->addWidget(takeOffButton, 0, 0);
    flightLayout->addWidget(landButton, 0, 1);
    flightLayout->addWidget(streamOnButton, 1, 0);
    flightLayout->addWidget(streamOffButton, 1, 1);
    flightLayout->addWidget(flipLeftButton, 2, 0);
    flightLayout->addWidget(flipRightButton, 2, 1);
    flightLayout->addWidget(emergencyButton, 3, 0, 1, 2);
    sidebar->addWidget(flightBox);

    auto *controlBox = new QGroupBox("Realtime Controls", this);
    auto *controlLayout = new QVBoxLayout(controlBox);
    auto *speedLabel = new QLabel("Speed (cm/s)", controlBox);
    m_speedSlider = new QSlider(Qt::Horizontal, controlBox);
    m_speedSlider->setRange(10, 100);
    m_speedSlider->setValue(40);
    auto *helpLabel = new QLabel(
        "W/S forward/back\n"
        "A/D strafe left/right\n"
        "Up/Down altitude\n"
        "Left/Right yaw",
        controlBox);
    controlLayout->addWidget(speedLabel);
    controlLayout->addWidget(m_speedSlider);
    controlLayout->addWidget(helpLabel);
    sidebar->addWidget(controlBox);

    auto *telemetryBox = new QGroupBox("Telemetry", this);
    auto *telemetryLayout = new QVBoxLayout(telemetryBox);
    m_telemetryView = new QTextEdit(telemetryBox);
    m_telemetryView->setReadOnly(true);
    telemetryLayout->addWidget(m_telemetryView);
    sidebar->addWidget(telemetryBox, 1);

    auto *logBox = new QGroupBox("Log", this);
    auto *logLayout = new QVBoxLayout(logBox);
    m_logView = new QListWidget(logBox);
    logLayout->addWidget(m_logView);
    sidebar->addWidget(logBox, 1);

    root->addLayout(videoLayout, 2);
    root->addLayout(sidebar, 1);
    setCentralWidget(central);

    m_mediaPlayer = new QMediaPlayer(this);
    m_audioOutput = new QAudioOutput(this);
    m_audioOutput->setVolume(0.0f);
    m_mediaPlayer->setAudioOutput(m_audioOutput);
    m_mediaPlayer->setVideoOutput(m_videoWidget);

    connect(connectButton, &QPushButton::clicked, this, &MainWindow::connectDrone);
    connect(disconnectButton, &QPushButton::clicked, &m_tello, &TelloClient::disconnectFromDrone);
    connect(takeOffButton, &QPushButton::clicked, &m_tello, &TelloClient::takeOff);
    connect(landButton, &QPushButton::clicked, &m_tello, &TelloClient::land);
    connect(streamOnButton, &QPushButton::clicked, &m_tello, &TelloClient::startVideo);
    connect(streamOffButton, &QPushButton::clicked, &m_tello, &TelloClient::stopVideo);
    connect(flipLeftButton, &QPushButton::clicked, &m_tello, &TelloClient::flipLeft);
    connect(flipRightButton, &QPushButton::clicked, &m_tello, &TelloClient::flipRight);
    connect(emergencyButton, &QPushButton::clicked, &m_tello, &TelloClient::emergency);
    connect(m_speedSlider, &QSlider::valueChanged, &m_tello, &TelloClient::setSpeed);
    connect(m_mediaPlayer, &QMediaPlayer::errorOccurred, this, [this](QMediaPlayer::Error, const QString &errorString) {
        appendLog(QString("Video error: %1").arg(errorString));
    });
}

void MainWindow::wireSignals()
{
    connect(&m_tello, &TelloClient::connectedChanged, this, &MainWindow::setConnectedState);
    connect(&m_tello, &TelloClient::logMessage, this, &MainWindow::appendLog);
    connect(&m_tello, &TelloClient::telemetryUpdated, this, &MainWindow::updateTelemetry);
    connect(&m_tello, &TelloClient::commandReply, this, &MainWindow::updateReply);
}

void MainWindow::setKeyState(int key, bool pressed)
{
    m_keyStates.insert(key, pressed);
    refreshRcControl();
}

int MainWindow::axisValue(int negativeKey, int positiveKey) const
{
    const bool negative = m_keyStates.value(negativeKey, false);
    const bool positive = m_keyStates.value(positiveKey, false);

    if (negative == positive) {
        return 0;
    }

    return (positive ? 1 : -1) * m_speedSlider->value();
}
