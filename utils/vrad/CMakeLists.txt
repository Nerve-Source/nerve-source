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

add_library(vrad_dll SHARED
    disp_vrad.cpp
    imagepacker.cpp
    incremental.cpp
    leaf_ambient_lighting.cpp
    lightmap.cpp
    macro_texture.cpp
    origface.cpp
    radial.cpp
    samplehash.cpp
    trace.cpp
    vismat.cpp
    vrad_dispcoll.cpp
    vrad.cpp
    vraddetailprops.cpp
    vraddisps.cpp
    vraddll.cpp
    vradstaticprops.cpp

    ${NERVE_PUBLICROOT}/bsptreedata.cpp
    ${NERVE_PUBLICROOT}/builddisp.cpp
    ${NERVE_PUBLICROOT}/chunkfile.cpp
    ${NERVE_PUBLICROOT}/collisionutils.cpp
    ${NERVE_PUBLICROOT}/disp_common.cpp
    ${NERVE_PUBLICROOT}/disp_powerinfo.cpp
    ${NERVE_PUBLICROOT}/dispcoll_common.cpp
    ${NERVE_PUBLICROOT}/filesystem_init.cpp
    ${NERVE_PUBLICROOT}/filesystem_helpers.cpp
    ${NERVE_PUBLICROOT}/loadcmdline.cpp
    ${NERVE_PUBLICROOT}/lumpfiles.cpp
    ${NERVE_PUBLICROOT}/scratchpad3d.cpp
    ${NERVE_PUBLICROOT}/scratchpadutils.cpp
    ${NERVE_PUBLICROOT}/zip_utils.cpp

    ${NERVE_UTILS_COMMON_DIR}/bsplib.cpp
    ${NERVE_UTILS_COMMON_DIR}/cmdlib.cpp
    ${NERVE_UTILS_COMMON_DIR}/filesystem_tools.cpp
    ${NERVE_UTILS_COMMON_DIR}/map_shared.cpp
    ${NERVE_UTILS_COMMON_DIR}/pacifier.cpp
    ${NERVE_UTILS_COMMON_DIR}/physdll.cpp
    ${NERVE_UTILS_COMMON_DIR}/polylib.cpp
    ${NERVE_UTILS_COMMON_DIR}/scriplib.cpp
)

nerve_target_defaults(vrad_dll)

target_link_libraries(vrad_dll PRIVATE
    bitmap
    mathlib
    raytrace
    tier2
    vtf
)

target_compile_definitions(vrad_dll PRIVATE 
    PROTECTED_THINGS_DISABLE 
    VRAD
)

target_include_directories(vrad_dll PRIVATE 
    ${NERVE_UTILS_COMMON_DIR}
    ${NERVE_SRCROOT}/utils/vmpi
)

if (NERVE_PLATFORM_WINDOWS)
    target_compile_definitions(vrad_dll PRIVATE MPI)

    target_sources(vrad_dll PRIVATE 
        mpivrad.cpp
        ${NERVE_UTILS_COMMON_DIR}/mpi_stats.cpp
        ${NERVE_UTILS_COMMON_DIR}/mysqldatabase.cpp     # [samuelfzormeister]: redundant?
        ${NERVE_UTILS_COMMON_DIR}/scratchpad_helpers.cpp
        ${NERVE_UTILS_COMMON_DIR}/threads.cpp
        ${NERVE_UTILS_COMMON_DIR}/tools_minidump.cpp
        ${NERVE_UTILS_COMMON_DIR}/vmpi_tools_shared.cpp
    )

    target_link_libraries(vrad_dll PRIVATE
        vmpi
        odbc32
        odbccp32
    )
endif()

if (NERVE_PLATFORM_POSIX)
    target_sources(vrad_dll PRIVATE
        ${NERVE_SRCROOT}/filesystem/linux_support.cpp
        ${NERVE_UTILS_COMMON_DIR}/threads_posix.cpp
    )
endif()
