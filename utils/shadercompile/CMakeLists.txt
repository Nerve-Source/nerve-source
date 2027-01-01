#######################################################################
#  COPYRIGHT (C) 2027 SAMUEL ZORMEISTER, ALL RIGHTS RESERVED.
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

#
# TODO: POSIX port?
#
#       I don't think there's a POSIX-compatible DirectX 9 compiler unfortunately.
#       Perhaps investigate the following:
#           https://github.com/trumank/libd3dcompiler (Rust, would require CXX bindings)
#           https://github.com/samhocevar/d3d4linux (Launches a DX compiler via WINE)
#
#       Alternatively, I could just try and write a DX compiler myself. But that's insane.
#

add_library(shadercompile_dll SHARED
    cfgprocessor.cpp
    cmdsink.cpp
    #d3dxfxc.cpp
    shadercompile_ps3_helpers.cpp
    shadercompile.cpp
    subprocess.cpp

    ${NERVE_PUBLICROOT}/filesystem_helpers.cpp

    ${NERVE_UTILS_COMMON_DIR}/cmdlib.cpp
    ${NERVE_UTILS_COMMON_DIR}/pacifier.cpp
)

nerve_target_defaults(shadercompile_dll)

if (NERVE_PLATFORM_WINDOWS)
    target_sources(shadercompile_dll PRIVATE 
        ${NERVE_UTILS_COMMON_DIR}/threads.cpp
        ${NERVE_UTILS_COMMON_DIR}/tools_minidump.cpp
    )
endif()

if (NERVE_PLATFORM_POSIX)
    target_sources(shadercompile_dll PRIVATE
        ${NERVE_SRCROOT}/filesystem/linux_support.cpp
        ${NERVE_UTILS_COMMON_DIR}/threads_posix.cpp
    )
endif()

target_include_directories(shadercompile_dll PRIVATE
    ${NERVE_UTILS_COMMON_DIR}
    ${NERVE_SRCROOT}/utils/vmpi
)


target_compile_definitions(shadercompile_dll PRIVATE 
    SHADERCOMPILE_EXPORTS 
    MPI
)

target_link_libraries(shadercompile_dll PRIVATE
    tier2
    vmpi
    lzma
)
