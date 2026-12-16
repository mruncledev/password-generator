cmake_minimum_required(VERSION 4.5)
project(password_generator)

set(CMAKE_CXX_STANDARD 20)

add_executable(password_generator src/main.cpp)

if(MINGW)
    target_link_options(password_generator PRIVATE
            -static
            -static-libgcc
            -static-libstdc++
    )
endif()