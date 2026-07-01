cmake_minimum_required(VERSION 3.10)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

project(search_engine)

set(CMAKE_CXX_STANDARD 17)
set(JSON_BuildTests OFF CACHE INTERNAL "")
add_subdirectory(nlohmann_json)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/609281088cfefc76f9d0ce82e1ff6c30cc3591e5.zip
)
set(gtest_disable_pthreads ON)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

include_directories(${gtest_SOURCE_DIR}/include ${gtest_SOURCE_DIR})

enable_testing()

# Основное приложение
add_executable(search_app
        src/main.cpp
        src/ConverterJSON.cpp
        include/ConverterJSON.h
        include/InvertedIndex.h
        src/InvertedIndex.cpp
        include/SearchServer.h
        src/SearchServer.cpp
)
target_link_libraries(search_app PRIVATE nlohmann_json::nlohmann_json)

# Тестовый бинарник
add_executable(run_tests
        tests/sample_test.cpp
        tests/SearchServer_test.cpp
        tests/InvertedIndex_test.cpp
        src/ConverterJSON.cpp
        include/ConverterJSON.h
        include/InvertedIndex.h
        src/InvertedIndex.cpp
        include/SearchServer.h
        src/SearchServer.cpp
)
target_link_libraries(run_tests PRIVATE nlohmann_json::nlohmann_json gtest_main)

include(GoogleTest)
gtest_discover_tests(run_tests)
