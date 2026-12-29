cmake_minimum_required(VERSION 3.16)
project(XenoRealisticGamingEngine CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Engine core (C++). The Java editor/tools live in editor-java/ and talk
# to this core as a separate process first, JNI later. See docs/.
add_executable(xeno_engine_demo src/main.cpp)
target_include_directories(xeno_engine_demo PRIVATE include)
if(MSVC)
  target_compile_options(xeno_engine_demo PRIVATE /W4)
else()
  target_compile_options(xeno_engine_demo PRIVATE -Wall -Wextra -O2)
endif()
