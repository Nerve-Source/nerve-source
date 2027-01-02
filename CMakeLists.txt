#######################################################################
#  COPYRIGHT (C) 2026-2027 SAMUEL ZORMEISTER, ALL RIGHTS RESERVED.
#
#  Redistribution and use in source and binary forms, with or without modification, 
#  are permitted provided that the following conditions are met:
#
#  1. Redistributions of source code must retain the above copyright notice, this list of conditions and the following disclaimer.
#
#  2. Redistributions in binary form must reproduce the above copyright notice, this list of conditions and 
#     the following disclaimer in the documentation and/or other materials provided with the distribution.
#
#  3. Neither the name of the copyright holder nor the names of its contributors may be used to 
#     endorse or promote products derived from this software without specific prior written permission.
#
#  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS “AS IS” AND ANY EXPRESS OR IMPLIED WARRANTIES,
#  INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
#  IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
#  (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
#  HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
#  ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
#######################################################################

cmake_minimum_required(VERSION 3.25)
project(nerve-source LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_EXTENSIONS OFF)

set(NERVE_SRCROOT ${CMAKE_CURRENT_SOURCE_DIR})

# Some libraries have public code while others do not
# We can configure this here so we can make includes on a per-library basis.
set(NERVE_PUBLICROOT ${CMAKE_CURRENT_SOURCE_DIR}/public)

if (NOT NERVE_ENABLE_PROJECTS)
  set(NERVE_ENABLE_PROJECTS game)
endif()

if (NOT NERVE_ENABLE_GAMES)
  set(NERVE_ENABLE_GAMES portal2)
endif()

option(NERVE_NO_STEAM OFF)
option(NERVE_NOFPO OFF)

if (CMAKE_SYSTEM_NAME STREQUAL Darwin)
  include(cmake/platforms/darwin.cmake)
endif()

if (CMAKE_SYSTEM_NAME STREQUAL Linux)
  include(cmake/platforms/linux.cmake)
endif()

if (CMAKE_SYSTEM_NAME STREQUAL Windows)
  #
  # !!! DO NOT CHANGE THE ORDER !!!
  #
  # CMake sets CMAKE_GENERATOR_PLATFORM when the -A argument is used, which is what we do for win32.
  # The change in architecture is not reflected in CMAKE_SYSTEM_PROCESSOR for whatever reason.
  #
  if (CMAKE_GENERATOR_PLATFORM)
    message(STATUS "Using CMAKE_GENERATOR_PLATFORM to determine Windows platform.")
    if (CMAKE_GENERATOR_PLATFORM STREQUAL Win32)
      include(cmake/platforms/win32.cmake)
    elseif(CMAKE_GENERATOR_PLATFORM STREQUAL x64)
      include(cmake/platforms/win64.cmake)
    endif()
  elseif(CMAKE_SYSTEM_PROCESSOR)
    message(STATUS "Using CMAKE_SYSTEM_PROCESSOR to determine Windows platform.")
    if (CMAKE_SYSTEM_PROCESSOR STREQUAL x86)
      include(cmake/platforms/win32.cmake)
    elseif(CMAKE_SYSTEM_PROCESSOR STREQUAL AMD64)
      include(cmake/platforms/win64.cmake)
    endif()
  endif()
endif()

if (NOT NERVE_ENABLE_DIRECTX10)
  set(NERVE_ENABLE_DIRECTX10 NO)
endif()

if (NOT NERVE_ENABLE_OPENGL)
  set(NERVE_ENABLE_OPENGL NO)
endif()

if (NOT NERVE_ENABLE_SDL2)
  set(NERVE_ENABLE_SDL2 NO)
endif()

# [samuelfzormeister]: Enables Parallax Corrected Cubemaps in vBSP and Source maps.
option(NERVE_ENABLE_PARALLAX_CUBEMAPS OFF)

# get this out of the way
add_subdirectory(thirdparty)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules")

message("================================= PLATFORM CONFIGURATION =================================")
message("NERVE_PLATFORM_DARWIN           | ${NERVE_PLATFORM_DARWIN}")
message("NERVE_PLATFORM_POSIX            | ${NERVE_PLATFORM_POSIX}")
message("NERVE_PLATFORM_LINUX            | ${NERVE_PLATFORM_LINUX}")
message("NERVE_PLATFORM_WINDOWS          | ${NERVE_PLATFORM_WINDOWS}")
message("NERVE_PLATFORM_WIN32            | ${NERVE_PLATFORM_WIN32}")
message("NERVE_PLATFORM_WIN64            | ${NERVE_PLATFORM_WIN64}")
message("================================= FEATURE CONFIGURATION  =================================")
message("NERVE_ENABLE_OPENGL             | ${NERVE_ENABLE_OPENGL}")
message("NERVE_ENABLE_SDL2               | ${NERVE_ENABLE_SDL2}")
message("NERVE_ENABLE_DIRECTX10          | ${NERVE_ENABLE_DIRECTX10}")
message("==========================================================================================")

