cmake_minimum_required(VERSION 3.20)
project(mathbin VERSION 0.1.0)



# build
add_library(mathbin INTERFACE)
add_library(mathbin::mathbin ALIAS mathbin)

target_include_directories(mathbin INTERFACE include)

target_compile_features(mathbin INTERFACE cxx_std_20)

# tests
option(MATHBIN_BUILD_TESTS "Build tests" ${PROJECT_IS_TOP_LEVEL})

if(MATHBIN_BUILD_TESTS)
    include(CTest)
    add_subdirectory(tests)
endif()
