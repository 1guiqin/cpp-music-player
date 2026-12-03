#include "mainwindow.h"
#include <QApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QMimeData>
#include <QUrl>
#include <QPixmap>
#include <QFile>
#include <QIODevice>
#include <QMessageBox>
#include <QSettings>
#include <QMetaObject>
#include <QMovie>
#include <QResizeEvent>
#include <QPainter>
#include <QPainterPath>
#include <QLinearGradient>
#include <QRadialGradient>
#include <QSpacerItem>
#include <QSizePolicy>
#include <QScrollBar>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <cmath>
static const char* QIFENGLE_SCORE =
    "TITLE=起风了\n"
    "BPM=208\n"
    "\n"
    "0 L7 M1 M2 M3 300 L3 0 M5 M3 300 L2 L5 PAUSE\n"
    "0 L7 M1 M2 M3 300 L2 0 M5 M3 M2 M3 M1 M2 L7 M1 300 L5\n"
    "0 L7 M1 M2 M3 300 L3 0 M5 M3 300 L2 L5 PAUSE\n"
    "0 L7 M1 M2 M3 300 L2 0 M5 M3 M2 M3 M1 M2 L7 M1 300 L5\n"
    "0 L7 M1 M2 M3 300 L3 0 M5 M3 300 L2 L5 PAUSE\n"
    "0 L7 M1 M2 M3 300 L2 0 M5 M3 M2 M3 M1 M2 L7 M1 300 L5\n"
    "0 L7 M1 M2 M3 300 L3 0 M5 M3 300 L2 L5 PAUSE\n"
    "0 L7 M1 M2 M3 300 L2 0 M5 M3 M2 M3 M1 M2 L7 M1 300 L5\n"
    "0 M6 M3 M2 L6 M3 L6 M2 M3 L6 PAUSE PAUSE PAUSE\n"
    "0 M2 700 M1 300 M2 700 0 M1 300 M2 M3 M5 0 M3 700 300 M2\n"
    "700 0 M1 300 M2 700 0 M1 M2 M3 M2 M1 300 L5 PAUSE\n"
    "0 M2 700 M1 300 M2 700 0 M1 300 M2 M3 M5 0 M3 700 300 M2\n"
    "700 0 M3 300 M2 0 M1 700 300 M2 PAUSE PAUSE PAUSE\n"
    "0 M2 700 M1 300 M2 700 0 M1 300 M2 M3 M5 0 M3 700 300 M2\n"
    "700 0 M3 300 M2 0 M1 700 300 L6 PAUSE\n"
    "0 M3 M2 M1 M2 300 M1 PAUSE 0 M3 M2 M1 M2 300 M1\n"
    "700 0 L5 M3 M2 M1 M2 300 M1 PAUSE PAUSE PAUSE\n"
    "0 M1 M2 M3 M1 M6 0 M5 M6 300 PAUSE 700 0 M1 300 M7\n"
    "0 M6 M7 300 PAUSE PAUSE 0 M7 0 M6 M7 300 PAUSE M3\n"
    "0 H1 H2 H1 M7 300 M6 M5 M6 0 M5 M6 PAUSE M5 M6 M5 300 M6\n"
    "0 M5 M2 300 PAUSE 0 M5 700 300 M3 PAUSE PAUSE PAUSE\n"
    "0 M1 M2 M3 M1 M6 0 M5 M6 300 PAUSE 700 0 M1 300 M7\n"
    "0 M6 M7 300 PAUSE PAUSE 0 M7 0 M6 M7 300 PAUSE M3\n"
    "0 H1 H2 H1 M7 300 M6 M5 M6 0 H3 H3 300 PAUSE M5 M6\n"
    "0 H3 H3 300 PAUSE 0 M5 700 300 M6 PAUSE PAUSE PAUSE PAUSE PAUSE\n"
    "0 H1 H2 H3 0 H6 H5 300 PAUSE 0 H6 H5 300 PAUSE 0 H6 H5 300 PAUSE\n"
    "0 H2 H3 300 H3 0 H6 H5 300 PAUSE 0 H6 H5 300 PAUSE 0 H6 H5 300 PAUSE\n"
    "0 H2 H3 300 H2 0 H1 M6 300 PAUSE 0 H1 H1 300 H2\n"
    "0 H1 300 M6 700 0 PAUSE 300 H1 700 H3 PAUSE\n"
    "0 H3 H4 H3 H2 H3 300 H2 700\n"
    "0 H1 H2 H3 0 H6 H5 PAUSE H6 H5 PAUSE H6 H5 300 PAUSE H3 H3\n"
    "0 H6 H5 PAUSE H6 H5 PAUSE H6 H5 700 300 H3 700 H2\n"
    "0 H1 M6 700 300 H3 700 H2 0 H1 300 M6 700 H1 H1\n"
    "PAUSE PAUSE PAUSE PAUSE PAUSE\n"
    "0 M6 300 H3 700 H2 0 H1 M6 700 300 H3 H2 700 300\n"
    "0 H1 M6 300 700 H1 H1 PAUSE PAUSE\n"
    "0 L7 M1 M2 M3 300 L3 0 M5 M3 300 L2 L5 PAUSE\n"
    "0 L7 M1 M2 M3 300 L2 0 M5 M3 M2 M3 M1 M2 L7 M1 300 L5\n"
    "0 L7 M1 M2 M3 300 L3 0 M5 M3 300 L2 L5 PAUSE\n"
    "0 M6 M3 M2 L6 M3 L6 M2 M3 L6 PAUSE PAUSE PAUSE\n"
    "0 M2 700 M1 300 M2 700 0 M1 300 M2 M3 M5 0 M3 700 300 M2\n"
    "700 0 M1 300 M2 700 0 M1 M2 M3 M2 M1 300 L5 PAUSE\n"
    "0 M2 700 M1 300 M2 700 0 M1 300 M2 M3 M5 0 M3 700 300 M2\n"
    "700 0 M3 300 M2 0 M1 700 300 M2 PAUSE PAUSE PAUSE\n"
    "0 M2 700 M1 300 M2 700 0 M1 300 M2 M3 M5 0 M3 700 300 M2\n"
    "700 0 M3 300 M2 0 M1 700 300 L6 PAUSE\n"
    "0 M3 M2 M1 M2 300 M1 PAUSE 0 M3 M2 M1 M2 300 M1\n"
    "700 0 L5 M3 M2 M1 M2 300 M1 PAUSE PAUSE PAUSE\n"
    "0 M1 M2 M3 M1 M6 0 M5 M6 300 PAUSE 700 0 M1 300 M7\n"
    "0 M6 M7 300 PAUSE PAUSE 0 M7 0 M6 M7 300 PAUSE M3\n"
    "0 H1 H2 H1 M7 300 M6 M5 M6 0 M5 M6 PAUSE M5 M6 M5 300 M6\n"
    "0 M5 M2 300 PAUSE 0 M5 700 300 M3 PAUSE PAUSE PAUSE\n"
    "0 M1 M2 M3 M1 M6 0 M5 M6 300 PAUSE 700 0 M1 300 M7\n"
    "0 M6 M7 300 PAUSE PAUSE 0 M7 0 M6 M7 300 PAUSE M3\n"
    "0 H1 H2 H1 M7 300 M6 M5 M6 0 H3 H3 300 PAUSE M5 M6\n"
    "0 H3 H3 300 PAUSE 0 M5 700 300 M6 PAUSE PAUSE PAUSE PAUSE PAUSE\n"
    "0 H1 H2 H3 0 H6 H5 300 PAUSE 0 H6 H5 300 PAUSE 0 H6 H5 300 PAUSE\n"
    "0 H2 H3 300 H3 0 H6 H5 300 PAUSE 0 H6 H5 300 PAUSE 0 H6 H5 300 PAUSE\n"
    "0 H2 H3 300 H2 0 H1 M6 300 PAUSE 0 H1 H1 300 H2\n"
    "0 H1 300 M6 700 0 PAUSE 300 H1 700 H3 PAUSE\n"
    "0 H3 H4 H3 H2 H3 300 H2 700\n"
    "0 H1 H2 H3 0 H6 H5 PAUSE H6 H5 PAUSE H6 H5 300 PAUSE H3 H3\n"
    "0 H6 H5 PAUSE H6 H5 PAUSE H6 H5 700 300 H3 700 H2\n"
    "0 H1 M6 700 300 H3 700 H2 0 H1 300 M6 700 H1 H1\n"
    "PAUSE PAUSE PAUSE PAUSE PAUSE\n"
    "0 H1 H2 H3 0 H6 H5 300 PAUSE 0 H6 H5 300 PAUSE 0 H6 H5 300 PAUSE\n"
    "0 H2 H3 300 H3 0 H6 H5 300 PAUSE 0 H6 H5 300 PAUSE 0 H6 H5 300 PAUSE\n"
    "0 H2 H3 300 H2 0 H1 M6 300 PAUSE 0 H1 H1 300 H2\n"
    "0 H1 300 M6 700 0 PAUSE 300 H1 700 H3 PAUSE\n"
    "0 H3 H4 H3 H2 H3 300 H2 700\n"
    "0 H1 H2 H3 0 H6 H5 PAUSE H6 H5 PAUSE H6 H5 300 PAUSE H3 H3\n"
    "0 H6 H5 PAUSE H6 H5 PAUSE H6 H5 700 300 H3 700 H2\n"
    "0 H1 M6 700 300 H3 700 H2 0 H1 300 M6 700 H1 H1\n"
    "PAUSE PAUSE PAUSE PAUSE PAUSE\n"
    "0 M6 300 H3 700 H2 0 H1 M6 700 300 H3 H2 700 300\n"
    "0 H1 M6 300 700 H1 H1 PAUSE PAUSE PAUSE PAUSE PAUSE PAUSE PAUSE PAUSE\n";
