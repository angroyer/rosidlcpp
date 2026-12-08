file(MAKE_DIRECTORY "${BUILD_DIR}")
execute_process(
  COMMAND "${CMAKE_COMMAND}" -G "${GENERATOR}"
    -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF
    "-DCMAKE_DISABLE_PRECOMPILE_HEADERS=${DISABLE_PCH}"
    "${FIXTURE_DIR}"
  WORKING_DIRECTORY "${BUILD_DIR}"
  RESULT_VARIABLE result)
if(NOT result STREQUAL "0")
  message(FATAL_ERROR "Fast RTPS fixture configuration failed: ${result}")
endif()

foreach(language c cpp)
  execute_process(
    COMMAND "${CMAKE_COMMAND}" --build "${BUILD_DIR}" --config Release
      --target "rtps_fixture__rosidl_typesupport_fastrtps_${language}"
      --parallel 2
    RESULT_VARIABLE result)
  if(NOT result STREQUAL "0")
    message(FATAL_ERROR "Fast RTPS ${language} fixture build failed: ${result}")
  endif()
endforeach()
