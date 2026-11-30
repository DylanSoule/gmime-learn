cmake_minimum_required(VERSION 3.20)

project(TestGMime)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Generate compile_commands.json for tools such as clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(PkgConfig REQUIRED)

pkg_check_modules(CURL REQUIRED IMPORTED_TARGET libcurl)
pkg_check_modules(GMIME REQUIRED IMPORTED_TARGET gmime-3.0)
pkg_check_modules(GOBJECT REQUIRED IMPORTED_TARGET gobject-2.0)

add_executable(gmime_test
    main.cpp
)

target_include_directories(gmime_test
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(gmime_test
    PRIVATE
        PkgConfig::CURL
        PkgConfig::GMIME
        PkgConfig::GOBJECT
)
