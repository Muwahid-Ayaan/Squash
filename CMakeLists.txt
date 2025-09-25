cmake_minimum_required(VERSION 3.10)

project(QtTestApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets Core Gui)
include_directories(include)
file(GLOB SOURCE src/*.cpp)
add_executable(QtTestApp
    main.cpp     ${SOURCE}

)

target_link_libraries(QtTestApp
    Qt5::Widgets
    Qt5::Core
    Qt5::Gui
    pthread
)
