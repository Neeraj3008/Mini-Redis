
cmake_minimum_required(VERSION 3.16)

project(MiniRedis)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(mini_redis
    src/main.cpp
    src/database.cpp
    src/command_handler.cpp
    src/logger.cpp
)
