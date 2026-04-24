cmake_minimum_required(VERSION 3.22.1)
project("musicplaylist")

add_library(musicplaylist SHARED playlist_manager.cpp)

find_library(log-lib log)
target_link_libraries(musicplaylist ${log-lib})