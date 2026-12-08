cmake_minimum_required(VERSION 3.20)
project(rtps_fixture)

find_package(ament_cmake REQUIRED)
find_package(rosidl_default_generators REQUIRED)
rosidl_generate_interfaces(${PROJECT_NAME} "msg/Sample.msg")
ament_package()
