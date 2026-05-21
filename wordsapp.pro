QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    BackendManager.cpp \
    EditDistance.cpp \
    FavoriteManager.cpp \
    WordNetGraph.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    BackendManager.h \
    EditDistance.h \
    FavoriteManager.h \
    WordEntry.h \
    WordNetGraph.h \
    mainwindow.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

DISTFILES += \
    词库结构说明 \
    词库结构说明 \
    词库结构说明