static const char* LITTLE_STAR_SCORE =
    "TITLE=小星星\n"
    "BPM=120\n"
    "\n"
    "300 M1 M1 M5 M5 M6 M6 0 PAUSE M5\n"
    "300 M4 M4 M3 M3 M2 M2 0 PAUSE M1\n"
    "300 M5 M5 M4 M4 M3 M3 0 PAUSE M2\n"
    "300 M5 M5 M4 M4 M3 M3 0 PAUSE M2\n"
    "300 M1 M1 M5 M5 M6 M6 0 PAUSE M5\n"
    "300 M4 M4 M3 M3 M2 M2 0 PAUSE M1\n";
static const char* ODE_SCORE =
    "TITLE=欢乐颂\n"
    "BPM=108\n"
    "\n"
    "0 M3 M3 M4 M5 M5 M4 M3 M2 M1 M1 M2 M3 300 M3 0 M2 300 M2 PAUSE\n"
    "0 M3 M3 M4 M5 M5 M4 M3 M2 M1 M1 M2 M3 300 M2 0 M1 300 M1 PAUSE\n"
    "0 M2 M2 M3 M1 M2 M3 M4 M3 M1 M2 M3 M4 M3 M2 M1 M2 300 L5 PAUSE\n"
    "0 M3 M3 M4 M5 M5 M4 M3 M2 M1 M1 M2 M3 300 M2 0 M1 300 M1 PAUSE\n";
