# First test of the NULA DeepSleep ESP32-S3: prints chip info and checks the 8 MB PSRAM
cmake_minimum_required(VERSION 3.16)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(hello_psram)
