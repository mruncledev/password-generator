cmake_minimum_required(VERSION 3.20)
project(password_generator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(password_generator src/main.cpp)

if(MINGW)
    target_include_directories(password_generator PRIVATE "C:/msys64/ucrt64/include")
    target_link_libraries(password_generator PRIVATE
            "C:/msys64/ucrt64/lib/libcrypto.a"
            ws2_32
            crypt32
            bcrypt
            z
    )
    target_link_options(password_generator PRIVATE
            -static
            -static-libgcc
            -static-libstdc++
    )
else()
    find_package(OpenSSL REQUIRED)
    target_link_libraries(password_generator PRIVATE OpenSSL::Crypto)
endif()
