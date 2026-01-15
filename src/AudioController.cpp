#include "AudioController.h"
#include <QAudioDeviceInfo>
#include <QDebug>
#include <QThread>
#include <QElapsedTimer>

AudioController::AudioController(QObject *parent,Qt5FrameQueue * framequeue)
    : Qt5ThreadObject(parent)
    ,m_iodevice(nullptr)
    ,m_frame_queue(framequeue)
{
    // 设置默认音频格式
    m_format.setSampleRate(44100);
    m_format.setChannelCount(2);
    m_format.setSampleSize(16);
    m_format.setCodec("audio/pcm");
    m_format.setByteOrder(QAudioFormat::LittleEndian);
    m_format.setSampleType(QAudioFormat::SignedInt);

}

AudioController::~AudioController()
{

}

bool AudioController::initload(const QAudioFormat &format)
{
    // 检查格式是否支持
    QAudioDeviceInfo deviceInfo = QAudioDeviceInfo::defaultOutputDevice();
    if (!deviceInfo.isFormatSupported(format)) {
        m_format = deviceInfo.nearestFormat(format);
        qWarning() << "Requested audio format not supported, using nearest format";
        return false;
    }
    return true;
}



void AudioController::start(Priority priority)
{
    output= new QAudioOutput(m_format,this);
    output->setVolume(0.2);
    m_iodevice =output->start();
    Qt5ThreadObject::start(priority);
}

void AudioController::stop()
{
    if(output){
        output->stop();
    }
    Qt5ThreadObject::stop();
}

void AudioController::setVolume(qreal volume)
{
    if(!output)return;
    output->setVolume(volume);
}

qreal AudioController::volume() const
{
    if(!output)return 0.0;
    return output->volume();
}

void AudioController::loop()
{
    if(m_frame_queue && m_iodevice &&  m_frame_queue->size()>0){
        Qt5FrameObject frameObject;
        if( m_frame_queue->dequeue(frameObject)){
            if(frameObject.isAudioFrame()){
               QByteArray bytes= Qt5FrameUtils::Qt5FrameByteArray(frameObject,m_format);
                if(!bytes.isEmpty()){
                    m_iodevice->write(bytes);
               }
            }
        }
    }
}

