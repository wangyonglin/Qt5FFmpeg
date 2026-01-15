QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
TEMPLATE = subdirs

SUBDIRS = \
          src \
          examples

# where to find the sub projects - give the folders
src.subdir= src
examples.subdir= examples
# what subproject depends on others
examples.depends = src

# CONFIG += c++17

# # You can make your code fail to compile if it uses deprecated APIs.
# # In order to do so, uncomment the following line.
# #DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

# SOURCES += \
#     main.cpp \
#     Qt5Mailloader.cpp

# HEADERS += \
#     Qt5Mailloader.h

# # Default rules for deployment.
# qnx: target.path = /tmp/$${TARGET}/bin
# else: unix:!android: target.path = /opt/$${TARGET}/bin
# !isEmpty(target.path): INSTALLS += target
