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

add_library(vbsp2lib STATIC
    bsp2gl.cpp
    lightmaptransfer.cpp
    physicsbuild.cpp
    serializesimplebspfile.cpp
    simplebspfile.cpp
    simplemapfile.cpp
    vbspmathutil.cpp
    ${NERVE_PUBLICROOT}/builddisp.cpp
    ${NERVE_PUBLICROOT}/chunkfile.cpp
    ${NERVE_PUBLICROOT}/disp_common.cpp
    ${NERVE_PUBLICROOT}/disp_powerinfo.cpp
    ${NERVE_SRCROOT}/utils/common/physdll.cpp
    ${NERVE_SRCROOT}/utils/common/utilmatlib.cpp
)

nerve_target_defaults(vbsp2lib)

target_include_directories(vbsp2lib PRIVATE
    ${NERVE_SRCROOT}/public/vbsp2lib
    ${NERVE_SRCROOT}/utils/common
)

target_compile_definitions(vbsp2lib PRIVATE
    MACRO_MATHLIB
    PROTECTED_THINGS_DISABLE
)
