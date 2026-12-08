cmake_minimum_required(VERSION 3.12)
project(rosidlcpp NONE)
find_package(ament_cmake REQUIRED)

if(BUILD_TESTING)
  file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/test/generator_paths")
  add_test(NAME rosidlcpp_generator_paths
    COMMAND ${CMAKE_COMMAND}
      -G "${CMAKE_GENERATOR}"
      "${CMAKE_CURRENT_SOURCE_DIR}/test/generator_paths")
  set_tests_properties(rosidlcpp_generator_paths PROPERTIES
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/test/generator_paths")
  foreach(disable_pch OFF ON)
    add_test(NAME rosidlcpp_fastrtps_headers_${disable_pch}
      COMMAND ${CMAKE_COMMAND}
        "-DGENERATOR=${CMAKE_GENERATOR}"
        "-DFIXTURE_DIR=${CMAKE_CURRENT_SOURCE_DIR}/test/fastrtps_headers"
        "-DBUILD_DIR=${CMAKE_CURRENT_BINARY_DIR}/test/rtps_${disable_pch}"
        "-DDISABLE_PCH=${disable_pch}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/test/fastrtps_headers/run.cmake")
  endforeach()
endif()

ament_package()