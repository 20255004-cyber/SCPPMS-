cmake_minimum_required(VERSION 3.16)

project(SCPPMS LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
    "controllers/src/*.cpp"
    "models/src/*.cpp"
    "views/src/*.cpp"
    "libs/qrcode/*.cpp"
)

add_executable(SCPPMS
    main.cpp
    ${PROJECT_SOURCES}
    libs/sqlite/sqlite3.c
)

target_include_directories(SCPPMS PRIVATE
    controllers/include
    models/include
    views/include
    libs/sqlite
    libs/qrcode
)

if(UNIX AND NOT APPLE)
    target_link_libraries(SCPPMS PRIVATE pthread dl)
endif()
