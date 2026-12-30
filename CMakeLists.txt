cmake_minimum_required(VERSION 3.25)
project(video LANGUAGES CXX)

# C++20 без GNU-розширень
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# compile_commands.json — для clang-tidy і IDE
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# GStreamer — C-бібліотека без CMake-пакета, тому через pkg-config
find_package(PkgConfig REQUIRED)
pkg_check_modules(GST REQUIRED IMPORTED_TARGET gstreamer-1.0 gstreamer-app-1.0)

# OpenCV має свій CMake-пакет; беремо лише потрібні модулі
find_package(OpenCV REQUIRED COMPONENTS core imgproc imgcodecs)

add_executable(video
        src/main.cpp
        src/media/Pipeline.cpp
        src/media/Pipeline.h
        src/media/Frame.cpp
        src/media/Frame.h
        src/media/GstPtr.h
        src/media/MappedBuffer.cpp
        src/media/MappedBuffer.h
        src/media/FrameSource.cpp
        src/media/FrameSource.h
        src/util/FpsCounter.cpp
        src/util/FpsCounter.h
        src/storage/SnapshotStorage.cpp
        src/storage/SnapshotStorage.h
        src/motion/IMotionDetector.h
        src/motion/FrameDiffDetector.cpp
        src/motion/FrameDiffDetector.h
        src/motion/MotionState.cpp
        src/motion/MotionState.h
)

target_include_directories(video PRIVATE ${PROJECT_SOURCE_DIR}/src)

target_compile_options(video PRIVATE -Wall -Wextra -Wpedantic)

target_link_libraries(video PRIVATE
        PkgConfig::GST
        ${OpenCV_LIBS}
)