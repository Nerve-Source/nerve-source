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

add_subdirectory(shaderapidx9)
add_subdirectory(shaderapiempty)
add_subdirectory(shaderlib)
add_subdirectory(stdshaders)

include(NerveTargetDefaults)

add_library(materialsystem SHARED
    ccolorcorrection.cpp
    cmaterial_queuefriendly.cpp
    cmaterial.cpp
    cmaterialdict.cpp
    cmaterialsubrect.cpp
    cmaterialsystem.cpp
    cmaterialvar.cpp
    cmatlightmaps.cpp
    cmatnullrendercontext.cpp
    cmatpaintmaps.cpp
    cmatqueuedrendercontext.cpp
    cmatrendercontext.cpp
    colorspace.cpp
    ctexture.cpp
    imagepacker.cpp
    mat_stub.cpp
    materialsystem_cvar.cpp
    materialsystem_global.cpp
    morph.cpp
    occlusionquerymgr.cpp
    shadersystem.cpp
    subdmgr.cpp
    texturemanager.cpp
)

nerve_target_defaults(materialsystem)

target_compile_definitions(materialsystem PRIVATE
    DEFINE_MATERIALSYSTEM_INTERFACE
    MATERIALSYSTEM_EXPORTS
    PROTECTED_THINGS_ENABLE
)

#target_precompile_headers(materialsystem PRIVATE pch_materialsystem.h)

target_link_libraries(materialsystem PRIVATE 
    bitmap
    shaderlib
    mathlib
    tier2
    vtf
)

target_include_directories(materialsystem PRIVATE ${CMAKE_CURRENT_LIST_DIR} ${NERVE_PUBLICROOT}/materialsystem)

install(TARGETS materialsystem DESTINATION bin/${NERVE_PLATFORM_NAME})
