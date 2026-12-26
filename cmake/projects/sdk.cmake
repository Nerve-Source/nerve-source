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

set(SDK_REQUIRED_TARGETS
    bitmap
    blobulator
    bonesetup
    bsppack
    choreoobjects
    datacache
    dmxloader
    filesystem_stdio
    #game_controls
    gcsdk_game
    inputsystem
    interfaces
    launcher
    localize
    materialsystem
    mathlib
    matsys_controls
    meshutils
    particles
    raytrace
    scenefilecache
    shaderapidx9
    shaderapiempty
    shaderlib
    stdshader_dx9
    studiorender
    soundemittersystem
    tier0
    tier1
    tier2
    tier3
    vbsp2lib
    videocfg
    vrad_dll
    vvis_dll
    vgui2
    vgui_controls
    vgui_surfacelib
    vguimatsurface
    vscript
    vstdlib
    vtf
)

add_custom_target(sdk ALL
    DEPENDS ${SDK_REQUIRED_TARGETS}
)

# Install our libraries to <GAMEROOT>/lib/public
install(TARGETS
    ${SDK_REQUIRED_TARGETS}

    ARCHIVE DESTINATION lib/public/${NERVE_PLATFORM_NAME}
    RUNTIME DESTINATION bin/${NERVE_PLATFORM_NAME}
    LIBRARY DESTINATION bin/${NERVE_PLATFORM_NAME}
)
