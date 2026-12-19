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

set(NERVE_PLATFORM_DARWIN YES)
set(NERVE_PLATFORM_LINUX NO)

set(NERVE_ENABLE_OPENGL YES)

# Portal 2 seems to do this?
set(CMAKE_MACOSX_RPATH OFF)
set(CMAKE_INSTALL_NAME_DIR "@loader_path")
set(CMAKE_BUILD_WITH_INSTALL_NAME_DIR ON)

if (CMAKE_OSX_ARCHITECTURES)
    set(NERVE_TARGET_ARCH ${CMAKE_OSX_ARCHITECTURES})
else()
    set(NERVE_TARGET_ARCH ${CMAKE_HOST_SYSTEM_PROCESSOR})
endif()

#
# [samuelfzormeister]: Some targets use non-specific names for their binaries, such as _osx rather than
#                      specifc architecture targets. This might be a problem.
#
#                      This also raises another problem- if we target more than one platform, say,
#                      OSX arm64 and OSX x86_64 at once through CMAKE_OSX_ARCHITECTURES- how do we handle that?
#
#                      Ideally, this would be an easy to solve problem, but it's not.
#
#                      Handling universal binaries would require a complete rebuild of the build system.
#
if (CMAKE_SIZEOF_VOID_P EQUAL 8)
    if (NERVE_TARGET_ARCH STREQUAL arm64)
        set(NERVE_PLATFORM_NAME osxarm64)
    else()
        set(NERVE_PLATFORM_NAME osx64)
    endif()
else()
    if (NERVE_TARGET_ARCH STREQUAL armv7)
        set(NERVE_PLATFORM_NAME osxarm32)
    else()
        set(NERVE_PLATFORM_NAME osx32)
    endif()
endif()

enable_language(OBJC)
enable_language(OBJCXX)

function(nerve_platform_defaults target)
    # Set our primary POSIX underlying defaults.
    nerve_posix_defaults(${target})

    target_compile_definitions(${target} PRIVATE
        OSX
        _OSX
        _DARWIN_UNLIMITED_SELECT
        FD_SETSIZE=10240
        _DLL_EXT=".dylib"
    )

    if(APPLE AND NOT CMAKE_OSX_SYSROOT)
        execute_process(
            COMMAND xcrun --show-sdk-path
            OUTPUT_VARIABLE NERVE_SDK_SYSROOT
            OUTPUT_STRIP_TRAILING_WHITESPACE
        )
    else()
        set(NERVE_SDK_SYSROOT ${CMAKE_OSX_SYSROOT})
    endif()

    # HACK: Include /usr/include/malloc on Darwin to satisfy tier0...
    target_include_directories(${target} PRIVATE ${NERVE_SDK_SYSROOT}/usr/include/malloc)
endfunction()
