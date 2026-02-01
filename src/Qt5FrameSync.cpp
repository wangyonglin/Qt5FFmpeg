#include "Qt5FFmpegSync.h"
#include <QDebug>
#include <chrono>
Qt5FFmpegSync::Qt5FFmpegSync(QObject *parent)
    : QObject{parent}
{}

int64_t Qt5FFmpegSync::audioSync(int64_t time)
{
    return this->audiotime =time;
}
int64_t Qt5FFmpegSync::videoSync(int64_t  time)
{
    return videotime= time;
}

int64_t Qt5FFmpegSync::audioTime()
{
    return this->audiotime;
}

int64_t Qt5FFmpegSync::videoTime()
{
    return videotime;
}


void Qt5FFmpegSync::initSync()
{
    QMutexLocker locker(&mutex);
    __locktime_root_flag=false;
    __locktime_start_time_ms=0;
    audiotime=0;
    videotime=0;

}
void Qt5FFmpegSync::startSync()
{
    QMutexLocker locker(&mutex);
    if (!__locktime_root_flag)
    {
        __locktime_start_time_ms = get_now_ms();
        __locktime_root_flag=true;
    }
}

int64_t Qt5FFmpegSync::get_now_ms()
{
    auto now = std::chrono::system_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();
}

int64_t Qt5FFmpegSync::masterSynch()
{
    QMutexLocker locker(&mutex);
    int64_t curr_time= get_now_ms();
    if (curr_time >__locktime_start_time_ms)
    {
        return  curr_time - __locktime_start_time_ms;
    }
    return 0;
}
