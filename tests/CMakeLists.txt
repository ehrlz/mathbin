include(FetchContent)

FetchContent_Declare(
	catch2
	GIT_REPOSITORY https://github.com/catchorg/Catch2.git
	GIT_TAG v3.15.2
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(catch2)


add_executable(
	tests
    root_finding/test_newton_raphson.cpp
)

target_link_libraries(tests PRIVATE
    Catch2::Catch2WithMain
    mathbin::mathbin
)

# options
target_compile_features(tests PRIVATE cxx_std_20)
target_compile_options(tests PRIVATE
    $<$<CXX_COMPILER_ID:Clang,GNU>:-Wall -Wextra -Wpedantic>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)

option(ENABLE_SANITIZERS "Enable ASan/UBSan" OFF)
if(ENABLE_SANITIZERS)
    target_compile_options(tests PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer -g -O1)
    target_link_options(tests PRIVATE -fsanitize=address,undefined)
endif()


option(ENABLE_COVERAGE "Enable coverage" OFF)
if(ENABLE_COVERAGE)
    target_compile_options(tests PRIVATE --coverage)
    target_link_options(tests PRIVATE --coverage)
endif()


include(Catch)
catch_discover_tests(tests)

