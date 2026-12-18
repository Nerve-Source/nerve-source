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

add_library(vguimatsurface SHARED
    clip2d.cpp
    input.cpp
    cursor.cpp
    matsystemsurface.cpp
    memorybitmap.cpp

    ${NERVE_SRCROOT}/vgui2/src/vgui_key_translation.cpp

    ${NERVE_PUBLICROOT}/filesystem_helpers.cpp
    ${NERVE_PUBLICROOT}/vgui_controls/vgui_controls.cpp
)

nerve_target_defaults(vguimatsurface)

if (NERVE_PLATFORM_DARWIN)
    target_sources(vguimatsurface PRIVATE cursorosx.mm)

    target_link_libraries(vguimatsurface PRIVATE
        $<LINK_LIBRARY:FRAMEWORK,AppKit>
        $<LINK_LIBRARY:FRAMEWORK,CoreGraphics>
    )
endif()

target_link_libraries(vguimatsurface PRIVATE
    bitmap
    mathlib
    tier2
    tier3
    vgui_controls
    vgui_surfacelib
    dmxloader
)

target_compile_definitions(vguimatsurface PRIVATE 
    fopen=dont_use_fopen
    BENCHMARK
    VGUIMATSURFACE_DLL_EXPORT
    GAMEUI_EXPORTS
    DONT_PROTECT_FILEIO_FUNCTIONS
    PROTECTED_THINGS_ENABLE
)

install(TARGETS vguimatsurface DESTINATION bin/${NERVE_PLATFORM_NAME})
