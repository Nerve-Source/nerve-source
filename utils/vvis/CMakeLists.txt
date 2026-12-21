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

add_library(vvis_dll SHARED
    flow.cpp
    vvis.cpp
    waterdist.cpp

    ${NERVE_PUBLICROOT}/collisionutils.cpp
    ${NERVE_PUBLICROOT}/filesystem_init.cpp
    ${NERVE_PUBLICROOT}/filesystem_helpers.cpp
    ${NERVE_PUBLICROOT}/loadcmdline.cpp
    ${NERVE_PUBLICROOT}/lumpfiles.cpp
    ${NERVE_PUBLICROOT}/zip_utils.cpp

    ${NERVE_UTILS_COMMON_DIR}/bsplib.cpp
    ${NERVE_UTILS_COMMON_DIR}/cmdlib.cpp
    ${NERVE_UTILS_COMMON_DIR}/filesystem_tools.cpp
    ${NERVE_UTILS_COMMON_DIR}/pacifier.cpp
    ${NERVE_UTILS_COMMON_DIR}/scriplib.cpp
)

nerve_target_defaults(vvis_dll)

target_compile_definitions(vvis_dll PRIVATE PROTECTED_THINGS_DISABLE)

target_include_directories(vvis_dll PRIVATE 
    ${NERVE_UTILS_COMMON_DIR}
    ${NERVE_SRCROOT}/utils/vmpi
)

target_link_libraries(vvis_dll PRIVATE
    mathlib
    tier2
)

if (NERVE_PLATFORM_WINDOWS)
    target_compile_definitions(vvis_dll PRIVATE MPI)

    target_sources(vvis_dll PRIVATE 
        mpivis.cpp
        ${NERVE_PUBLICROOT}/scratchpad3d.cpp
        ${NERVE_UTILS_COMMON_DIR}/mpi_stats.cpp
        ${NERVE_UTILS_COMMON_DIR}/mysqldatabase.cpp     # [samuelfzormeister]: redundant?
        ${NERVE_UTILS_COMMON_DIR}/scratchpad_helpers.cpp
        ${NERVE_UTILS_COMMON_DIR}/threads.cpp
        ${NERVE_UTILS_COMMON_DIR}/tools_minidump.cpp
        ${NERVE_UTILS_COMMON_DIR}/vmpi_tools_shared.cpp
    )

    target_link_libraries(vvis_dll PRIVATE
        vmpi
        odbc32
        odbccp32
    )
endif()

if (NERVE_PLATFORM_POSIX)
    target_sources(vvis_dll PRIVATE
        ${NERVE_SRCROOT}/filesystem/linux_support.cpp
        ${NERVE_UTILS_COMMON_DIR}/threads_posix.cpp
    )
endif()

# vvis explicitly removes memoverride.
get_target_property(VVIS_DLL_SOURCES vvis_dll SOURCES)
list(REMOVE_ITEM VVIS_DLL_SOURCES "${NERVE_PUBLICROOT}/tier0/memoverride.cpp")
set_target_properties(vvis_dll PROPERTIES SOURCES "${VVIS_DLL_SOURCES}")

