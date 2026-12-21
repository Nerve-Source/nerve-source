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

# Installation configuration for 'game'.

set(GAME_REQUIRES_TARGETS
    bsppack
    datacache
    filesystem_stdio
    inputsystem
    launcher
    launcher_main
    localize
    materialsystem
    scenefilecache
    shaderapidx9
    stdshader_dx9
    studiorender
    soundemittersystem
    vbsp
)

add_custom_target(game ALL
    DEPENDS bsppack
            datacache
            filesystem_stdio
            inputsystem
            launcher
            launcher_main
            localize
            materialsystem
            scenefilecache
            shaderapidx9
            stdshader_dx9
            studiorender
            soundemittersystem
            vbsp
            vrad_dll
            vvis_dll
            vgui2
            vguimatsurface
            vscript
            vstdlib
)

# Install our libraries to <GAMEROOT>/bin
install(TARGETS
    bsppack
    datacache
    filesystem_stdio
    inputsystem
    launcher
    localize
    materialsystem
    scenefilecache
    shaderapidx9
    stdshader_dx9
    studiorender
    soundemittersystem
    tier0
    vbsp
    vrad_dll
    vvis_dll
    vgui2
    vguimatsurface
    vscript
    vstdlib

    RUNTIME DESTINATION bin/${NERVE_PLATFORM_NAME}
)

if (NERVE_ENABLE_OPENGL)
install(TARGETS togl DESTINATION bin/${NERVE_PLATFORM_NAME})
endif()

install(FILES ${NERVE_STEAMWORKS_LIBRARY} DESTINATION bin/${NERVE_PLATFORM_NAME})

# HACK: use '.' to get it to live in wherever --prefix is set to
install(TARGETS launcher_main DESTINATION .)

if (NERVE_PLATFORM_WINDOWS)
    install(FILES $<TARGET_PDB_FILE:tier0> DESTINATION bin/${NERVE_PLATFORM_NAME} OPTIONAL)
endif()

if ("portal2" IN_LIST NERVE_ENABLE_GAMES)
    add_dependencies(game portal2_main)
    install(TARGETS portal2_main DESTINATION .)
endif()


