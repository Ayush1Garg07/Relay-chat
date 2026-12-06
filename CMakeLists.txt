cmake_minimum_required(VERSION 3.16)

project(CppChat)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Server executable
add_executable(chat_server
    src/main.cpp
)

# Client executable
add_executable(chat_client
    src/client.cpp
)