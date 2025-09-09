cmake_minimum_required(VERSION 3.10)

project(gtk3_rtsp_viewer
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK3 REQUIRED gtk+-3.0)
pkg_check_modules(GST REQUIRED gstreamer-1.0 gstreamer-video-1.0)

include_directories(
    ${GTK3_INCLUDE_DIRS}
    ${GST_INCLUDE_DIRS}
)

link_directories(
    ${GTK3_LIBRARY_DIRS}
    ${GST_LIBRARY_DIRS}
)

add_definitions(${GTK3_CFLAGS_OTHER} ${GST_CFLAGS_OTHER})

# 🔹 Phải khai báo target trước
add_executable(${PROJECT_NAME}
    src/main.cpp
)

# 🔹 Sau đó mới link thư viện
target_link_libraries(${PROJECT_NAME}
    ${GTK3_LIBRARIES}
    ${GST_LIBRARIES}
)
