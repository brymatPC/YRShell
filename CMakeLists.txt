cmake_minimum_required(VERSION 3.22)

project(yrshell)

# Enable CMake support for ASM and C languages
enable_language(CXX C ASM)

# Interface library for includes and symbols
add_library(yrshell
    ${CMAKE_CURRENT_SOURCE_DIR}/YRShell.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utility/YRShellInterpreter.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utility/DebugLog.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utility/Dictionary.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utility/HardwareSpecific.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utility/HiResTimer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utility/IntervalTimer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utility/Sliceable.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utility/BufferedSerial.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utility/MultiplexerQ.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utility/print.c
)
target_include_directories(yrshell PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/utility
)
target_compile_definitions(yrshell INTERFACE 

)

# For building local examples
if(USE_STM32_INCLUDE)
    add_subdirectory(examples/YRShell_STM32)
endif()
