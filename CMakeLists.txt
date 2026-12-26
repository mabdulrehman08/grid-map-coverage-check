cmake_minimum_required(VERSION 3.20)
project(grid_map_coverage_check LANGUAGES CXX)

include(FetchContent)
FetchContent_Declare(grid_map
    GIT_REPOSITORY https://github.com/ANYbotics/grid_map.git
    GIT_TAG c4e64e8d703fc668f0d376a9dbf670f54af4889f
    SOURCE_SUBDIR unused
)
FetchContent_Declare(eigen
    GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git
    GIT_TAG 3147391d946bb4b6c68edd901f2add6ac1f31f8c
    SOURCE_SUBDIR unused
)
FetchContent_MakeAvailable(grid_map eigen)

set(core "${grid_map_SOURCE_DIR}/grid_map_core")
file(GLOB_RECURSE core_sources "${core}/src/*.cpp")
list(FILTER core_sources EXCLUDE REGEX "/(SlidingWindowIterator|SpiralIterator)[.]cpp$")
add_executable(coverage_check main.cpp ${core_sources})
target_compile_features(coverage_check PRIVATE cxx_std_17)
target_compile_definitions(coverage_check PRIVATE _USE_MATH_DEFINES)
target_include_directories(coverage_check PRIVATE
    "${core}/include" "${eigen_SOURCE_DIR}"
)

enable_testing()
add_test(NAME rolling_grid_coverage COMMAND coverage_check)

