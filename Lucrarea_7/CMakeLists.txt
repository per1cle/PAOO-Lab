cmake_minimum_required(VERSION 3.10)
project(lab7_paoo)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(inc)

add_executable(${PROJECT_NAME}
               inc/Interfaces.hpp
               inc/SmartDevice.hpp
               inc/SmartLight.hpp
               inc/SmartThermostat.hpp
               src/SmartDevice.cpp
               src/SmartLight.cpp
               src/SmartThermostat.cpp
               src/main.cpp)