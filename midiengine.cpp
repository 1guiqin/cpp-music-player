#include "midiengine.h"
#include <QThread>
#include <QDebug>
#ifdef Q_OS_WIN
#include <timeapi.h>
#endif
PlaybackWorker::PlaybackWorker(MidiEngine* engine, QObject* parent)
    : QThread(parent), m_engine(engine) {}
void PlaybackWorker::run() {
    m_engine->runPlayLoop();
}
MidiEngine::MidiEngine(QObject* parent) : QObject(parent) {
#ifdef Q_OS_WIN
    timeBeginPeriod(1);
    if (midiOutOpen(&m_handle, MIDI_MAPPER, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) {
        qWarning() << "无法打开 MIDI 设备";
        m_handle = nullptr;
    }
#endif
}
MidiEngine::~MidiEngine() {
    m_playing = false;
    m_paused  = false;
    m_cond.wakeAll();
    if (m_worker) {
        m_worker->wait();
        delete m_worker;
        m_worker = nullptr;
    }
#ifdef Q_OS_WIN
    if (m_handle) { allNotesOff(); midiOutClose(m_handle); }
    timeEndPeriod(1);
#endif
}
void MidiEngine::loadScore(const Score& score) {
    m_score = score;
    m_pos   = 0;
    programChange(static_cast<int>(score.timbre));
}
void MidiEngine::programChange(int program) {
#ifdef Q_OS_WIN
    if (!m_handle) return;
    DWORD msg = 0xC0 | ((DWORD)(program & 0x7F) << 8);
    midiOutShortMsg(m_handle, msg);
#else
    Q_UNUSED(program)
#endif
}
void MidiEngine::noteOn(int note, int vel) {
#ifdef Q_OS_WIN
    if (!m_handle || note <= 0) return;
    int v = qBound(1, vel * m_volume / 127, 127);
    DWORD msg = 0x90 | ((DWORD)(note & 0x7F) << 8) | ((DWORD)(v & 0x7F) << 16);
    midiOutShortMsg(m_handle, msg);
#else
    Q_UNUSED(note) Q_UNUSED(vel)
#endif
}
void MidiEngine::noteOff(int note) {
#ifdef Q_OS_WIN
    if (!m_handle || note <= 0) return;
    DWORD msg = 0x80 | ((DWORD)(note & 0x7F) << 8);
    midiOutShortMsg(m_handle, msg);
#else
    Q_UNUSED(note)
#endif
}
void MidiEngine::allNotesOff() {
    for (int i = 21; i <= 108; i++) noteOff(i);
}
static bool precisionWait(int totalMs, std::atomic<bool>& playing, std::atomic<bool>& paused) {
    if (totalMs <= 0) return true;
#ifdef Q_OS_WIN
    ULONGLONG deadline = GetTickCount64() + (ULONGLONG)totalMs;
    while (playing && !paused) {
        ULONGLONG now = GetTickCount64();
        if (now >= deadline) break;
        DWORD wait = (DWORD)qMin((ULONGLONG)20, deadline - now);
        ::Sleep(wait);
    }
#else
    int elapsed = 0;
    while (elapsed < totalMs && playing && !paused) {
        QThread::msleep(qMin(20, totalMs - elapsed));
        elapsed += 20;
    }
#endif
    return playing && !paused;
}
void MidiEngine::play() {
    if (m_score.events.empty()) { emit finished(); return; }
    if (m_worker) {
        if (m_worker->isRunning()) {
            m_playing = false;
            m_cond.wakeAll();
            m_worker->wait();
        }
        delete m_worker;
        m_worker = nullptr;
    }
    m_playing = true;
    m_paused  = false;
    m_worker = new PlaybackWorker(this, this);
    m_worker->start();
}
void MidiEngine::runPlayLoop() {
    emit statusChanged("播放中 ♪");
    int beatCount = 0; // 用于力度塑形
#ifdef Q_OS_WIN
    ULONGLONG playStartTick  = GetTickCount64();
    ULONGLONG theoreticalMs  = 0; // 理论上从开始到当前事件结束的累积毫秒
#endif
    while (m_playing && m_pos < (int)m_score.events.size()) {
        {
            QMutexLocker lk(&m_mutex);
            while (m_paused && m_playing) {
                allNotesOff();
                m_cond.wait(&m_mutex);
#ifdef Q_OS_WIN
                playStartTick = GetTickCount64() - theoreticalMs;
#endif
            }
            if (!m_playing) break;
        }
        const MusicEvent& ev = m_score.events[m_pos];
        if (ev.note > 0) {
            int vel = ev.velocity;
            switch (beatCount % 4) {
            case 0:  vel = qBound(10, vel * 112 / 100, 127); break; // 强拍 f
            case 2:  vel = qBound(10, vel *  95 / 100, 127); break; // 次强 mf
            default: vel = qBound(10, vel *  80 / 100, 127); break; // 弱拍 mp
            }
            noteOn(ev.note, vel);
            emit noteChanged(ev.note);
            beatCount++;
        } else {
            emit noteChanged(0);
        }
        emit progressChanged(m_pos, (int)m_score.events.size());
#ifdef Q_OS_WIN
        theoreticalMs += (ULONGLONG)ev.duration;
        int silenceMs = (ev.note > 0) ? (ev.duration * 12 / 100) : 0;
        ULONGLONG noteOffTick = playStartTick + theoreticalMs - (ULONGLONG)silenceMs;
        ULONGLONG eventEndTick = playStartTick + theoreticalMs;
        {
            ULONGLONG now = GetTickCount64();
            if (now < noteOffTick) {
                DWORD wait = (DWORD)(noteOffTick - now);
                ULONGLONG deadline = noteOffTick;
                while (m_playing && !m_paused) {
                    now = GetTickCount64();
                    if (now >= deadline) break;
                    DWORD chunk = (DWORD)qMin((ULONGLONG)20, deadline - now);
                    ::Sleep(chunk);
                }
            }
        }
        if (ev.note > 0) noteOff(ev.note);
        if (silenceMs > 0 && m_playing && !m_paused) {
            ULONGLONG deadline = eventEndTick;
            while (m_playing && !m_paused) {
                ULONGLONG now = GetTickCount64();
                if (now >= deadline) break;
                DWORD chunk = (DWORD)qMin((ULONGLONG)20, deadline - now);
                ::Sleep(chunk);
            }
        }
#else // 非Windows平台
        int soundMs   = (ev.note > 0) ? ev.duration * 88 / 100 : ev.duration;
        int silenceMs = ev.duration - soundMs;
        precisionWait(soundMs, m_playing, m_paused);
        if (ev.note > 0) noteOff(ev.note);
        if (silenceMs > 0) precisionWait(silenceMs, m_playing, m_paused);
#endif
        m_pos++;
    }
    allNotesOff();
    bool done = (m_pos >= (int)m_score.events.size());
    if (done) m_pos = 0;
    m_playing = false;
    emit statusChanged(done ? "播放完毕 ✓" : "已停止");
    emit progressChanged(0, (int)m_score.events.size());
    emit finished();
}
void MidiEngine::pause() {
    QMutexLocker lk(&m_mutex);
    m_paused = true;
    allNotesOff();
    emit statusChanged("已暂停");
}
void MidiEngine::resume() {
    QMutexLocker lk(&m_mutex);
    m_paused = false;
    m_cond.wakeAll();
    emit statusChanged("播放中 ♪");
}
void MidiEngine::stop() {
    {
        QMutexLocker lk(&m_mutex);
        m_playing = false;
        m_paused  = false;
        m_pos     = 0;
        m_cond.wakeAll();
    }
    if (m_worker) {
        m_worker->wait();
    }
    allNotesOff();
}
void MidiEngine::setVolume(int v) {
    m_volume.store(qBound(0, v, 127));
}
void MidiEngine::setTimbre(int program) {
    programChange(program);
}