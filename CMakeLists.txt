cmake_minimum_required(VERSION 3.22)
project(MonsterAdventure)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(MonsterAdventure main.cpp Monster.cpp Character.cpp GameEngine.cpp)