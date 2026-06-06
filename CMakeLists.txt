cmake_minimum_required(VERSION 3.10)

# Project name and C++ standard
project(vod_reviewer)
set(CMAKE_CXX_STANDARD 17)

# Tell CMake where your OpenCV build folder is
# (the folder with include, x64/lib, etc.)
set(OpenCV_DIR "C:/opencv-4.12.0/build_mingw")  # <-- change to your path

# Find OpenCV
find_package(OpenCV REQUIRED)

# Add your executable
add_executable(vod_reviewer main.cpp) 

# Link OpenCV headers and libraries
target_include_directories(vod_reviewer PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(vod_reviewer PRIVATE ${OpenCV_LIBS})