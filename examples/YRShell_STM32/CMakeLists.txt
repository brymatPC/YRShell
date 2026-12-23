cmake_minimum_required(VERSION 3.22)

if(STM32F4_BUILD)
    add_subdirectory(stm32f4)
elseif(STM32L0_BUILD)
    add_subdirectory(stm32l0)
endif()