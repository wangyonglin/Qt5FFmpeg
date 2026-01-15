#ifndef QT5FFMPEGMEDIA_H
#define QT5FFMPEGMEDIA_H

#include <QObject>
#include "Qt5FFmpegUtils.h"
enum FFmpegmedia {
    MEDIA_TYPE_UNKNOWN = -1,
    MEDIA_TYPE_VIDEO,
    MEDIA_TYPE_AUDIO,
    MEDIA_TYPE_DATA,
    MEDIA_TYPE_SUBTITLE,
    MEDIA_TYPE_ATTACHMENT,
    MEDIA_TYPE_NB
};
class Qt5FFmpegmedia : public QObject
{
    Q_OBJECT
public:
    explicit Qt5FFmpegmedia(QObject *parent = nullptr);
    void initload(const FFmpegmedia &type);
    enum AVMediaType type();
    QString string();
    enum FFmpegmedia meida;
};

#endif // QT5FFMPEGMEDIA_H
