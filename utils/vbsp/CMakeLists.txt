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

add_executable(vbsp
    boundbox.cpp
    brushbsp.cpp
    csg.cpp
    cubemap.cpp
    detail.cpp
    detailobjects.cpp
    disp_ivp.cpp
    disp_vbsp.cpp
    faces.cpp
    glfile.cpp
    ivp.cpp
    leakfile.cpp
    manifest.cpp
    map.cpp
    materialpatch.cpp
    materialsub.cpp
    nodraw.cpp
    normals.cpp
    overlay.cpp
    portals.cpp
    prtfile.cpp
    staticprop.cpp
    textures.cpp
    tree.cpp
    vbsp.cpp
    worldvertextransitionfixup.cpp
    writebsp.cpp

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
    ${NERVE_PUBLICROOT}/zip_utils.cpp

    ${NERVE_UTILS_COMMON_DIR}/bsplib.cpp
    ${NERVE_UTILS_COMMON_DIR}/cmdlib.cpp
    ${NERVE_UTILS_COMMON_DIR}/filesystem_tools.cpp
    ${NERVE_UTILS_COMMON_DIR}/map_shared.cpp
    ${NERVE_UTILS_COMMON_DIR}/mstristrip.cpp
    ${NERVE_UTILS_COMMON_DIR}/pacifier.cpp
    ${NERVE_UTILS_COMMON_DIR}/physdll.cpp
    ${NERVE_UTILS_COMMON_DIR}/polylib.cpp
    ${NERVE_UTILS_COMMON_DIR}/scriplib.cpp
    ${NERVE_UTILS_COMMON_DIR}/utilmatlib.cpp

    ${NERVE_SRCROOT}/common/vmfentitysupport.cpp
    ${NERVE_SRCROOT}/common/vmfmeshdatasupport.cpp
)

if (NERVE_PLATFORM_LINUX OR NERVE_PLATFORM_DARWIN)
    set_target_properties(vbsp PROPERTIES OUTPUT_NAME vbsp_${NERVE_PLATFORM_NAME})
endif()

nerve_target_defaults(vbsp)

target_include_directories(vbsp PRIVATE
    ${NERVE_UTILS_COMMON_DIR}
    ${NERVE_SRCROOT}/utils/vmpi
)

if (NERVE_PLATFORM_WINDOWS)
    target_sources(vbsp PRIVATE 
        ${NERVE_PUBLICROOT}/scratchpad3d.cpp
        ${NERVE_UTILS_COMMON_DIR}/scratchpad_helpers.cpp
        ${NERVE_UTILS_COMMON_DIR}/threads.cpp
        ${NERVE_UTILS_COMMON_DIR}/tools_minidump.cpp
    )
endif()

if (NERVE_PLATFORM_POSIX)
    target_sources(vbsp PRIVATE
        ${NERVE_SRCROOT}/filesystem/linux_support.cpp
        ${NERVE_UTILS_COMMON_DIR}/threads_posix.cpp
    )
endif()

if (NERVE_PLATFORM_LINUX)
# [samuelfzormeister]: what the fuck? why is the GNU linker this fucking fussy?
target_link_libraries(vbsp PRIVATE

                # vtf -> requires bitmap -> requires tier1
    vtf         # <- will halucinate there being no ImageLoader::<stuff> if not first
    bitmap      # <- if tier1 is not after it, it will halucinate not finding CSOAContainer from tier1,
                #    despite the fact that nerve_target_defaults already fucking target_link_libraries'
                #    with tier1 included. I even thought I was hallucinating until I tried checked that
                #    the output type name check passed, which it did. This is purely GNU-linker pedantic
                #    bullshit.
    tier1

    fgdlib      
    lzma
    mathlib
    tier2
)
else()
target_link_libraries(vbsp PRIVATE
    bitmap
    fgdlib
    lzma
    mathlib
    tier2
    vtf
)
endif()