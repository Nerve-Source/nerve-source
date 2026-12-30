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
include(NerveAddGameLibrary)

add_custom_command(
    OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/vscript_client_nut.h"
    COMMAND perl ${NERVE_SRCROOT}/devtools/bin/texttoarray.pl 
                 ${CMAKE_CURRENT_LIST_DIR}/vscript_client.nut
                 g_Script_vscript_client
                 > ${CMAKE_CURRENT_BINARY_DIR}/vscript_client_nut.h
)

add_custom_target(do_client_vscript_gen ALL
            DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/vscript_client_nut.h
)

nerve_add_game_library(client SHARED
    USE_STEAMWORKS YES

    LINK_LIBRARIES 
      bitmap 
      bonesetup 
      choreoobjects
      dmxloader
      mathlib
      matsys_controls
      particles
      raytrace
      tier2
      tier3
      vgui_controls
      videocfg
      vtf

    INCLUDE_DIRECTORIES 
      ${CMAKE_CURRENT_BINARY_DIR}
      ${CMAKE_CURRENT_LIST_DIR}
      ${CMAKE_CURRENT_LIST_DIR}/game_controls
      ${NERVE_SRCROOT}/game/shared
    
    PREPROCESSOR_DEFINITIONS 
      CLIENT_DLL 
      VERSION_SAFE_STEAM_API_INTERFACES
      VECTOR
      PROTECTED_THINGS_ENABLE

    DEPENDS do_client_vscript_gen

    SOURCES
        animatedentitytextureproxy.cpp
        animatedoffsettextureproxy.cpp
        animatedtextureproxy.cpp
        animatespecifictextureproxy.cpp

        ${NERVE_SRCROOT}/game/shared/activitylist.cpp

)
