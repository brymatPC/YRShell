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
    main.c
)

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
    ${CMAKE_SOURCE_DIR}/examples/YRShell_STM32
)


# Disable no c support in cpp files
target_compile_options(${CMAKE_PROJECT_NAME} PRIVATE
    "$<$<COMPILE_LANGUAGE:CXX>:-Wno-non-c-typedef-for-linkage;>"
)

target_compile_definitions(yrshell PUBLIC
    # Add user defined symbols
    PLATFORM_STM32_VSCODE
)
#get_target_property(YRSHELL_INCLUDES stm32cubemx INCLUDE_DIRECTORIES)
target_include_directories(yrshell PRIVATE
    ${CMAKE_SOURCE_DIR}/examples/YRShell_STM32
)

# # Create YRShell static library
# # add_library(STM32_Drivers OBJECT)
# # target_sources(STM32_Drivers PRIVATE ${STM32_Drivers_Src})
# # target_link_libraries(STM32_Drivers PUBLIC stm32cubemx)

# # Add STM32CubeMX generated application sources to the project
# target_sources(${CMAKE_PROJECT_NAME} PRIVATE ${YRShell_Application_Src})

# # Link directories setup
# target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE ${YRShell_LINK_DIRS})

# # Add libraries to the project
# target_link_libraries(${CMAKE_PROJECT_NAME} ${YRShell_LINK_LIBS})

# Validate that STM32CubeMX code is compatible with C standard
if((CMAKE_C_STANDARD EQUAL 90) OR (CMAKE_C_STANDARD EQUAL 99))
    message(ERROR "Generated code requires C11 or higher")
endif()