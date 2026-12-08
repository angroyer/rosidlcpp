cmake_minimum_required(VERSION 3.12)
project(rosidlcpp_generator_paths)

find_package(rosidl_default_generators REQUIRED)

set(generators
  rosidlcpp_generator_c
  rosidlcpp_generator_cpp
  rosidlcpp_generator_py
  rosidlcpp_generator_rs
  rosidlcpp_generator_type_description
  rosidlcpp_typesupport_c
  rosidlcpp_typesupport_cpp
  rosidlcpp_typesupport_fastrtps_c
  rosidlcpp_typesupport_fastrtps_cpp
  rosidlcpp_typesupport_introspection_c
  rosidlcpp_typesupport_introspection_cpp)

foreach(generator IN LISTS generators)
  find_package(${generator} REQUIRED)
  if(generator STREQUAL "rosidlcpp_generator_rs" AND NOT rosidl_generator_rs_FOUND)
    continue()
  endif()
  if(NOT DEFINED ${generator}_BIN OR NOT EXISTS "${${generator}_BIN}")
    message(FATAL_ERROR "${generator} executable does not exist: ${${generator}_BIN}")
  endif()
endforeach()
