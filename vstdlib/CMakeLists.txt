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

add_library(vstdlib SHARED
  coroutine.cpp
  cvar.cpp
  eventsystem.cpp
  jobthread.cpp
  keyvaluessystem.cpp
  random.cpp
  vcover.cpp
  vstrtools.cpp
)

target_compile_definitions(vstdlib PRIVATE VSTDLIB_DLL_EXPORT)

# vstdlib requires mathlib due to utlsoacontainer in tier1 using mathlib functions,
# despite the VPC file declaring that it doesn't explicitly link to mathlib.
target_link_libraries(vstdlib PRIVATE
    tier0
    tier1
    interfaces
    mathlib
)

nerve_platform_defaults(vstdlib)

if (NERVE_ENABLE_SDL2)
  target_compile_definitions(vstdlib PRIVATE USE_SDL)
  target_include_directories(vstdlib PRIVATE ${NERVE_SRCROOT}/thirdparty/SDL2/include)
endif()

target_include_directories(vstdlib PRIVATE
  ${NERVE_PUBLICROOT}
  ${NERVE_PUBLICROOT}/tier0
  ${NERVE_PUBLICROOT}/tier1
  ${NERVE_SRCROOT}/common
)

if (NERVE_PLATFORM_WIN64)
    target_sources(vstdlib PRIVATE getstackptr64.asm)
endif()

if (NERVE_PLATFORM_WINDOWS)
    target_sources(vstdlib PRIVATE processutils.cpp)
endif()

if (NERVE_PLATFORM_POSIX)
    target_sources(vstdlib PRIVATE processutils_posix.cpp)

    # [samuelfzormeister]: This hack, is a glorified fixup for a fundamentally broken language.
    target_compile_definitions(vstdlib PRIVATE VSTDLIB_DIRTY_DIRTY_DIRTY_WHY_ROOM_SO_MESSY_QUESTION)
endif()

if (NERVE_PLATFORM_DARWIN)
    # Follow the VPC rules and build coroutine as a static library for Darwin.
    target_link_libraries(vstdlib PRIVATE
        "$<LINK_LIBRARY:FRAMEWORK,CoreServices>"
        iconv
    )

    target_link_options(vstdlib PRIVATE -all_load)
endif()

install(TARGETS vstdlib DESTINATION bin/${NERVE_PLATFORM_NAME})
