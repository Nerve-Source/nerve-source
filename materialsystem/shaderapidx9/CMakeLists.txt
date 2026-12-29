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

include(NerveTargetDefaults)

################################### shaderapidx9 ###################################

add_library(shaderapidx9 SHARED
    cmatrixstack.cpp
    colorformatdx8.cpp
    cvballoctracker.cpp
    d3d_async.cpp
    hardwareconfig.cpp
    meshbase.cpp
    meshdx8.cpp
    shaderapibase.cpp
    shaderapidx8.cpp
    shaderdevicebase.cpp
    shaderdevicedx8.cpp
    shadershadowdx8.cpp
    texturedx8.cpp
    transitiontable.cpp
    vertexdecl.cpp
    vertexshaderdx8.cpp

    ${NERVE_PUBLICROOT}/filesystem_helpers.cpp
)

nerve_target_defaults(shaderapidx9)

target_compile_definitions(shaderapidx9 PRIVATE 
    SHADERAPIDX9
    SHADER_DLL_EXPORT
    PROTECTED_THINGS_ENABLE
    strncpy=use_Q_strncpy_instead
    _snprintf=use_Q_snprintf_instead
)

target_link_libraries(shaderapidx9 PRIVATE
    bitmap
    mathlib
    tier2
    vtf
    videocfg
    bzip2
)

target_include_directories(shaderapidx9 PRIVATE ${NERVE_SRCROOT}/materialsystem)

if (NOT NERVE_PLATFORM_WINDOWS)
    target_sources(shaderapidx9 PRIVATE winutils.cpp)
endif()

if (NERVE_ENABLE_OPENGL)
    target_compile_definitions(shaderapidx9 PRIVATE 
        GL_GLEXT_PROTOTYPES
        DX_TO_GL_ABSTRACTION
    )

    target_link_libraries(shaderapidx9 PRIVATE togl)
endif()

if (NERVE_PLATFORM_DARWIN)
    target_link_libraries(shaderapidx9 PRIVATE
        $<LINK_LIBRARY:FRAMEWORK,Carbon>
        $<LINK_LIBRARY:FRAMEWORK,OpenGL>
        $<LINK_LIBRARY:FRAMEWORK,Quartz>
        $<LINK_LIBRARY:FRAMEWORK,Cocoa>
        $<LINK_LIBRARY:FRAMEWORK,IOKit>
    )
endif()

if (NERVE_PLATFORM_WINDOWS)
    target_link_libraries(shaderapidx9 PRIVATE ws2_32)
endif()

if (NERVE_PLATFORM_WINDOWS AND NOT NERVE_ENABLE_OPENGL)
    target_sources(shaderapidx9 PRIVATE 
        recording.cpp
        wmi.cpp
    )

    target_compile_definitions(shaderapidx9 PRIVATE USE_ACTUAL_DX)

    target_link_libraries(shaderapidx9 PRIVATE d3d9)

    if (NERVE_DO_YOU_REALLY_WANT_TO_USE_OLD_SOFTWARE)
        target_link_libraries(shaderapidx9 PRIVATE d3dx9)
    else()
        target_link_libraries(shaderapidx9 PRIVATE d3dcompiler)
    endif()
endif()

################################### shaderapidx10 ###################################

# [samuelfzormeister]: for obvious reasons we should only use this on windows.
if (NERVE_PLATFORM_WINDOWS)
    add_library(shaderapidx10 SHARED
        cmatrixstack.cpp
        colorformatdx8.cpp
        cvballoctracker.cpp
        d3d_async.cpp
        dx9asmtogl2.cpp
        hardwareconfig.cpp
        inputlayoutdx10.cpp
        meshbase.cpp
        meshdx8.cpp
        recording.cpp
        shaderapibase.cpp
        shaderapidx8.cpp
        shaderapidx10.cpp
        shaderdevicebase.cpp
        shaderdevicedx8.cpp
        shaderdevicedx10.cpp
        shadershadowdx8.cpp
        texturedx8.cpp
        transitiontable.cpp
        vertexdecl.cpp
        vertexshaderdx8.cpp
        wmi.cpp

        ${NERVE_PUBLICROOT}/filesystem_helpers.cpp
    )

    target_link_libraries(shaderapidx10 PRIVATE
        bitmap
        mathlib
        tier2
        vtf
        videocfg
        bzip2
    )

    target_compile_definitions(shaderapidx10 PRIVATE
        SHADERAPIDX10
        SHADER_DLL_EXPORT
        PROTECTED_THINGS_ENABLE
        strncpy=use_Q_strncpy_instead
        _snprintf=use_Q_snprintf_instead
        USE_ACTUAL_DX
    )

    target_link_libraries(shaderapidx10 PRIVATE d3d10)

    nerve_target_defaults(shaderapidx10)

    target_include_directories(shaderapidx10 PRIVATE ${NERVE_SRCROOT}/materialsystem)
endif()
