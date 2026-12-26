cmake_minimum_required(VERSION 3.15...3.31)

get_filename_component(_dd_root "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)
include(${_dd_root}/cpp/cmake/common.cmake)

if(NOT TARGET detection_data)
  add_library(detection_data INTERFACE)
  add_library(detection_data::detection_data ALIAS detection_data)

  target_compile_features(detection_data INTERFACE cxx_std_23)

  target_include_directories(detection_data INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/../include>
    $<INSTALL_INTERFACE:include>
  )

  if(DETECTION_DATA_IS_STANDALONE)
    install(TARGETS detection_data
      EXPORT DetectionDataTargets
      INCLUDES DESTINATION include
    )
    install(DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/../include/
      DESTINATION include
    )
  endif()
endif()
