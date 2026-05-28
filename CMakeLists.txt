cmake_minimum_required(VERSION 3.10)
project(lab7)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Часть 1 – thread
add_executable(lab7_thread lab7_thread.cpp)

# Часть 1 – async
add_executable(lab7_async lab7_async.cpp)

# Часть 2 – синхронизация
add_executable(lab7_sync lab7_sync.cpp)