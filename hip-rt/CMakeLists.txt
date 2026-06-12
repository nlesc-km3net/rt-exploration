cmake_minimum_required(VERSION 3.21)
project(hip-rt-exploration CXX)

find_package(HIP REQUIRED)

set(HIPRT_ROOT "" CACHE PATH "Path to HIPRT installation")

add_executable(example00 example00.cpp)

set_source_files_properties(example00.cpp PROPERTIES LANGUAGE HIP)

target_include_directories(example00 PRIVATE
    ${HIPRT_ROOT}/include
)

target_link_directories(example00 PRIVATE
    ${HIPRT_ROOT}/lib
)

target_link_libraries(example00 PRIVATE
    hip::host
    hiprt64
)
