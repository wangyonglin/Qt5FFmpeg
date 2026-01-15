#ifndef AUDIOCONTROLLER_H
#define AUDIOCONTROLLER_H

#include <QObject>
#include <QByteArray>
#include <QMutex>
#include <QWaitCondition>
#include <QAudioFormat>
#include <QAudioOutput>
#include <QIODevice>
#include <QTimer>
#include <memory>
#include "Qt5ThreadObject.h"
#include "Qt5FrameQueue.h"
#include "Qt5FrameUtils.h"

class AudioController : public Qt5ThreadObject
{
    Q_OBJECT
public:
    explicit AudioController(QObject *parent = nullptr,Qt5FrameQueue * framequeue=nullptr);
    ~AudioController();
    bool initload(const QAudioFormat &format);
    void start(Priority priority = InheritPriority);
    void stop();
    void setVolume(qreal volume=0.5);
    qreal volume() const;
private:
    Qt5FrameQueue * m_frame_queue;
    QAudioOutput * output;
    QAudioFormat m_format;
    QIODevice *m_iodevice;

    // Qt5ThreadObject interface
protected:
    void loop() override;
};

#endif // AUDIOCONTROLLER_H
