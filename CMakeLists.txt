cmake_minimum_required(VERSION 3.22)

project(yrshell)

# Enable CMake support for ASM and C languages
enable_language(CXX C ASM)

# Interface library for includes and symbols
add_library(yrshell
    ${CMAKE_CURRENT_SOURCE_DIR}/src/YRShell.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/YRShellInterpreter.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/Dictionary.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utility/DebugLog.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utility/HardwareSpecific.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utility/HiResTimer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utility/IntervalTimer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utility/Sliceable.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utility/BufferedSerial.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utility/MultiplexerQ.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utility/print.c
)
target_include_directories(yrshell PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/compile
    ${CMAKE_CURRENT_SOURCE_DIR}/utility
)


#define GIT_COMMIT_HASH "a45e15a2f49c2e086a7c7c89d38a34ff96f8a150"
#define GIT_COMMIT_SHORT_HASH "[a45e15a]"

# Insert Git hashes
execute_process(
    COMMAND git log -1 --format=%H
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    OUTPUT_VARIABLE GIT_COMMIT_HASH
    OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_QUIET
)
execute_process(
    COMMAND git log -1 --format=%h
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    OUTPUT_VARIABLE GIT_COMMIT_SHORT_HASH
    OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_QUIET
)

if(NOT GIT_COMMIT_HASH)
    set(GIT_COMMIT_HASH "unknown")
endif()

if(NOT GIT_COMMIT_SHORT_HASH)
    set(GIT_COMMIT_SHORT_HASH "[0]")
endif()

target_compile_definitions(yrshell PRIVATE 
    GIT_COMMIT_HASH="${GIT_COMMIT_HASH}"
    GIT_COMMIT_SHORT_HASH="${GIT_COMMIT_SHORT_HASH}"
)


# For building local examples
if(USE_STM32_INCLUDE)
    add_subdirectory(examples/YRShell_STM32)
endif()
