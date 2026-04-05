cmake_minimum_required(VERSION 3.18)
project(AbleDiskTool)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD 11)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

set(ABLEDISKTOOL_SOURCES
  AbleDiskTool.cpp
  AbleDiskEngine.h
  AbleDiskApPopUps.h
  AbleDiskApMenus.h
  AbleDiskAp.r
  AbleDiskEngine.cpp
  ../AbleRunTime/XPL.cpp
  ../AbleRunTime/CustomPrintf.cpp
  ../CF\ Wrapper\ Classes/SyncMutex.cpp
  )

if(APPLE)
  list(APPEND ABLEDISKTOOL_SOURCES ../CF\ Wrapper\ Classes/SynclavierFileReference.mm)
  list(APPEND ABLEDISKTOOL_SOURCES ../AbleRunTime/XPLRunTimeOSX.cpp)
else()
  list(APPEND ABLEDISKTOOL_SOURCES
    ../CF\ Wrapper\ Classes/SynclavierFileReferencePosix.cpp
    ../CF\ Wrapper\ Classes/CSynclavierMutableArray.cpp
    ../CF\ Wrapper\ Classes/SyncStackBuffer.cpp
    ../XPLProcessors/PosixCaseFoldPath.cpp
    ../XPLProcessors/XPLCompilerRunTimePOSIX.cpp
    ../AbleRunTime/ScsiChip.cpp
    ../AbleRunTime/MacFileSim.cpp
    ../AbleRunTime/SCSILib.cpp
    ../AbleRunTime/AbleCatRtns.cpp
    ../AbleRunTime/Messages.cpp
    ../AbleRunTime/Utility.cpp
    )
endif()

add_executable(AbleDiskTool ${ABLEDISKTOOL_SOURCES})

set_property(SOURCE "${CMAKE_CURRENT_SOURCE_DIR}/../XPLProcessors/XPLCompilerRunTimePOSIX.cpp"
  TARGET AbleDiskTool
  PROPERTY COMPILE_DEFINITIONS XPL_POSIX_DISK_IO=1)

target_include_directories(AbleDiskTool
  PUBLIC ../../Includes/
  PUBLIC ../CF\ Wrapper\ Classes/
  PUBLIC ../AbleRunTime/
  PUBLIC ../XPLProcessors/
  PUBLIC ../../Includes/-XPL/
  PUBLIC ../../Includes/SYNLITS/
  PUBLIC ../../Includes/Able\ Interpreter/
  )

if(APPLE)
  target_include_directories(AbleDiskTool PUBLIC ../Soundfile\ Translator/)
  target_include_directories(AbleDiskTool PUBLIC ../PCI-1\ Kernel\ Interface/)
endif()

if(UNIX AND NOT APPLE)
  target_compile_definitions(AbleDiskTool PRIVATE _GNU_SOURCE)
endif()

if(UNIX AND NOT APPLE)
  target_link_libraries(AbleDiskTool PRIVATE pthread)
endif()
