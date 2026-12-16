cmake_minimum_required(VERSION 4.5)
project(password_generator)

set(CMAKE_CXX_STANDARD 20)

find_package(OpenSSL REQUIRED)

add_executable(password_generator src/main.cpp)

target_link_libraries(password_generator PRIVATE OpenSSL::Crypto)

if(MINGW)
    target_link_options(password_generator PRIVATE
            -static
            -static-libgcc
            -static-libstdc++
    )
endif()