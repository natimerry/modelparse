include("${CMAKE_CURRENT_LIST_DIR}/../dwhbll/cmake/MinGWRuntime.cmake")

file(GLOB MODELPARSE_BIN_SOURCES CONFIGURE_DEPENDS "*.cpp")
foreach (source IN LISTS MODELPARSE_BIN_SOURCES)
    cmake_path(GET source STEM LAST_ONLY target)
    add_executable(${target} "${source}")
    target_link_libraries(${target} PRIVATE modelparse)
    copy_mingw_runtime(${target})
endforeach()

add_subdirectory(modelcomparator)
