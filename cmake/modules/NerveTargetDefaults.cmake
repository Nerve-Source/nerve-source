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

function(nerve_target_defaults target)
    get_target_property(type ${target} TYPE)

    # assume that we've already established platform config
    nerve_platform_defaults(${target})

    if (type STREQUAL "SHARED_LIBRARY" OR type STREQUAL "EXECUTABLE")
        target_link_libraries(${target} PRIVATE
            interfaces
            tier0
            tier1
            vstdlib
        )

        target_sources(${target} PRIVATE
            ${NERVE_PUBLICROOT}/tier0/memoverride.cpp
            ${NERVE_PUBLICROOT}/tier0/crtoverride.cpp
        )
    endif()

    target_include_directories(${target} PRIVATE
        ${NERVE_PUBLICROOT}
        ${NERVE_PUBLICROOT}/tier0
        ${NERVE_PUBLICROOT}/tier1
        ${NERVE_SRCROOT}/common
    )

    # target_link_libraries(${target} PRIVATE SDL2) instead?
    if (NERVE_ENABLE_SDL2)
        target_compile_definitions(${target} PRIVATE USE_SDL)
        target_include_directories(${target} PRIVATE ${NERVE_SRCROOT}/thirdparty/SDL2/include)
    endif()

    if (NERVE_ENABLE_OPENGL)
        target_compile_definitions(${target} PRIVATE
            "DX_TO_GL_ABSTRACTION"
            "GL_GLEXT_PROTOTYPES"
        )
    endif()

    if (NERVE_NO_STEAM)
        target_compile_definitions(${target} PRIVATE
            NO_STEAM
        )
    endif()

    target_compile_definitions(${target} PRIVATE
        MEMOVERRIDE_MODULE=${target}
    )

    # MOST targets do this. we'll handle special cases.
    set_target_properties(${target} PROPERTIES PREFIX "")
endfunction()
