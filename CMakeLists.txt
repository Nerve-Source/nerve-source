#######################################################################
#  COPYRIGHT (C) 2026 SAMUEL ZORMEISTER, ALL RIGHTS RESERVED.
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

# [samuelfzormeister] maybe rename all vars to NERVE_?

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

# Do our POSIX define here,
if (CMAKE_SYSTEM_NAME STREQUAL Darwin)
  include(cmake/platforms/darwin.cmake)
endif()

if (CMAKE_SYSTEM_NAME STREQUAL Linux)
  include(cmake/platforms/linux.cmake)
endif()

if (CMAKE_SYSTEM_NAME STREQUAL Windows)
  # [samuelfzormeister]: I'm not sure how VPC distinguishes the two.
  if (CMAKE_SYSTEM_PROCESSOR STREQUAL X86)
    message(ERROR, "my bad g")
  elseif (CMAKE_SYSTEM_PROCESSOR STREQUAL AMD64)
    include(cmake/platforms/win64.cmake)
  endif()
endif()

if (NERVE_ENABLE_SDL2)
  set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
  add_subdirectory(thirdparty/SDL2 EXCLUDE_FROM_ALL)

  install(TARGETS SDL2 DESTINATION bin/${NERVE_PLATFORM_NAME})
endif()

add_subdirectory(thirdparty/half)
add_subdirectory(thirdparty/compressonator)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules")

message("================================= PLATFORM CONFIGURATION =================================")
message("NERVE_PLATFORM_DARWIN           | ${NERVE_PLATFORM_DARWIN}")
message("NERVE_PLATFORM_POSIX            | ${NERVE_PLATFORM_POSIX}")
message("NERVE_PLATFORM_LINUX            | ${NERVE_PLATFORM_LINUX}")
message("NERVE_PLATFORM_WINDOWS          | ${NERVE_PLATFORM_WINDOWS}")
message("NERVE_PLATFORM_WIN32            | ${NERVE_PLATFORM_WIN32}")
message("================================= FEATURE CONFIGURATION  =================================")
message("NERVE_ENABLE_OPENGL             | ${NERVE_ENABLE_OPENGL}")
message("NERVE_ENABLE_SDL2               | ${NERVE_ENABLE_SDL2}")
message("==========================================================================================")


add_subdirectory(appframework)
add_subdirectory(bitmap)
add_subdirectory(blobulator)
add_subdirectory(choreoobjects)
add_subdirectory(datacache)
#add_subdirectory(datamodel)
add_subdirectory(dmxloader)
add_subdirectory(fgdlib)
add_subdirectory(filesystem)
add_subdirectory(interfaces)
add_subdirectory(launcher)
add_subdirectory(launcher_main)
add_subdirectory(particles)
add_subdirectory(raytrace)
add_subdirectory(scenefilecache)
add_subdirectory(materialsystem)
add_subdirectory(mathlib)
add_subdirectory(meshutils)
#add_subdirectory(movieobjects)
add_subdirectory(soundemittersystem)
add_subdirectory(studiorender)
add_subdirectory(tier0)
add_subdirectory(tier1)
add_subdirectory(tier2)
add_subdirectory(tier3)
add_subdirectory(togl)
add_subdirectory(utils)
add_subdirectory(vbsp2lib)
add_subdirectory(vgui2)
add_subdirectory(vguimatsurface)
add_subdirectory(videocfg)
add_subdirectory(vpklib)
add_subdirectory(vscript)
add_subdirectory(vstdlib)
add_subdirectory(vtf)

