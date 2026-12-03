cmake_minimum_required(VERSION 3.31)
project(modelparse LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(dwhbll)

file(GLOB_RECURSE MODELPARSE_SOURCES CONFIGURE_DEPENDS "src/*.cpp")
if (MODELPARSE_SOURCES)
    add_library(modelparse STATIC ${MODELPARSE_SOURCES})
    target_include_directories(modelparse PUBLIC include)
    target_link_libraries(modelparse PUBLIC dwhbll)
else()
    add_library(modelparse INTERFACE)
    target_include_directories(modelparse INTERFACE include)
    target_link_libraries(modelparse INTERFACE dwhbll)
endif()

add_subdirectory(bin)
