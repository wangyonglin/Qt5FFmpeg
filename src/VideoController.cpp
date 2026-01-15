#include "VideoController.h"

VideoController::VideoController(QObject *parent,Qt5FrameQueue * framequeue)
    : Qt5ThreadObject{parent}
    ,m_frame_queue(framequeue)
{}

void VideoController::loop()
{
    Qt5FrameObject frameObject;
    if(m_frame_queue && m_frame_queue->size()>0){

        if( m_frame_queue->dequeue(frameObject)){
            if(frameObject.isVideoFrame()){
                QImage image = Qt5FrameUtils::Qt5FrameImage(frameObject);
                if(!image.isNull()){
                    emit signalReady(image);
                }
            }
        }
    }
}
