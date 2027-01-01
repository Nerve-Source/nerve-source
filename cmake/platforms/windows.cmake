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

include(${CMAKE_CURRENT_LIST_DIR}/base.cmake)

set(NERVE_PLATFORM_POSIX NO)
set(NERVE_PLATFORM_DARWIN NO)
set(NERVE_PLATFORM_LINUX NO)

set(NERVE_PLATFORM_WINDOWS YES)

if (CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(NERVE_PLATFORM_NAME )
else()
    set(NERVE_PLATFORM_NAME win64)
endif()

#set(CMAKE_WIN32_EXECUTABLE ON)

enable_language(ASM_MASM)

message(CHECK_START "Locating Windows SDK root.")
cmake_host_system_information(RESULT NERVE_WINDOWS_SDK_ROOT QUERY
  WINDOWS_REGISTRY "HKLM/SOFTWARE/Microsoft/Windows Kits/Installed Roots"
  VALUE "KitsRoot10"
  VIEW BOTH
  ERROR_VARIABLE error)
if (error)
    message(CHECK_FAIL "Did not find Windows SDK root : ${error}")
else()
    cmake_path(CONVERT "${NERVE_WINDOWS_SDK_ROOT}"
        TO_CMAKE_PATH_LIST NERVE_WINDOWS_SDK_ROOT
        NORMALIZE)
    message(CHECK_PASS "Found Windows SDK root : ${NERVE_WINDOWS_SDK_ROOT}")
endif()

if (NOT CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION)
    if(DEFINED ENV{WindowsSDKVersion})
        string(REGEX REPLACE "\\\\$" "" NERVE_WINDOWS_SDK_VERSION "$ENV{WindowsSDKVersion}")
    endif()
else()
    set(NERVE_WINDOWS_SDK_VERSION ${CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION})
endif()

if (NOT CMAKE_VS_PLATFORM_TOOLSET_HOST_ARCHITECTURE)
    if (CMAKE_HOST_SYSTEM_PROCESSOR STREQUAL AMD64)
        set(NERVE_WINDOWS_SDK_HOST_ARCH x64)
    endif()
else()
    set(NERVE_WINDOWS_SDK_HOST_ARCH ${CMAKE_VS_PLATFORM_TOOLSET_HOST_ARCHITECTURE})
endif()

# WHY ARE THESE VARIABLES SO LARGE
set(NERVE_WINDOWS_SDK_BIN_ROOT 
    ${NERVE_WINDOWS_SDK_ROOT}bin/${NERVE_WINDOWS_SDK_VERSION}/${NERVE_WINDOWS_SDK_HOST_ARCH}
)

message(STATUS "Windows SDK tool root : ${NERVE_WINDOWS_SDK_BIN_ROOT}")

if (NERVE_DO_YOU_REALLY_WANT_TO_USE_OLD_SOFTWARE)
    file(TO_CMAKE_PATH "$ENV{DXSDK_DIR}" NERVE_DXSDK_ROOT)
    message(STATUS "Microsoft DirectX SDK root : ${NERVE_DXSDK_ROOT}")
endif()

set(NERVE_WINDOWS_TOOL_MC ${NERVE_WINDOWS_SDK_BIN_ROOT}/mc.exe)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

function(nerve_windows_defaults target)
    nerve_base_defaults(${target})

    target_compile_definitions(${target} PRIVATE
        # Regardless of a platform, we always define WIN32
        WIN32
        _WIN32
        _WINDOWS
        _DLL_EXT=.dll

        _CRT_SECURE_NO_DEPRECATE
        _CRT_NONSTDC_NO_DEPRECATE
        NO_X360_XDK
        #$<$<CONFIG:Debug>:_HAS_ITERATOR_DEBUGGING=0>       Causes link failures with Compressonator...

        DLLNAME=${target}

        $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CONFIG:Release>>:NDEBUG>

        USE_VCRT
    )

    # assuming clang-cl...
    target_compile_options(${target} PRIVATE
        $<$<COMPILE_LANGUAGE:C,CXX>:/GF>
		$<$<COMPILE_LANGUAGE:C,CXX>:/Gy>
        $<$<COMPILE_LANGUAGE:C,CXX>:/fp:fast>
		$<$<COMPILE_LANGUAGE:C,CXX>:/Zc:forScope>
        $<$<COMPILE_LANGUAGE:C,CXX>:/Zc:wchar_t>
		$<$<COMPILE_LANGUAGE:C,CXX>:/GR>
        # unfortunately necessary in order to get compressonator to play nice.
        $<$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>>:/MT>
        $<$<AND:$<COMPILE_LANGUAGE:C,CXX>,$<CONFIG:Debug>>:/MTd>
        /errorReport:prompt
        $<$<AND:$<COMPILE_LANGUAGE:C,CXX>,$<CONFIG:Debug>>:/Od>
        $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CONFIG:Release>>:/O2>
        $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CONFIG:Release>>:/Ob2>
        $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CONFIG:Release>>:/Oi>
        $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CONFIG:Release>>:/Ot>
    )

    target_link_options(${target} PRIVATE
        $<$<CONFIG:Debug>:/FORCE:MULTIPLE>
        $<$<CONFIG:Debug>:/INCREMENTAL:NO>
	    $<$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>>:/INCREMENTAL>
	    /LARGEADDRESSAWARE
    )

    if (CMAKE_CXX_COMPILER_ID STREQUAL Clang)
        target_compile_options(${target} PRIVATE 
            $<$<COMPILE_LANGUAGE:C,CXX>:-Wno-writable-strings>
            $<$<COMPILE_LANGUAGE:C,CXX>:-fms-extensions>
        )
    endif()

    if (NERVE_DO_YOU_REALLY_WANT_TO_USE_OLD_SOFTWARE)
        target_include_directories(${target} PRIVATE
            ${NERVE_DXSDK_ROOT}/Include
        )

        if (CMAKE_SIZEOF_VOID_P EQUAL 8)
            target_link_directories(${target} PRIVATE ${NERVE_DXSDK_ROOT}/Lib/x64)
        else()
            target_link_directories(${target} PRIVATE ${NERVE_DXSDK_ROOT}/Lib/x86)
        endif()
    else()
        target_compile_definitions(${target} PRIVATE 
            USE_D3DCOMPILER
            USE_DIRECTXMATH
        )
    endif()
endfunction()
