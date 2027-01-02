#######################################################################
#  COPYRIGHT (C) 2026-2027 SAMUEL ZORMEISTER, ALL RIGHTS RESERVED.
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

add_library(tier0 SHARED
    assert_dialog.cpp
    commandline.cpp
    cpu.cpp
    cputopology.cpp
    dbg.cpp
    dynfunction.cpp
    etwprof.cpp
    fasttimer.cpp
    logging.cpp
    mem_helpers.cpp
    mem.cpp
    memdbg.cpp
    meminit.cpp
    memstd.cpp
    memvirt.cpp
    memvalidate.cpp
    minidump.cpp
    miniprofiler.cpp
    platform_independent.cpp
    platwindow.cpp
    progressbar.cpp
    security.cpp
    stackstats.cpp
    stacktools.cpp
    systeminformation.cpp
    threadtools.cpp
    tier0_strtools.cpp
    tier1_tables.cpp
    tslist.cpp
    vatoms.cpp
    vprof.cpp
    win32consoleio.cpp
)

target_include_directories(tier0 PRIVATE
  ${NERVE_PUBLICROOT}
  ${NERVE_PUBLICROOT}/tier0
  ${NERVE_PUBLICROOT}/tier1
)

nerve_platform_defaults(tier0)

if (NERVE_NOFPO)
  target_compile_definitions(tier0 PRIVATE TIER0_FPO_DISABLED)
endif()

if (NERVE_ENABLE_SDL2)
  target_compile_definitions(tier0 PRIVATE USE_SDL)
  target_include_directories(tier0 PRIVATE ${NERVE_SRCROOT}/thirdparty/SDL2/include)
endif()

#target_precompile_headers(tier0 PRIVATE pch_tier0.h)

target_compile_definitions(tier0 PRIVATE
  TIER0_DLL_EXPORT
  CROSS_PLATFORM_VERSION=1
)

if (NERVE_PLATFORM_POSIX)
  target_sources(tier0 PRIVATE
    cpu_posix.cpp
    platform_posix.cpp
    pme_posix.cpp
  )
elseif (NERVE_PLATFORM_WINDOWS)
  target_sources(tier0 PRIVATE
    memprocessheap.cpp
    platform.cpp
    pme.cpp
    pmelib.cpp
    dlmalloc/malloc.cpp

    #cpuid64.asm

    assert_dialog.rc
  )

  # WHAT IN THE ACTUAL FUCK???? ARE WE IN FUCKING 2003??? SOURCE DOES NOT NEED TO SUPPORT WINDOWS XP ANYMORE.
  target_compile_definitions(tier0 PRIVATE WINVER=0x0600)

  target_include_directories(tier0 PRIVATE ${CMAKE_CURRENT_BINARY_DIR})

  target_link_libraries(tier0 PRIVATE ws2_32)

  cmake_path(NATIVE_PATH CMAKE_CURRENT_LIST_DIR NORMALIZE REAL_TIER0_PATH)

  # This will only work on Visual Studio based builds. This is annoying on many levels.
  add_custom_command(
    COMMAND ${NERVE_WINDOWS_TOOL_MC} -um ${CMAKE_CURRENT_LIST_DIR}/valveetwprovider.man -z ValveETWProviderEvents
    OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/ValveETWProviderEvents.h
    VERBATIM
  )

  add_custom_target(do_etwgen DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/ValveETWProviderEvents.h)

  add_dependencies(tier0 do_etwgen)
endif()

install(TARGETS tier0 DESTINATION bin/${NERVE_PLATFORM_NAME})
