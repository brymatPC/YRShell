cmake_minimum_required(VERSION 3.22)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

set(CMAKE_PROJECT_NAME stm32_yrshell)

project(${CMAKE_PROJECT_NAME})

# Enable CMake support for ASM and C languages
enable_language(CXX C ASM)

add_executable(${CMAKE_PROJECT_NAME})

target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    ../src/main.cpp
)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
    ${CMAKE_SOURCE_DIR}/examples/YRShell_STM32/src
    ${CMAKE_SOURCE_DIR}/utility
)

target_compile_definitions(yrshell PUBLIC
    # Add user defined symbols
)
#get_target_property(YRSHELL_INCLUDES stm32cubemx INCLUDE_DIRECTORIES)
target_include_directories(yrshell PRIVATE
    ${CMAKE_SOURCE_DIR}/examples/YRShell_STM32/src
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

target_link_libraries(${CMAKE_PROJECT_NAME}
    yrshell
)

# Validate that STM32CubeMX code is compatible with C standard
if((CMAKE_C_STANDARD EQUAL 90) OR (CMAKE_C_STANDARD EQUAL 99))
    message(ERROR "Generated code requires C11 or higher")
endif()