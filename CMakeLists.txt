cmake_minimum_required(VERSION 3.15...3.31)

project(DetectionData VERSION 1.0.0
                      DESCRIPTION "OpenCV-free C++20 and Python detection data structures"
                      LANGUAGES CXX)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  message(STATUS "Setting build type to 'Release' as none was specified.")
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Choose the type of build." FORCE)
endif()

set(DETECTION_DATA_IS_STANDALONE TRUE)

option(ENABLE_TESTS "Enable C++ tests" OFF)

include(CTest)
include(CMakePackageConfigHelpers)

add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/cpp/src)

if(ENABLE_TESTS)
  add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/cpp/tests)
endif()

set(DETECTION_DATA_CMAKE_DIR lib/cmake/DetectionData)

install(EXPORT DetectionDataTargets
  NAMESPACE detection_data::
  DESTINATION ${DETECTION_DATA_CMAKE_DIR}
)

configure_package_config_file(
  ${CMAKE_CURRENT_LIST_DIR}/cpp/cmake/DetectionDataConfig.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/DetectionDataConfig.cmake
  INSTALL_DESTINATION ${DETECTION_DATA_CMAKE_DIR}
)

write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/DetectionDataConfigVersion.cmake
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion
)

install(FILES
  ${CMAKE_CURRENT_BINARY_DIR}/DetectionDataConfig.cmake
  ${CMAKE_CURRENT_BINARY_DIR}/DetectionDataConfigVersion.cmake
  DESTINATION ${DETECTION_DATA_CMAKE_DIR}
)
