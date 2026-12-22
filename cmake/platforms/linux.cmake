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

include(${CMAKE_CURRENT_LIST_DIR}/posix.cmake)

set(NERVE_ENABLE_OPENGL YES)

set(NERVE_PLATFORM_LINUX YES)
set(NERVE_PLATFORM_DARWIN NO)

if (NERVE_ENABLE_OPENGL)
  set(NERVE_ENABLE_SDL2 YES)
endif()

if (CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(NERVE_PLATFORM_NAME linux64)
    set(NERVE_STEAMWORKS_LIBRARY ${NERVE_SRCROOT}/thirdparty/steamworks/lib/linux64/libsteam_api.so)
else()
    set(NERVE_PLATFORM_NAME linux32)
    set(NERVE_STEAMWORKS_LIBRARY ${NERVE_SRCROOT}/thirdparty/steamworks/lib/linux32/libsteam_api.so)
endif()

find_package(Freetype)
find_package(Fontconfig)

add_compile_options(-fPIC)

function(nerve_platform_defaults target)
    get_target_property(type ${target} TYPE)

    # Set our primary POSIX underlying defaults.
    nerve_posix_defaults(${target})

    target_compile_definitions(${target} PRIVATE
        LINUX
        _LINUX
        _DLL_EXT=".so"
    )

    # Assume we want to target Nehalem and newer. We're not in 2004 anymore.
    target_compile_options(${target} PRIVATE -march=x86-64-v2)

    if (type STREQUAL "STATIC_LIBRARY")
        target_compile_options(${target} PRIVATE -fPIC)
    endif()
endfunction()