add_subdirectory(appframework EXCLUDE_FROM_ALL)
add_subdirectory(avi EXCLUDE_FROM_ALL)
add_subdirectory(bitmap EXCLUDE_FROM_ALL)
add_subdirectory(blobulator EXCLUDE_FROM_ALL)
add_subdirectory(bonesetup EXCLUDE_FROM_ALL)
add_subdirectory(bphysics EXCLUDE_FROM_ALL)
add_subdirectory(choreoobjects EXCLUDE_FROM_ALL)
add_subdirectory(datacache EXCLUDE_FROM_ALL)
add_subdirectory(datamodel EXCLUDE_FROM_ALL)
add_subdirectory(dmserializers EXCLUDE_FROM_ALL)
add_subdirectory(dmxloader EXCLUDE_FROM_ALL)
add_subdirectory(engine EXCLUDE_FROM_ALL)
add_subdirectory(fgdlib EXCLUDE_FROM_ALL)
add_subdirectory(filesystem EXCLUDE_FROM_ALL)
add_subdirectory(fow EXCLUDE_FROM_ALL)
add_subdirectory(game EXCLUDE_FROM_ALL)
add_subdirectory(gcsdk EXCLUDE_FROM_ALL)
add_subdirectory(hammer EXCLUDE_FROM_ALL)
add_subdirectory(hammer_launcher EXCLUDE_FROM_ALL)
add_subdirectory(inputsystem EXCLUDE_FROM_ALL)
add_subdirectory(interfaces EXCLUDE_FROM_ALL)
add_subdirectory(launcher EXCLUDE_FROM_ALL)
add_subdirectory(launcher_main EXCLUDE_FROM_ALL)
add_subdirectory(localize EXCLUDE_FROM_ALL)
add_subdirectory(particles EXCLUDE_FROM_ALL)
add_subdirectory(puzzlemaker EXCLUDE_FROM_ALL)
add_subdirectory(raytrace EXCLUDE_FROM_ALL)
add_subdirectory(resourcefile EXCLUDE_FROM_ALL)
add_subdirectory(scenefilecache EXCLUDE_FROM_ALL)
add_subdirectory(matchmaking EXCLUDE_FROM_ALL)
add_subdirectory(materialsystem EXCLUDE_FROM_ALL)
add_subdirectory(mathlib EXCLUDE_FROM_ALL)
add_subdirectory(meshutils EXCLUDE_FROM_ALL)
add_subdirectory(movieobjects EXCLUDE_FROM_ALL)
add_subdirectory(soundemittersystem EXCLUDE_FROM_ALL)
add_subdirectory(studiorender EXCLUDE_FROM_ALL)
add_subdirectory(tier0 EXCLUDE_FROM_ALL)
add_subdirectory(tier1 EXCLUDE_FROM_ALL)
add_subdirectory(tier2 EXCLUDE_FROM_ALL)
add_subdirectory(tier3 EXCLUDE_FROM_ALL)
add_subdirectory(tools EXCLUDE_FROM_ALL)
add_subdirectory(togl EXCLUDE_FROM_ALL)
add_subdirectory(utils EXCLUDE_FROM_ALL)
add_subdirectory(vbsp2lib EXCLUDE_FROM_ALL)
add_subdirectory(vgui2 EXCLUDE_FROM_ALL)
add_subdirectory(vguimatsurface EXCLUDE_FROM_ALL)
add_subdirectory(video EXCLUDE_FROM_ALL)
add_subdirectory(videocfg EXCLUDE_FROM_ALL)
#add_subdirectory(videosystem EXCLUDE_FROM_ALL)
add_subdirectory(vpklib EXCLUDE_FROM_ALL)
add_subdirectory(vscript EXCLUDE_FROM_ALL)
add_subdirectory(vstdlib EXCLUDE_FROM_ALL)
add_subdirectory(vtf EXCLUDE_FROM_ALL)

foreach(project IN LISTS NERVE_ENABLE_PROJECTS)
  include(cmake/projects/${project}.cmake)
endforeach()

