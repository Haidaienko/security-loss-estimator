cmake_minimum_required(VERSION 3.16)
project(SecurityLossEstimator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Статична бібліотека security
add_library(security STATIC
    src/loss_calculator.cpp
)

target_include_directories(security
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(security PRIVATE /W4)
else()
    target_compile_options(security PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Консольний застосунок
add_executable(security_app
    app/main.cpp
)

target_link_libraries(security_app
    PRIVATE
        security
)

if(MSVC)
    target_compile_options(security_app PRIVATE /W4)
else()
    target_compile_options(security_app PRIVATE -Wall -Wextra -Wpedantic)
endif()
