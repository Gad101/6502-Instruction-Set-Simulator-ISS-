cmake_minimum_required(VERSION 3.10)
project(i88Sim)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_executable(i88Sim
        src/main.cpp
        src/handlers.cpp
        src/opcodeTable.cpp
        src/cpu6502.cpp
        src/addressingModes.cpp
        include/addressingModes.h
        include/addressingModes.h
        src/addressingModes.cpp
        include/opcodeTable.h
        src/opcodeTable.cpp
)