# cmake/Sanitizers.cmake
include(CheckCXXCompilerFlag)

function(enable_sanitizers target)
  if(NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    message(STATUS "Sanitizers: unsupported compiler: ${CMAKE_CXX_COMPILER_ID}")
    return()
  endif()

  # Only enable in Debug-ish configs to avoid surprises
  if(NOT (CMAKE_BUILD_TYPE STREQUAL "Debug" OR CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo"))
    message(STATUS "Sanitizers: skipped for build type: ${CMAKE_BUILD_TYPE}")
    return()
  endif()

  set(SAN_FLAGS "-fsanitize=address,undefined")
  set(SAN_LINK_FLAGS "-fsanitize=address,undefined")

  # Some distros need this to avoid false positives
  # set(SAN_FLAGS "${SAN_FLAGS} -fno-omit-frame-pointer")
  # set(SAN_LINK_FLAGS "${SAN_LINK_FLAGS} -fno-omit-frame-pointer")

  target_compile_options(${target} PRIVATE ${SAN_FLAGS})
  target_link_options(${target} PRIVATE ${SAN_LINK_FLAGS})

  message(STATUS "Sanitizers enabled for target: ${target}")
endfunction()
