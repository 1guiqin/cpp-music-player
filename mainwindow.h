#pragma once
#include <QMainWindow>
#include <QThread>
#include <QLabel>
#include <QPushButton>
#include <QSlider>
#include <QProgressBar>
#include <QPlainTextEdit>
#include <QMovie>
#include <QTimer>
#include <QComboBox>
#include <QSet>
#include <QPixmap>
#include "midiengine.h"
#include "scoreparser.h"
class PianoWidget;
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();
protected:
    void dragEnterEvent(QDragEnterEvent* e) override;
    void dropEvent(QDropEvent* e)           override;
    void resizeEvent(QResizeEvent* e)       override;
private slots:
    void onLoadTextClicked();
    void onBuiltinClicked();
    void onPlayClicked();
    void onPauseClicked();
    void onStopClicked();
    void onVolumeChanged(int v);
    void onTimbreChanged(int idx);
    void onProgressChanged(int cur, int total);
    void onStatusChanged(const QString& s);
    void onNoteChanged(int midi);
    void onVizTick();
    void onDiscTick();
private:
    void setupUi();
    void setupConnections();
    void startPlay();
    void drawDisc();
    void loadScoreAndPlay(const Score& s);
    QString midiToName(int midi);
    QLabel*   m_bgLabel;
    QWidget*  m_topWidget;
    QWidget*        m_leftPanel;
    QLabel*         m_catLabel;
    QPlainTextEdit* m_scoreTextEdit;
    QPushButton*    m_loadBtn;
    QPushButton*    m_builtinBtn;
    QComboBox*      m_builtinCombo;
    QLabel*         m_parsedInfoLbl;
    QWidget*     m_rightPanel;
    PianoWidget* m_pianoWidget;
    QLabel*      m_noteLabel;
    QWidget*      m_playerWidget;
    QLabel*   m_discLabel;
    QTimer*   m_discTimer;
    int       m_discAngle = 0;
    QPixmap   m_planetPixmapBase;
    QLabel*       m_trackTitle;
    QLabel*       m_trackSub;
    QLabel*       m_vizBars[20];
    QTimer*       m_vizTimer;
    QProgressBar* m_progress;
    QLabel*       m_timeLbl;
    QPushButton*  m_playBtn;
    QPushButton*  m_pauseBtn;
    QPushButton*  m_stopBtn;
    QLabel*       m_statusLbl;
    QSlider*      m_volSlider;
    QLabel*       m_volIcon;
    QComboBox*    m_timbreBox;
    QThread*    m_engineThread;
    MidiEngine* m_engine;
    bool  m_isPlaying  = false;
    bool  m_isPaused   = false;
    Score m_score;
    int   m_currentMidi = 0;
};
class PianoWidget : public QWidget {
    Q_OBJECT
public:
    explicit PianoWidget(QWidget* parent = nullptr);
    void pressKey(int midi);
    void releaseAll();
protected:
    void paintEvent(QPaintEvent*) override;
private:
    QSet<int> m_pressedKeys;
    static bool isBlackKey(int midi);
};
