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

include(../cmake/modules/NerveTargetDefaults.cmake)

if (NERVE_ENABLE_SDL2)
  set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
  add_subdirectory(SDL2 EXCLUDE_FROM_ALL)

  install(TARGETS SDL2 DESTINATION bin/${NERVE_PLATFORM_NAME})
else()
  set(NERVE_ENABLE_SDL2 OFF)
endif()

# we have to do this or else we build unnecessary bullshit
set(OPTION_ENABLE_ALL_APPS OFF CACHE BOOL "" FORCE)
set(OPTION_BUILD_APPS_CMP_CLI OFF CACHE BOOL "" FORCE)
set(OPTION_BUILD_GUI OFF CACHE BOOL "" FORCE)
set(OPTION_BUILD_APPS_CMP_GUI OFF CACHE BOOL "" FORCE)
set(OPTION_BUILD_CMP_SDK ON CACHE BOOL "" FORCE)
set(OPTION_BUILD_BROTLIG OFF CACHE BOOL "" FORCE)
set(OPTION_BUILD_KTX2 OFF CACHE BOOL "" FORCE)
set(OPTION_CMP_DIRECTX OFF CACHE BOOL "" FORCE)
add_subdirectory(compressonator EXCLUDE_FROM_ALL)
# ^ bastard of a submodule overrides configs
set(CMAKE_CONFIGURATION_TYPES "Debug;Release;RelWithDebInfo" CACHE STRING "Supported configuration options" FORCE)

#
# GNU-style COMPILER WORKAROUND: we have to manually inject these so GCC doesn't yell at us. 
#
# Observed on: 
#   gcc version 16.2.1 20261029 (Red Hat 16.2.1-3) (GCC)
#   clang version 22.1.3 (https://github.com/llvm/llvm-project e9846648fd6183ee6d8cbdb4502213fcf902a211)
#
if (NERVE_PLATFORM_LINUX OR NERVE_PLATFORM_DARWIN OR (NERVE_PLATFORM_WINDOWS AND CMAKE_CXX_COMPILER_ID STREQUAL Clang))
  target_compile_options(CMP_Core_AVX512 PRIVATE -mavx512f)
  target_compile_options(CMP_Core_AVX PRIVATE -mavx)
  target_compile_options(CMP_Core_SSE PRIVATE -msse4.1)

  if (CMAKE_CXX_COMPILER_ID STREQUAL GNU)
    # It will use Knights Landing if we don't override it with Skylake AVX512 here.
    target_compile_options(CMP_Core_AVX512 PRIVATE -march=skylake-avx512)
  endif()
endif()

# This fucking library vomits errors under clang-cl. I wouldn't be too concerned, but it's... rather annoying.
if (CMAKE_CXX_COMPILER_ID STREQUAL Clang)
  # C:\SWE\nerve-source\thirdparty\compressonator\cmp_compressonatorlib\bc6h\codec_bc6h.cpp(371,13): error: cannot use 'try' with exceptions disabled

  target_compile_options(CMP_Compressonator PRIVATE
    -Wno-implicit-const-int-float-conversion  # This is done quite frequently, so I doubt it's a bug.
    -Wno-overloaded-virtual                   # eughhhh
    -Wno-unused-function
    -Wno-ignored-qualifiers
    -Wno-switch
    -Wno-char-subscripts
    -Wno-unused-value
    -Wno-deprecated-copy-with-user-provided-copy

    -msse4.1
  )

  target_compile_options(CMP_Core PRIVATE
    -Wno-implicit-const-int-float-conversion  # This is done quite frequently, so I doubt it's a bug.
    -Wno-overloaded-virtual                   # eughhhh
    -Wno-unused-function
    -Wno-ignored-qualifiers
    -Wno-switch
    -Wno-char-subscripts
    -Wno-unused-value
  
    -msse4.1
  )
endif()

if (NERVE_PLATFORM_WINDOWS)
  nerve_platform_defaults(CMP_Compressonator)
  nerve_platform_defaults(CMP_Framework)
  nerve_platform_defaults(CMP_Core)
  nerve_platform_defaults(CMP_Core_AVX512)
  nerve_platform_defaults(CMP_Core_AVX)
  nerve_platform_defaults(CMP_Core_SSE)
endif()

add_subdirectory(zlib EXCLUDE_FROM_ALL)
add_subdirectory(protobuf EXCLUDE_FROM_ALL)
add_subdirectory(box3d EXCLUDE_FROM_ALL)
add_subdirectory(libbinkdec EXCLUDE_FROM_ALL)
#add_subdirectory(SDL_mixer EXCLUDE_FROM_ALL)
