cmake_minimum_required(VERSION 3.16)
project(LinkWords-Integrated VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Network Charts)

set(SOURCES
    main.cpp
    MainWindow.cpp
    Sidebar.cpp
    SearchBar.cpp
    FlashCard.cpp
    WordGraphView.cpp
    GraphNode.cpp
    GraphEdge.cpp
    BackendManager.cpp
    WordNetGraph.cpp
    EditDistance.cpp
    FavoriteManager.cpp
    StudyRecorder.cpp
    AIEngine.cpp
    FavoritesPanel.cpp
    RecitePanel.cpp
    ClozePanel.cpp
    StatisticsPanel.cpp
    SettingsPanel.cpp
    LoadingWidget.cpp
)

set(HEADERS
    WordEntry.h
    MainWindow.h
    Sidebar.h
    SearchBar.h
    FlashCard.h
    WordGraphView.h
    GraphNode.h
    GraphEdge.h
    BackendManager.h
    WordNetGraph.h
    EditDistance.h
    FavoriteManager.h
    StudyRecorder.h
    AIEngine.h
    FavoritesPanel.h
    RecitePanel.h
    ClozePanel.h
    StatisticsPanel.h
    SettingsPanel.h
    LoadingWidget.h
)

add_executable(LinkWords-Integrated ${SOURCES} ${HEADERS})

target_link_libraries(LinkWords-Integrated PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Network
    Qt6::Charts
)
