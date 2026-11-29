cmake_minimum_required(VERSION 3.22.1)
project(legacy_engine LANGUAGES CXX)

add_library(legacy_engine SHARED
    native-lib.cpp
    ../../../../../Minecraft.World/Random.cpp
)

target_compile_features(legacy_engine PRIVATE cxx_std_17)
target_compile_definitions(legacy_engine PRIVATE ANDROID_PORT=1)
target_include_directories(legacy_engine PRIVATE
    ../../../../../Minecraft.World
    ../../../../platform
)

find_library(log-lib log)
target_link_libraries(legacy_engine PRIVATE ${log-lib})
