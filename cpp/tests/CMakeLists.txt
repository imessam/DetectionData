cmake_minimum_required(VERSION 3.15...3.31)

find_package(GTest QUIET)
if(NOT GTest_FOUND)
  include(FetchContent)
  FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
  )
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(googletest)
endif()

include(GoogleTest)

add_executable(test_detection_data test_detection_data.cpp)
target_compile_features(test_detection_data PRIVATE cxx_std_20)
target_link_libraries(test_detection_data PRIVATE detection_data::detection_data GTest::gtest_main)

find_package(OpenCV QUIET)
if(OpenCV_FOUND)
  target_compile_definitions(test_detection_data PRIVATE HAVE_OPENCV=1)
  target_include_directories(test_detection_data PRIVATE ${OpenCV_INCLUDE_DIRS})
  target_link_libraries(test_detection_data PRIVATE ${OpenCV_LIBS})
endif()

gtest_discover_tests(test_detection_data)
