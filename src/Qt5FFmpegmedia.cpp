#include "Qt5FFmpegmedia.h"

Qt5FFmpegmedia::Qt5FFmpegmedia(QObject *parent)
    : QObject{parent},
    meida(MEDIA_TYPE_UNKNOWN)
{}

void Qt5FFmpegmedia::initload(const FFmpegmedia &type)
{
    meida=type;
}

enum AVMediaType Qt5FFmpegmedia::type()
{
    switch (meida) {
    case MEDIA_TYPE_VIDEO:
        return AVMEDIA_TYPE_VIDEO;
    case MEDIA_TYPE_AUDIO:
        return AVMEDIA_TYPE_AUDIO;
    case MEDIA_TYPE_DATA:
        return AVMEDIA_TYPE_DATA;
    case MEDIA_TYPE_SUBTITLE:
        return AVMEDIA_TYPE_SUBTITLE;
    case MEDIA_TYPE_ATTACHMENT:
        return AVMEDIA_TYPE_ATTACHMENT;
    case MEDIA_TYPE_UNKNOWN:
    default:
        return AVMEDIA_TYPE_UNKNOWN;
    }
}

QString Qt5FFmpegmedia::string()
{
    switch (meida) {
    case MEDIA_TYPE_VIDEO:
        return QString("video");
    case MEDIA_TYPE_AUDIO:
        return QString("audio");
    case MEDIA_TYPE_DATA:
        return QString("data");
    case MEDIA_TYPE_SUBTITLE:
        return QString("subtitle");
    case MEDIA_TYPE_ATTACHMENT:
        return QString("attachment");
    case MEDIA_TYPE_UNKNOWN:
    default:
        return QString("unknown");
    }
}
