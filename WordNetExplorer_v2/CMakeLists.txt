cmake_minimum_required(VERSION 3.16)
project(WordNetExplorer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

set(SOURCES
    main.cpp
    Sidebar.cpp
    FlashCard.cpp
    WordGraphView.cpp
    GraphNode.cpp
    GraphEdge.cpp
    SearchBar.cpp
    MainWindow.cpp
    FavoritesPanel.cpp
    StatisticsPanel.cpp
    RecitePanel.cpp
    PracticePanel.cpp
    SettingsPanel.cpp
)

set(HEADERS
    WordEntry.h
    Sidebar.h
    FlashCard.h
    WordGraphView.h
    GraphNode.h
    GraphEdge.h
    SearchBar.h
    FavoritesPanel.h
    StatisticsPanel.h
    RecitePanel.h
    PracticePanel.h
    SettingsPanel.h
    MainWindow.h
)

add_executable(WordNetExplorer ${SOURCES} ${HEADERS})

target_link_libraries(WordNetExplorer PRIVATE
    Qt6::Core
    Qt6::Widgets
)
