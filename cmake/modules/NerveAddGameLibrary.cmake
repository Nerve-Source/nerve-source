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
include(NerveLinkSteamworks)

function(nerve_add_game_library target)
    set(options STATIC SHARED)
    set(single_value_args USE_STEAMWORKS)  # stub
    set(multiple_value_args SOURCES INCLUDE_DIRECTORIES LINK_LIBRARIES PREPROCESSOR_DEFINITIONS DEPENDS)
    cmake_parse_arguments(NAGL "${options}" "${single_value_args}" "${multiple_value_args}" ${ARGN})

    set(NAGL_TYPE)
    if(NAGL_STATIC)
        set(NAGL_TYPE STATIC)
    elseif(NAGL_SHARED)
        set(NAGL_TYPE SHARED)
    endif()

    foreach(game IN LISTS NERVE_ENABLE_GAMES)
        message("Configuring ${target} for game ${game}")
        include(${NERVE_SRCROOT}/cmake/config/${target}/${game}.cmake)

        add_library(${target}_${game} ${NAGL_TYPE}
            ${NAGL_SOURCES}
        )

        nerve_target_defaults(${target}_${game})

        set_target_properties(${target}_${game} PROPERTIES OUTPUT_NAME ${target})

        # This is a rehash of a trick I learned for NeoDarwin's corecrypto
        foreach(file IN LISTS ${target}_${game}_SOURCES)
            target_sources(${target}_${game} PRIVATE ${file})
        endforeach()

        foreach(library IN LISTS NAGL_LINK_LIBRARIES)
            target_link_libraries(${target}_${game} PRIVATE ${library})
        endforeach()

        if (NAGL_USE_STEAMWORKS AND NOT NERVE_NO_STEAM)
            nerve_link_steamworks(${target}_${game})
        endif()

        foreach(definition IN LISTS NAGL_PREPROCESSOR_DEFINITIONS)
            target_compile_definitions(${target}_${game} PRIVATE ${definition})
        endforeach()

        foreach(directory IN LISTS NAGL_INCLUDE_DIRECTORIES)
            message("${target} including ${directory}")
            target_include_directories(${target}_${game} PRIVATE ${directory})
        endforeach()

        foreach(dependency IN LISTS NAGL_DEPENDS)
            message("${target} depends on ${dependency}")
            add_dependencies(${target}_${game} ${dependency})
        endforeach()
    endforeach()
endfunction()
