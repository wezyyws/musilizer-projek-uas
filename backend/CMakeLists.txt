cmake_minimum_required(VERSION 3.16)

project(MusilizerBackend VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(musilizer_backend
    src/main.cpp
    src/Song.cpp
    src/Library.cpp
    src/Playlist.cpp
    src/HistoryStack.cpp
    src/PriorityQueue.cpp
    src/FileManager.cpp
)

target_include_directories(musilizer_backend PRIVATE include)
