#pragma once

#include "telloclient.h"

#include <QHash>
#include <QMainWindow>

class QKeyEvent;
class QLabel;
class QLineEdit;
class QListWidget;
class QTimer;
class QPushButton;
class QSlider;
class QTextEdit;
class QVideoWidget;
class QMediaPlayer;
class QAudioOutput;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private Q_SLOTS:
    void connectDrone();
    void refreshRcControl();
    void setConnectedState(bool connected);
    void appendLog(const QString &message);
    void updateTelemetry(const TelloState &state);
    void updateReply(const QString &reply);

private:
    void buildUi();
    void wireSignals();
    void setKeyState(int key, bool pressed);
    int axisValue(int negativeKey, int positiveKey) const;

    TelloClient m_tello;
    QTimer *m_rcTimer = nullptr;
    QMediaPlayer *m_mediaPlayer = nullptr;
    QAudioOutput *m_audioOutput = nullptr;
    QVideoWidget *m_videoWidget = nullptr;
    QLabel *m_statusLabel = nullptr;
    QLabel *m_replyLabel = nullptr;
    QTextEdit *m_telemetryView = nullptr;
    QListWidget *m_logView = nullptr;
    QLineEdit *m_hostInput = nullptr;
    QSlider *m_speedSlider = nullptr;
    QHash<int, bool> m_keyStates;
};
