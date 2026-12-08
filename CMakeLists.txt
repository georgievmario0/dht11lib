# CMakeList.txt : CMake project for dht11lib, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.10)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("dht11lib")

# Build the library and a runnable program.
add_library (dht11lib_library "src/dht11lib.cpp" "include/dht11lib.h" "include/dht11pin.h")
target_include_directories (dht11lib_library PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features (dht11lib_library PUBLIC cxx_std_20)

add_executable (dht11lib "tests/main.cpp" "include/dht11pin.h")
target_link_libraries (dht11lib PRIVATE dht11lib_library)

# TODO: Add tests and install targets if needed.
