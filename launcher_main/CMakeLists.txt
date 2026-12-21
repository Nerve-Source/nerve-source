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

add_executable(launcher_main
    main.cpp
)

if (NERVE_PLATFORM_WINDOWS)
    target_sources(launcher_main PRIVATE launcher_main.rc)
    set_target_properties(launcher_main PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

nerve_platform_defaults(launcher_main)

# perhaps replace with a bat script? i'm not sure how mainline p2 does it.

if (NOT NERVE_PLATFORM_WIN32)
    set_target_properties(launcher_main PROPERTIES OUTPUT_NAME hl2_${NERVE_PLATFORM_NAME})
else()
    set_target_properties(launcher_main PROPERTIES OUTPUT_NAME hl2)
endif()

if ("portal2" IN_LIST NERVE_ENABLE_GAMES)
    add_executable(portal2_main
        main.cpp
    )

    nerve_platform_defaults(portal2_main)

    if (NERVE_PLATFORM_WINDOWS)
        target_sources(portal2_main PRIVATE launcher_main.rc)
        set_target_properties(portal2_main PROPERTIES WIN32_EXECUTABLE TRUE)
    endif()

    if (NOT NERVE_PLATFORM_WIN32)
        set_target_properties(portal2_main PROPERTIES OUTPUT_NAME portal2_${NERVE_PLATFORM_NAME})
    else()
        set_target_properties(portal2_main PROPERTIES OUTPUT_NAME portal2)
    endif()
endif()