static const char* TWO_TIGERS_SCORE =
    "TITLE=两只老虎\n"
    "BPM=130\n"
    "\n"
    "300 M1 M2 M3 M1 M1 M2 M3 M1\n"
    "M3 M4 0 PAUSE M5 M3 M4 0 PAUSE M5\n"
    "0 M5 M6 M5 M4 300 M3 M1 0 M5 M6 M5 M4 300 M3 M1\n"
    "300 M1 L5 0 PAUSE M1 M1 L5 0 PAUSE M1\n";
struct BuiltinSong {
    const char* name;
    const char* data;
};
static const BuiltinSong BUILTIN_SONGS[] = {
    { "🌬️ 起风了",  QIFENGLE_SCORE    },
    { "⭐ 小星星",  LITTLE_STAR_SCORE },
    { "🎉 欢乐颂",  ODE_SCORE         },
    { "🐯 两只老虎", TWO_TIGERS_SCORE  },
};
static const int BUILTIN_COUNT = 4;
static Score buildScore(const char* data) {
    ScoreParser p;
    p.parse(data);
    return p.result;
}
static QPixmap makeCircle(const QPixmap& src, int sz) {
    QPixmap scaled = src.scaled(sz, sz, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    QPixmap result(sz, sz);
    result.fill(Qt::transparent);
    QPainter p(&result);
    p.setRenderHint(QPainter::Antialiasing);
    QPainterPath path;
    path.addEllipse(0, 0, sz, sz);
    p.setClipPath(path);
    int dx = (scaled.width()-sz)/2, dy = (scaled.height()-sz)/2;
    p.drawPixmap(-dx, -dy, scaled);
    return result;
}
static QPixmap loadCatPixmap(int sz) {
    QPixmap pix(":/cat_avatar.jpg");
    if (pix.isNull()) pix = QPixmap("cat_avatar.jpg");
    if (pix.isNull()) return QPixmap();
    return makeCircle(pix, sz);
}
static QPixmap loadPlanetPixmap(int sz) {
    QPixmap pix(":/planet_disc.png");
    if (pix.isNull()) pix = QPixmap("planet_disc.png");
    if (pix.isNull()) return QPixmap();
    return makeCircle(pix, sz);
}
PianoWidget::PianoWidget(QWidget* parent) : QWidget(parent) {
    setMinimumSize(300, 120);
    setAttribute(Qt::WA_OpaquePaintEvent, false);
}
bool PianoWidget::isBlackKey(int midi) {
    int m = midi % 12;
    return m==1||m==3||m==6||m==8||m==10;
}
void PianoWidget::pressKey(int midi) {
    releaseAll();
    if (midi > 0) m_pressedKeys.insert(midi);
    update();
}
void PianoWidget::releaseAll() {
    m_pressedKeys.clear();
    update();
}
void PianoWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    int W = width(), H = height();
    p.save();
    p.translate(0, H * 0.12);
    QTransform shear;
    shear.shear(0.18, 0);
    p.setTransform(shear * p.transform());
    const int MIDI_MIN = 48, MIDI_MAX = 84;
    auto isWhite = [](int m){ int r=m%12; return r!=1&&r!=3&&r!=6&&r!=8&&r!=10; };
    int whiteCount = 0;
    for (int m = MIDI_MIN; m <= MIDI_MAX; m++) if (isWhite(m)) whiteCount++;
    float wkW = (float)W / whiteCount;
    float wkH = H * 0.82f;
    float bkW = wkW * 0.6f;
    float bkH = wkH * 0.6f;
    float bkOffY = H * 0.12f;
    QRectF frame(0, bkOffY*0.3f, W, wkH + bkOffY*0.2f);
    QPainterPath framePath;
    framePath.addRoundedRect(frame, 6, 6);
    QLinearGradient woodGrad(0,0,0,H);
    woodGrad.setColorAt(0,   QColor(60,30,10));
    woodGrad.setColorAt(0.3, QColor(90,50,20));
    woodGrad.setColorAt(1,   QColor(40,20,5));
    p.fillPath(framePath, woodGrad);
    p.setPen(QPen(QColor(20,10,3), 2));
    p.drawPath(framePath);
    int wIdx = 0;
    for (int m = MIDI_MIN; m <= MIDI_MAX; m++) {
        if (!isWhite(m)) continue;
        float x = wIdx * wkW + 1, y = bkOffY;
        QRectF kr(x, y, wkW-1.5f, wkH);
        bool pressed = m_pressedKeys.contains(m);
        QPainterPath kp; kp.addRoundedRect(kr, 2, 3);
        if (pressed) {
            QLinearGradient pg(x,y,x,y+wkH);
            pg.setColorAt(0, QColor(220,180,255)); pg.setColorAt(0.4, QColor(200,150,255)); pg.setColorAt(1, QColor(160,100,240));
            p.fillPath(kp, pg); p.setPen(QPen(QColor(200,160,255,180), 1.5));
        } else {
            QLinearGradient wg(x,y,x,y+wkH);
            wg.setColorAt(0, QColor(255,255,255)); wg.setColorAt(0.7, QColor(240,240,245)); wg.setColorAt(1, QColor(210,210,220));
            p.fillPath(kp, wg); p.setPen(QPen(QColor(180,160,200,120), 0.8f));
        }
        p.drawPath(kp);
        if (m % 12 == 0) {
            p.save(); p.setPen(QColor(pressed?200:130, pressed?160:110, pressed?255:200, 160));
            p.setFont(QFont("Arial", 7));
            p.drawText(QRectF(x,y+wkH-14,wkW,14), Qt::AlignHCenter, QString("C%1").arg(m/12-1));
            p.restore();
        }
        wIdx++;
    }
    wIdx = 0; float prevWhiteX = -1;
    for (int m = MIDI_MIN; m <= MIDI_MAX; m++) {
        if (isWhite(m)) { prevWhiteX = wIdx * wkW; wIdx++; continue; }
        float x = prevWhiteX + wkW - bkW*0.5f, y = bkOffY;
        QRectF kr(x, y, bkW, bkH);
        QPainterPath kp; kp.addRoundedRect(kr, 2, 3);
        bool pressed = m_pressedKeys.contains(m);
        if (pressed) {
            QLinearGradient pg(x,y,x,y+bkH);
            pg.setColorAt(0, QColor(180,120,255)); pg.setColorAt(1, QColor(100,50,200));
            p.fillPath(kp, pg); p.setPen(QPen(QColor(200,160,255), 1));
        } else {
            QLinearGradient bg(x,y,x,y+bkH);
            bg.setColorAt(0, QColor(55,40,70)); bg.setColorAt(0.4, QColor(30,20,50)); bg.setColorAt(1, QColor(15,8,30));
            p.fillPath(kp, bg); p.setPen(QPen(QColor(100,80,130,80), 0.8f));
        }
        p.drawPath(kp);
    }
    p.restore();
    p.setPen(QColor(200,170,255,120)); p.setFont(QFont("Arial", 9, QFont::Bold));
    p.drawText(QRect(0, 2, W, 14), Qt::AlignHCenter, "🎹  实时钢琴");
}
MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {

    setupUi();
    m_engineThread=new QThread(this);
    m_engine=new MidiEngine();
    m_engine->moveToThread(m_engineThread);
    m_engineThread->start();
    connect(m_engineThread,&QThread::finished,m_engine,&QObject::deleteLater);
    setupConnections();
    setAcceptDrops(true);
}
MainWindow::~MainWindow() {
    m_engine->stop();
    m_engineThread->quit();m_engineThread->wait();
    delete m_engine;
}
void MainWindow::setupUi() {
    setWindowTitle("🎵  乐谱播放器");
    resize(1040, 720);
    setMinimumSize(820, 580);
    setStyleSheet(R"(
        QMainWindow, QWidget#central { background: transparent; }
        QWidget#leftPanel, QWidget#rightPanel, QWidget#playerWidget {
            background: rgba(4,2,14,0.55);
            border-radius: 18px;
            border: 1px solid rgba(180,140,255,0.18);
        }
        QLabel { background: transparent; color: #ede9fe; }
        QPushButton {
            background: rgba(80,40,140,0.42);
            border: 1px solid rgba(160,120,240,0.38);
            border-radius: 10px;
            padding: 8px 18px;
            color: #e8d8ff;
            font-size: 13px;
            font-weight: 500;
        }
        QPushButton:hover   { background: rgba(120,70,200,0.58); border-color: rgba(200,160,255,0.68); }
        QPushButton:pressed { background: rgba(80,40,160,0.7); }
        QPushButton:disabled{ color: rgba(180,150,220,0.28); background: rgba(60,30,100,0.18); }
        QPushButton#playBtn, QPushButton#pauseBtn, QPushButton#stopBtn {
            border-radius: 22px;
            min-width: 44px; max-width: 44px;
            min-height: 44px; max-height: 44px;
            padding: 0; font-size: 17px;
        }
        QPushButton#playBtn {
            background: rgba(140,80,240,0.55);
            border-color: rgba(180,130,255,0.7);
        }
        QPushButton#playBtn:hover { background: rgba(160,100,255,0.72); }
        QProgressBar {
            border: none; border-radius: 4px; height: 6px;
            background: rgba(80,50,130,0.3);
        }
        QProgressBar::chunk {
            border-radius: 4px;
            background: qlineargradient(x1:0,y1:0,x2:1,y2:0,
                stop:0 #a78bfa, stop:0.5 #e879f9, stop:1 #f0abfc);
        }
        QPlainTextEdit {
            background: rgba(10,5,30,0.55);
            border: 1px solid rgba(140,100,220,0.3);
            border-radius: 10px;
            color: rgba(220,200,255,0.9);
            font-size: 13px;
            font-family: "Consolas","Courier New",monospace;
            selection-background-color: rgba(140,90,240,0.4);
        }
        QSlider::groove:horizontal {
            height: 5px; background: rgba(100,70,160,0.3); border-radius: 3px;
        }
        QSlider::handle:horizontal {
            background: #c084fc; width: 14px; height: 14px;
            margin: -5px 0; border-radius: 7px;
            border: 2px solid rgba(255,255,255,0.35);
        }
        QSlider::sub-page:horizontal {
            background: qlineargradient(x1:0,y1:0,x2:1,y2:0,
                stop:0 #a78bfa, stop:1 #e879f9);
            border-radius: 3px;
        }
        QComboBox {
            background: rgba(60,30,110,0.42);
            border: 1px solid rgba(150,110,230,0.38);
            border-radius: 9px; padding: 5px 10px;
            color: #e0d4ff; font-size: 12px; min-width: 100px;
        }
        QComboBox::drop-down { border: none; width: 18px; }
        QComboBox QAbstractItemView {
            background: #15053a;
            border: 1px solid rgba(150,110,230,0.4);
            color: #e0d4ff;
            selection-background-color: rgba(110,70,200,0.5);
        }
        QScrollBar:vertical { background: transparent; width: 4px; }
        QScrollBar::handle:vertical { background: rgba(160,120,240,0.4); border-radius: 2px; }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
    )");
    auto* central = new QWidget(this);
    central->setObjectName("central");
    setCentralWidget(central);
    m_bgLabel = new QLabel(central);
    m_bgLabel->setScaledContents(true);
    m_bgLabel->lower();
    QMovie* mv = new QMovie(":/background.gif", QByteArray(), m_bgLabel);
    if (!mv->isValid()) { delete mv; mv = new QMovie("background.gif", QByteArray(), m_bgLabel); }
    if (mv->isValid()) { m_bgLabel->setMovie(mv); mv->start(); }
    else {
        delete mv;
        m_bgLabel->setStyleSheet(
            "background: qlineargradient(x1:0,y1:0,x2:1,y2:1,"
            "stop:0 #04001a,stop:0.5 #0a0330,stop:1 #020012);");
    }
    auto* mainLay = new QVBoxLayout(central);
    mainLay->setContentsMargins(12,12,12,12);
    mainLay->setSpacing(8);
    m_topWidget = new QWidget();
    m_topWidget->setStyleSheet("background:transparent;");
    auto* topLay = new QHBoxLayout(m_topWidget);
    topLay->setContentsMargins(0,0,0,0);
    topLay->setSpacing(10);
    m_leftPanel = new QWidget();
    m_leftPanel->setObjectName("leftPanel");
    auto* leftLay = new QVBoxLayout(m_leftPanel);
    leftLay->setContentsMargins(14,14,14,14);
    leftLay->setSpacing(7);
    m_catLabel = new QLabel();
    m_catLabel->setFixedSize(110, 110);
    m_catLabel->setAlignment(Qt::AlignCenter);
    {
        QPixmap catPix = loadCatPixmap(110);
        if (!catPix.isNull())
        {
            m_catLabel->setPixmap(catPix);
            m_catLabel->setStyleSheet("border-radius:55px; border:2px solid rgba(200,160,255,0.5);");
        }
        else
        {
            m_catLabel->setText(" ");
            m_catLabel->setStyleSheet("border-radius:55px; background:rgba(80,40,140,0.4);"
                                      "border:2px solid rgba(160,120,240,0.4); font-size:44px;");
        }
    }
    auto* catRow = new QHBoxLayout();
    catRow->addStretch(); catRow->addWidget(m_catLabel); catRow->addStretch();
    leftLay->addLayout(catRow);
    auto* builtinRow = new QHBoxLayout();
    m_builtinCombo = new QComboBox();
    for (int i = 0; i < BUILTIN_COUNT; i++)
        m_builtinCombo->addItem(QString::fromUtf8(BUILTIN_SONGS[i].name));
    m_builtinBtn = new QPushButton("▶ 播放内置");
    m_builtinBtn->setFixedHeight(32);
    builtinRow->addWidget(m_builtinCombo, 1);
    builtinRow->addWidget(m_builtinBtn);
    leftLay->addLayout(builtinRow);
    auto* divider = new QLabel("── 或手动输入 / 图片识别 ──");
    divider->setStyleSheet("font-size:10px;color:rgba(180,160,220,0.5);");
    divider->setAlignment(Qt::AlignCenter);
    leftLay->addWidget(divider);
    m_scoreTextEdit = new QPlainTextEdit();
    m_scoreTextEdit->setPlaceholderText(
        "粘贴 yuepu 格式乐谱，例如：\n\n"
        "TITLE=小星星\n"
        "BPM=120\n\n"
        "300 M1 M1 M5 M5 M6 M6 0 PAUSE M5\n"
        "300 M4 M4 M3 M3 M2 M2 0 PAUSE M1\n\n"
        "格式说明：\n"
        "  0      → 短音（八分）\n"
        "  300    → 长音（四分）\n"
        "  700    → 短休止\n"
        "  PAUSE  → 长休止\n"
        "  音符   → [X/L/M/H/T][1-7][#/b]?\n"
        "  例: M1 L7 H3 M4# M3b");
    m_scoreTextEdit->setMinimumHeight(80);
    leftLay->addWidget(m_scoreTextEdit, 1);
    m_parsedInfoLbl = new QLabel();
    m_parsedInfoLbl->setStyleSheet("font-size:11px;color:rgba(134,239,172,0.9);");
    m_parsedInfoLbl->setWordWrap(true);
    leftLay->addWidget(m_parsedInfoLbl);
    m_loadBtn = new QPushButton("▶  解析并播放");
    m_loadBtn->setFixedHeight(32);
    leftLay->addWidget(m_loadBtn);
    topLay->addWidget(m_leftPanel, 1);
    m_rightPanel = new QWidget();
    m_rightPanel->setObjectName("rightPanel");
    auto* rightLay = new QVBoxLayout(m_rightPanel);
    rightLay->setContentsMargins(12,14,12,14);
    rightLay->setSpacing(6);
    auto* pianoTitle = new QLabel("🎹  实时演奏");
    pianoTitle->setStyleSheet("font-size:12px;font-weight:700;letter-spacing:2px;color:rgba(210,180,255,0.9);");
    pianoTitle->setAlignment(Qt::AlignCenter);
    rightLay->addWidget(pianoTitle);
    m_pianoWidget = new PianoWidget();
    m_pianoWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    rightLay->addWidget(m_pianoWidget, 1);
    m_noteLabel = new QLabel("等待播放...");
    m_noteLabel->setAlignment(Qt::AlignCenter);
    m_noteLabel->setStyleSheet("font-size:13px;color:rgba(220,180,255,0.9);font-weight:500;");
    rightLay->addWidget(m_noteLabel);
    topLay->addWidget(m_rightPanel, 1);
    mainLay->addWidget(m_topWidget, 618);
    m_playerWidget = new QWidget();
    m_playerWidget->setObjectName("playerWidget");
    auto* playerLay = new QHBoxLayout(m_playerWidget);
    playerLay->setContentsMargins(18,12,18,12);
    playerLay->setSpacing(16);
    m_discLabel = new QLabel();
    m_discLabel->setFixedSize(80, 80);
    m_discLabel->setAlignment(Qt::AlignCenter);
    m_planetPixmapBase = loadPlanetPixmap(80);
    if (m_planetPixmapBase.isNull()) {
        QPixmap disc(80,80); disc.fill(Qt::transparent);
        QPainter pd(&disc); pd.setRenderHint(QPainter::Antialiasing);
        QRadialGradient rg(40,40,40);
        rg.setColorAt(0.0, QColor(100,50,160)); rg.setColorAt(0.6, QColor(30,10,70)); rg.setColorAt(1.0, QColor(10,3,25));
        pd.setBrush(rg); pd.setPen(QPen(QColor(160,100,240,100),1.5)); pd.drawEllipse(1,1,78,78);
        m_planetPixmapBase = disc;
    }
    m_discLabel->setPixmap(m_planetPixmapBase);
    m_discTimer = new QTimer(this);
    m_discTimer->setInterval(40);
    connect(m_discTimer, &QTimer::timeout, this, &MainWindow::onDiscTick);
    playerLay->addWidget(m_discLabel);
    auto* cenLay = new QVBoxLayout();
    cenLay->setSpacing(6);
    m_trackTitle = new QLabel("--  未加载  --");
    m_trackTitle->setStyleSheet("font-size:15px;font-weight:700;color:#f5f0ff;");
    cenLay->addWidget(m_trackTitle);
    m_trackSub = new QLabel();
    m_trackSub->setStyleSheet("font-size:10px;color:rgba(190,170,230,0.55);margin-top:-3px;");
    cenLay->addWidget(m_trackSub);
    auto* vizRow = new QHBoxLayout();
    vizRow->setSpacing(2);
    for (int i = 0; i < 20; i++) {
        m_vizBars[i] = new QLabel();
        m_vizBars[i]->setFixedWidth(6);
        m_vizBars[i]->setMinimumHeight(4);
        m_vizBars[i]->setMaximumHeight(32);
        m_vizBars[i]->setStyleSheet("background:rgba(167,139,250,0.2);border-radius:3px;");
        vizRow->addWidget(m_vizBars[i]);
    }
    vizRow->addStretch();
    cenLay->addLayout(vizRow);
    auto* progRow = new QHBoxLayout();
    m_progress = new QProgressBar();
    m_progress->setRange(0,100); m_progress->setValue(0);
    m_progress->setFixedHeight(6); m_progress->setTextVisible(false);
    m_timeLbl = new QLabel("0/0");
    m_timeLbl->setStyleSheet("font-size:11px;color:rgba(180,160,220,0.5);min-width:50px;");
    m_timeLbl->setAlignment(Qt::AlignRight|Qt::AlignVCenter);
    progRow->addWidget(m_progress, 1);
    progRow->addWidget(m_timeLbl);
    cenLay->addLayout(progRow);
    auto* ctrlRow = new QHBoxLayout();
    ctrlRow->setSpacing(10);
    m_playBtn  = new QPushButton("▶");
    m_pauseBtn = new QPushButton("⏸");
    m_stopBtn  = new QPushButton("⏹");
    m_playBtn->setObjectName("playBtn");
    m_pauseBtn->setObjectName("pauseBtn");
    m_stopBtn->setObjectName("stopBtn");
    m_playBtn->setEnabled(false);
    m_pauseBtn->setEnabled(false);
    m_stopBtn->setEnabled(false);
    m_statusLbl = new QLabel("就绪");
    m_statusLbl->setStyleSheet("font-size:12px;font-weight:600;color:rgba(134,239,172,0.9);");
    ctrlRow->addWidget(m_playBtn);
    ctrlRow->addWidget(m_pauseBtn);
    ctrlRow->addWidget(m_stopBtn);
    ctrlRow->addSpacing(12);
    ctrlRow->addWidget(m_statusLbl, 1);
    m_volIcon   = new QLabel("🔊");
    m_volSlider = new QSlider(Qt::Horizontal);
    m_volSlider->setRange(0,127); m_volSlider->setValue(100);
    m_volSlider->setFixedWidth(85);
    m_timbreBox = new QComboBox();
    m_timbreBox->addItems({"🎹 钢琴","🎻 弦乐","🪈 长笛","🎸 吉他","🔔 颤音"});
    ctrlRow->addWidget(m_volIcon);
    ctrlRow->addWidget(m_volSlider);
    ctrlRow->addWidget(m_timbreBox);
    cenLay->addLayout(ctrlRow);
    playerLay->addLayout(cenLay, 1);
    mainLay->addWidget(m_playerWidget, 382);
    m_vizTimer = new QTimer(this);
    m_vizTimer->setInterval(65);
    connect(m_vizTimer, &QTimer::timeout, this, &MainWindow::onVizTick);
    m_vizTimer->start();
}
void MainWindow::resizeEvent(QResizeEvent* e) {
    QMainWindow::resizeEvent(e);
    if(m_bgLabel)m_bgLabel->setGeometry(0,0,width(),height());
}
void MainWindow::dragEnterEvent(QDragEnterEvent* e) {
    if(e->mimeData()->hasUrls())e->acceptProposedAction();
}
void MainWindow::dropEvent(QDropEvent *e)
{
    auto urls=e->mimeData()->urls();
    if(urls.isEmpty())return;
    QString path=urls[0].toLocalFile();
    QFile f(path);
    if(!f.open(QIODevice::ReadOnly))return;
    QString text=QString::fromUtf8(f.readAll());
    m_scoreTextEdit->setPlainText(text);
    onLoadTextClicked();
}
void MainWindow::drawDisc() {
    QPixmap rotated(80,80);rotated.fill(Qt::transparent);
    QPainter p(&rotated);p.setRenderHint(QPainter::Antialiasing);
    p.translate(40,40);p.rotate(m_discAngle);p.translate(-40,-40);
    p.drawPixmap(0,0,m_planetPixmapBase);
    m_discLabel->setPixmap(rotated);
}
void MainWindow::onDiscTick() {
    m_discAngle=(m_discAngle+3)%360;
    drawDisc();
}
void MainWindow::setupConnections() {
    connect(m_loadBtn,&QPushButton::clicked,this,&MainWindow::onLoadTextClicked);
    connect(m_playBtn,&QPushButton::clicked,this,&MainWindow::onPlayClicked);
    connect(m_pauseBtn,&QPushButton::clicked,this,&MainWindow::onPauseClicked);
    connect(m_stopBtn,&QPushButton::clicked,this,&MainWindow::onStopClicked);
    connect(m_builtinBtn,&QPushButton::clicked,this,&MainWindow::onBuiltinClicked);
    connect(m_volSlider,    &QSlider::valueChanged, this, &MainWindow::onVolumeChanged);
    connect(m_timbreBox,    QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onTimbreChanged);
    connect(m_engine,&MidiEngine::progressChanged,this,&MainWindow::onProgressChanged,Qt::QueuedConnection);
    connect(m_engine,&MidiEngine::statusChanged,this,&MainWindow::onStatusChanged,Qt::QueuedConnection);
    connect(m_engine,&MidiEngine::noteChanged,this,&MainWindow::onNoteChanged,Qt::QueuedConnection);
    connect(m_engine,&MidiEngine::finished,this,[this](){
    m_isPlaying=false;m_isPaused=false;
    m_playBtn->setEnabled(!m_score.events.empty());
    m_pauseBtn->setEnabled(false);
    m_stopBtn->setEnabled(false);
    m_discTimer->stop();
    m_discLabel->setPixmap(m_planetPixmapBase);
    m_pianoWidget->releaseAll();
    m_currentMidi=0;
    },Qt::QueuedConnection);
}
void MainWindow::onLoadTextClicked() {
    QString text = m_scoreTextEdit->toPlainText().trimmed();
    if (text.isEmpty()) {
        m_parsedInfoLbl->setText("⚠ 请先输入简谱内容");
        m_parsedInfoLbl->setStyleSheet("font-size:11px;color:rgba(250,200,80,0.9);");
        return;
    }
    ScoreParser parser;
    if (parser.parse(text.toStdString())) {
        loadScoreAndPlay(parser.result);
    } else {
        m_parsedInfoLbl->setText("❌ 解析失败，请检查格式");
        m_parsedInfoLbl->setStyleSheet("font-size:11px;color:rgba(248,113,113,0.9);");
    }
}
void MainWindow::onBuiltinClicked() {
    int idx=m_builtinCombo->currentIndex();
    if(idx<0||idx>=BUILTIN_COUNT)return;
    Score s=buildScore(BUILTIN_SONGS[idx].data);
    m_scoreTextEdit->setPlainText(QString::fromUtf8(BUILTIN_SONGS[idx].data));
    loadScoreAndPlay(s);
}
void MainWindow::loadScoreAndPlay(const Score& s) {
    m_score = s;
    m_trackTitle->setText(QString::fromStdString(m_score.title));
    {
        long long totalMs = 0;
        for (const auto& ev : m_score.events) totalMs += ev.duration;
        int ts = (int)(totalMs / 1000);
        QString dur = QString("%1:%2").arg(ts/60).arg(ts%60,2,10,QChar('0'));
        m_trackSub->setText(QString("♩=%1  %2个事件  预计 %3")
            .arg(m_score.bpm).arg(m_score.events.size()).arg(dur));
        m_parsedInfoLbl->setText(QString("✅ 解析成功：%1 个事件，BPM=%2，预计时长 %3")
            .arg(m_score.events.size()).arg(m_score.bpm).arg(dur));
    }
    m_parsedInfoLbl->setStyleSheet("font-size:11px;color:rgba(134,239,172,0.9);");
    m_playBtn->setEnabled(true);
    startPlay();
}
void MainWindow::startPlay() {
    if (m_score.events.empty()) return;
    QMetaObject::invokeMethod(m_engine, "stop", Qt::BlockingQueuedConnection);
    m_engine->loadScore(m_score);
    QMetaObject::invokeMethod(m_engine, "play", Qt::QueuedConnection);
    m_isPlaying = true; m_isPaused = false;
    m_playBtn->setEnabled(false);
    m_pauseBtn->setEnabled(true);
    m_stopBtn->setEnabled(true);
    m_discTimer->start();
}
void MainWindow::onPlayClicked() {
    if (m_isPaused) {
        QMetaObject::invokeMethod(m_engine, "resume", Qt::QueuedConnection);
        m_isPaused = false; m_pauseBtn->setText("⏸");
        m_discTimer->start();
    } else startPlay();
}
void MainWindow::onPauseClicked() {
    if (!m_isPaused) {
        QMetaObject::invokeMethod(m_engine, "pause", Qt::QueuedConnection);
        m_isPaused = true; m_pauseBtn->setText("▶");
        m_discTimer->stop();
        m_pianoWidget->releaseAll();
    } else {
        QMetaObject::invokeMethod(m_engine, "resume", Qt::QueuedConnection);
        m_isPaused = false; m_pauseBtn->setText("⏸");
        m_discTimer->start();
    }
}
void MainWindow::onStopClicked() {
    QMetaObject::invokeMethod(m_engine, "stop", Qt::QueuedConnection);
    m_isPlaying = false; m_isPaused = false;
    m_pauseBtn->setText("⏸");
    m_playBtn->setEnabled(!m_score.events.empty());
    m_pauseBtn->setEnabled(false);
    m_stopBtn->setEnabled(false);
    m_discTimer->stop();
    m_discLabel->setPixmap(m_planetPixmapBase);
    m_pianoWidget->releaseAll();
    m_currentMidi = 0;
}
void MainWindow::onVolumeChanged(int v) {
    QMetaObject::invokeMethod(m_engine, "setVolume", Qt::QueuedConnection, Q_ARG(int,v));
    m_volIcon->setText(v==0?"🔇":v<50?"🔉":"🔊");
}
void MainWindow::onTimbreChanged(int idx) {
    static const int progs[] = {0,48,73,25,11};
    if (idx>=0&&idx<5)
        QMetaObject::invokeMethod(m_engine, "setTimbre", Qt::QueuedConnection, Q_ARG(int,progs[idx]));
}
void MainWindow::onProgressChanged(int cur, int total) {
    if (total<=0) { m_progress->setValue(0); m_timeLbl->setText("0/0"); return; }
    m_progress->setValue(cur*100/total);
    m_timeLbl->setText(QString("%1/%2").arg(cur).arg(total));
}
void MainWindow::onStatusChanged(const QString& s) {
    m_statusLbl->setText(s);
    bool ok = s.contains("播放中");
    m_statusLbl->setStyleSheet(ok
        ? "font-size:12px;font-weight:600;color:rgba(134,239,172,0.9);"
        : "font-size:12px;font-weight:600;color:rgba(250,200,80,0.9);");
}
void MainWindow::onNoteChanged(int midi) {
    m_currentMidi = midi;
    m_pianoWidget->pressKey(midi);
    if (midi > 0)
        m_noteLabel->setText("♪ " + midiToName(midi) + "  (" + QString::number(midi) + ")");
    else
        m_noteLabel->setText("♩ 休止符");
}
void MainWindow::onVizTick() {
    static float phases[20] = {};
    bool active = m_isPlaying && !m_isPaused && m_currentMidi > 0;
    for (int i = 0; i < 20; i++) {
        phases[i] += 0.12f + i * 0.02f;
        float v = (sinf(phases[i]) * 0.5f + 0.5f);
        int h;
        if (active) {
            int notePos = (m_currentMidi - 21) % 20;
            float dist  = fabsf((float)(i - notePos)) / 10.0f;
            v = v * (1.0f - dist * 0.5f);
            h = qBound(4, (int)(v*32), 32);
            int hue = (m_currentMidi * 4 + i * 17) % 360;
            m_vizBars[i]->setStyleSheet(
                QString("background:hsla(%1,75%,70%,0.85);border-radius:3px;").arg(hue));
        } else {
            phases[i] *= 0.78f;
            h = qBound(4, (int)(sinf(phases[i])*5+8), 14);
            m_vizBars[i]->setStyleSheet("background:rgba(167,139,250,0.18);border-radius:3px;");
        }
        m_vizBars[i]->setFixedHeight(h);
    }
}
QString MainWindow::midiToName(int midi) {
    static const char* ns[] = {"C","C#","D","D#","E","F","F#","G","G#","A","A#","B"};
    if (midi < 0) return "?";
    return QString("%1%2").arg(ns[midi%12]).arg(midi/12-1);
}
