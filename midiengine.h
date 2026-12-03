#pragma once
#include <QObject>
#include <QMutex>
#include <QWaitCondition>
#include <QThread>
#include <atomic>
#include <vector>
#include "scoreparser.h"
#ifdef Q_OS_WIN
#include <Windows.h>
#include <mmsystem.h>
#endif
class MidiEngine;
class PlaybackWorker : public QThread {
    Q_OBJECT
public:
    explicit PlaybackWorker(MidiEngine* engine, QObject* parent = nullptr);
protected:
    void run() override;
private:
    MidiEngine* m_engine;
};
class MidiEngine : public QObject {
    Q_OBJECT
    friend class PlaybackWorker;
public:
    explicit MidiEngine(QObject* parent = nullptr);
    ~MidiEngine();
    void loadScore(const Score& score);
public slots:
    void play();
    void pause();
    void resume();
    void stop();
    void setVolume(int v);   // 0–127
    void setTimbre(int program); // MIDI program 0–127
signals:
    void progressChanged(int current, int total);
    void statusChanged(const QString& status);
    void noteChanged(int midiNote);
    void finished();
private:
    void noteOn (int note, int vel);
    void noteOff(int note);
    void allNotesOff();
    void programChange(int program);
    void runPlayLoop(); // 真正的播放循环，跑在 PlaybackWorker 线程里
    Score  m_score;
    int    m_pos     = 0;
    std::atomic<bool> m_playing{false};
    std::atomic<bool> m_paused{false};
    std::atomic<int>  m_volume{100};
    QMutex         m_mutex;
    QWaitCondition m_cond;
    PlaybackWorker* m_worker = nullptr;
#ifdef Q_OS_WIN
    HMIDIOUT m_handle = nullptr;
#endif
};