cmake_minimum_required(VERSION 3.20)

project(proxy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(proxy
    src/main.cpp
    src/ProxyServer.cpp
    src/Connection.cpp
    src/Socket.cpp
    src/io.cpp
    src/Net.cpp
    src/Buffer.cpp
    )

target_include_directories(proxy PRIVATE src)


# cmake_minimum_required(VERSION 3.20)
# project(tcp_proxy LANGUAGES CXX)

# set(CMAKE_CXX_STANDARD 17)
# set(CMAKE_CXX_STANDARD_REQUIRED ON)
# set(CMAKE_CXX_EXTENSIONS OFF)

# # Default build type
# if(NOT CMAKE_BUILD_TYPE)
#   set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
# endif()

# # Export compile commands for clangd
# set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# # Options
# option(ENABLE_WARNINGS "Enable extra warnings" ON)
# option(ENABLE_SANITIZERS "Enable ASan/UBSan (Debug/RelWithDebInfo)" ON)
# option(ENABLE_TIDY "Enable clang-tidy if available" OFF)

# # ---- Warnings ----
# if(ENABLE_WARNINGS)
#   add_library(project_warnings INTERFACE)
#   target_compile_options(project_warnings INTERFACE
#     -Wall -Wextra -Wpedantic
#     -Wshadow -Wconversion -Wsign-conversion
#     -Wformat=2 -Wundef
#     -Wnon-virtual-dtor
#     -Wold-style-cast
#     -Woverloaded-virtual
#     -Wnull-dereference
#     -Wdouble-promotion
#   )
# endif()

# # ---- Sanitizers ----
# if(ENABLE_SANITIZERS)
#   include(cmake/Sanitizers.cmake)
# endif()

# # ---- clang-tidy ----
# if(ENABLE_TIDY)
#   find_program(CLANG_TIDY_EXE NAMES clang-tidy)
#   if(CLANG_TIDY_EXE)
#     set(CMAKE_CXX_CLANG_TIDY
#       ${CLANG_TIDY_EXE};
#       -checks=*, -clang-analyzer-alpha*, -fuchsia*, -llvm-header-guard
#       ;-warnings-as-errors=*
#     )
#   endif()
# endif()

# # ---- Target ----
# add_executable(proxy
#   src/main.cpp
#   src/proxy_server.cpp
#   src/connection.cpp
#   src/socket.cpp
#   src/buffer.cpp
# )

# target_include_directories(proxy PRIVATE src)

# if(ENABLE_WARNINGS)
#   target_link_libraries(proxy PRIVATE project_warnings)
# endif()

# # Needed on Linux for some features; keep it explicit
# target_link_libraries(proxy PRIVATE pthread)

# # Apply sanitizers to this target (if enabled & supported)
# if(ENABLE_SANITIZERS)
#   enable_sanitizers(proxy)
# endif()
