QT       += core gui widgets network charts
CONFIG   += c++17
TARGET    = LinkWords-Integrated
TEMPLATE  = app

SOURCES += \
    main.cpp \
    MainWindow.cpp \
    Theme.cpp \
    Sidebar.cpp \
    SearchBar.cpp \
    FlashCard.cpp \
    WordGraphView.cpp \
    GraphNode.cpp \
    GraphEdge.cpp \
    BackendManager.cpp \
    WordNetGraph.cpp \
    EditDistance.cpp \
    FavoriteManager.cpp \
    StudyRecorder.cpp \
    AIEngine.cpp \
    FavoritesPanel.cpp \
    RecitePanel.cpp \
    ClozePanel.cpp \
    StatisticsPanel.cpp \
    LoadingWidget.cpp \
    SettingsPanel.cpp

HEADERS += \
    WordEntry.h \
    Theme.h \
    MainWindow.h \
    Sidebar.h \
    SearchBar.h \
    FlashCard.h \
    WordGraphView.h \
    GraphNode.h \
    GraphEdge.h \
    BackendManager.h \
    WordNetGraph.h \
    EditDistance.h \
    FavoriteManager.h \
    StudyRecorder.h \
    AIEngine.h \
    FavoritesPanel.h \
    RecitePanel.h \
    ClozePanel.h \
    StatisticsPanel.h \
    SettingsPanel.h \
    LoadingWidget.h
