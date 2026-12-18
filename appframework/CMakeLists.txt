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

add_library(appframework STATIC
    appsystemgroup.cpp
    ${NERVE_PUBLICROOT}/filesystem_init.cpp
)

add_library(appframework_dedicated STATIC
    appsystemgroup.cpp
    ${NERVE_PUBLICROOT}/filesystem_init.cpp
)

nerve_target_defaults(appframework)
nerve_target_defaults(appframework_dedicated)

if (NERVE_PLATFORM_WINDOWS)
    target_sources(appframework PRIVATE 
        matsysapp.cpp
        vguimatsysapp.cpp
        winapp.cpp
    )

    if (NERVE_ENABLE_OPENGL)
        target_sources(appframework PRIVATE sdlmgr.cpp)
    endif()

    target_sources(appframework_dedicated PRIVATE 
        matsysapp.cpp
        vguimatsysapp.cpp
        winapp.cpp
    )

    if (NERVE_ENABLE_OPENGL)
        target_sources(appframework_dedicated PRIVATE sdlmgr.cpp)
    endif()
endif()

if (NERVE_PLATFORM_POSIX)
    target_sources(appframework PRIVATE posixapp.cpp)
    target_sources(appframework_dedicated PRIVATE posixapp.cpp)
endif()

if (NERVE_PLATFORM_LINUX)
    target_sources(appframework PRIVATE sdlmgr.cpp)
    target_sources(appframework_dedicated PRIVATE sdlmgr.cpp)
endif()

if (NERVE_PLATFORM_DARWIN)
    target_sources(appframework PRIVATE cocoamgr.mm)
    target_sources(appframework_dedicated PRIVATE cocoamgr.mm)
endif()

if (NERVE_ENABLE_OPENGL)
    target_link_libraries(appframework PUBLIC togl)
    target_link_libraries(appframework_dedicated PUBLIC togl)
endif()

# DARWIN TODO: public link Carbon, A.S., AppKit, etc..
