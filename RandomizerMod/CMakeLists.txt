cmake_minimum_required(VERSION 3.22)

set(TARGET RandomizerMod)
project(${TARGET})

set(MAIN_SRCS
    include/blueprintlibrary.hpp
    include/status.hpp
    include/quests.hpp
    src/blueprintlibrary.cpp
    src/dllmain.cpp
    src/quests.cpp
)

add_library(${TARGET} SHARED ${MAIN_SRCS})
target_include_directories(${TARGET} PRIVATE include)
target_link_libraries(${TARGET} PUBLIC UE4SS)
