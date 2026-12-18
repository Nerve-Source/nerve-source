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

add_library(vgui2 SHARED
    bitmap.cpp
    border.cpp
    fileimage.cpp
    imageborder.cpp
    keyrepeat.cpp
    memorybitmap.cpp
    messagelistener.cpp
    scheme.cpp
    scalableimageborder.cpp
    vgui_internal.cpp
    vgui_key_translation.cpp
    vgui.cpp
    vpanel.cpp
    vpanelwrapper.cpp

    ${NERVE_PUBLICROOT}/filesystem_helpers.cpp
    ${NERVE_PUBLICROOT}/filesystem_init.cpp
    ${NERVE_PUBLICROOT}/unicodefilehelpers.cpp
)

nerve_target_defaults(vgui2)

target_link_libraries(vgui2 PRIVATE tier2 tier3 vgui_surfacelib)

target_compile_definitions(vgui2 PRIVATE DONT_PROTECT_FILEIO_FUNCTIONS)

if (NERVE_PLATFORM_WINDOWS)
    target_sources(vgui2 PRIVATE 
        htmlwindow.cpp
        inputwin32.cpp
        surface.cpp
        system.cpp
    )

    target_link_libraries(vgui2 PRIVATE 
        Imm32 
        Shlwapi
        winmm
    )
elseif (NERVE_PLATFORM_DARWIN)
    target_sources(vgui2 PRIVATE inputosx.cpp)

    target_link_libraries(vgui2 PRIVATE $<LINK_LIBRARY:FRAMEWORK,Carbon>)
elseif (NERVE_PLATFORM_LINUX)
    target_sources(vgui2 PRIVATE inputwin32.cpp)
endif()

if (NERVE_PLATFORM_POSIX)
    target_sources(vgui2 PRIVATE system_posix.cpp)
endif()

install(TARGETS vgui2 DESTINATION bin/${NERVE_PLATFORM_NAME})
