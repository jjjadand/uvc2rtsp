cmake_minimum_required(VERSION 2.6)
project(demo)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_BUILD_TYPE "Release")
find_package(OpenCV REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})
link_directories(${OpenCV_LIBRARY_DIRS})

add_executable(demo demo.cpp )
target_link_libraries (demo ${OpenCV_LIBRARIES}
                            ${Boost_LIBRARIES}
                            ${OpenCV_LIBS} 
                            ${FFMPEG_LIBRARIES}
                            pthread
                            -lavcodec -lavformat -lavutil -lswscale)



