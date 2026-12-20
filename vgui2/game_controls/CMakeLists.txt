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

add_library(game_controls STATIC
    animdata.cpp
    dynamicrect.cpp
    gamegraphic.cpp
    gamelayer.cpp
    gamerect.cpp
    gamestage.cpp
    gametext.cpp
    gameuidefinition.cpp
    gameuidynamictextures.cpp
    gameuischeme.cpp
    gameuiscript.cpp
    gameuiscriptinterface.cpp
    gameuiscriptsystem.cpp
    gameuisystem.cpp
    gameuisystemmgr.cpp
    gameuisystemsurface.cpp
    graphicgroup.cpp
    graphicscriptinterface.cpp
    hitarea.cpp
    inputgameui.cpp
    keyrepeat.cpp
    textdisplay.cpp
    typedlog.cpp
    uigeometry.cpp
)

nerve_target_defaults(game_controls)

target_include_directories(game_controls PRIVATE 
    ${NERVE_SRCROOT}/common/game_controls
    ${NERVE_PUBLICROOT}/game_controls
)

target_compile_definitions(game_controls PRIVATE GAMECONTROLS_LIB)
