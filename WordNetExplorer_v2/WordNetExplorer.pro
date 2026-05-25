QT += core widgets

CONFIG += c++17

TARGET = WordNetExplorer
TEMPLATE = app

SOURCES += \
    main.cpp \
    Sidebar.cpp \
    FlashCard.cpp \
    WordGraphView.cpp \
    GraphNode.cpp \
    GraphEdge.cpp \
    SearchBar.cpp \
    MainWindow.cpp \
    FavoritesPanel.cpp \
    SettingsPanel.cpp

HEADERS += \
    WordEntry.h \
    Sidebar.h \
    FlashCard.h \
    WordGraphView.h \
    GraphNode.h \
    GraphEdge.h \
    SearchBar.h \
    FavoritesPanel.h \
    SettingsPanel.h \
    MainWindow.h
