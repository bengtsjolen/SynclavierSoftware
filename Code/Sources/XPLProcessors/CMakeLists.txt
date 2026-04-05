cmake_minimum_required(VERSION 3.5)
project(XPLProcessor)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD 11)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(XPL_SOURCES
  pass1.cpp
  pass2.cpp
  pass3.cpp
  XPLCompiler.cpp
  sgen.cpp
  ../AbleRunTime/XPL.cpp
  ../AbleRunTime/CustomPrintf.cpp
  xpl_compiler_stubs.cpp
  PosixCaseFoldPath.cpp
  ../CF\ Wrapper\ Classes/SyncMutex.cpp
  )

if(APPLE)
  list(APPEND XPL_SOURCES ../CF\ Wrapper\ Classes/SynclavierFileReference.mm)
  list(APPEND XPL_SOURCES ../AbleRunTime/XPLRunTimeOSX.cpp)
else()
  list(APPEND XPL_SOURCES XPLCompilerRunTimePOSIX.cpp)
endif()

add_executable(xpl ${XPL_SOURCES})

target_include_directories(xpl
  PUBLIC ../../Includes/
  PUBLIC ../CF\ Wrapper\ Classes/
  PUBLIC ../AbleRunTime/
  PUBLIC ../../Includes/-XPL/
  PUBLIC ../../Includes/Able\ Interpreter/
  PUBLIC ../Soundfile\ Translator/
  )

if(UNIX AND NOT APPLE)
  target_compile_definitions(xpl PRIVATE _GNU_SOURCE)
endif()
