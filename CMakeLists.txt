cmake_minimum_required(VERSION 3.22)

project(yrshell)

# Enable CMake support for ASM and C languages
enable_language(CXX C ASM)

# YRShell Defines
set(YRShell_Defines 

)

# YRShell generated include paths
set(YRShell_Include_Dirs
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/utility
)

# YRShell generated application sources
set(YRShell_Application_Src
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

# Link directories setup
set(YRShell_LINK_DIRS

)
# Project static libraries
set(YRShell_LINK_LIBS 
    
)

# Interface library for includes and symbols
add_library(yrshell
    ${YRShell_Application_Src}
)
target_include_directories(yrshell PUBLIC ${YRShell_Include_Dirs})
target_compile_definitions(yrshell INTERFACE ${YRShell_Defines_Syms})

if(USE_STM32_INCLUDE)
    add_subdirectory(examples/YRShell_STM32)
endif()

# Validate that STM32CubeMX code is compatible with C standard
if((CMAKE_C_STANDARD EQUAL 90) OR (CMAKE_C_STANDARD EQUAL 99))
    message(ERROR "Generated code requires C11 or higher")
endif()
