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

if (NERVE_PLATFORM_WINDOWS)

# honestly vmpi should be ported to posix but id need to write winsock stubs :(

add_library(vmpi STATIC
    iphelpers.cpp
    loopback_channel.cpp
    messbuf.cpp
    threadedtcpsocket.cpp
    threadedtcpsocketemu.cpp
    threadhelpers.cpp
    vmpi_distribute_tracker.cpp
    vmpi_distribute_work_default.cpp
    vmpi_distribute_work_sdk.cpp
    vmpi_distribute_work.cpp
    vmpi_filesystem_master.cpp
    vmpi_filesystem_worker.cpp
    vmpi_filesystem.cpp
    vmpi_logfile.cpp
    vmpi.cpp

    ${NERVE_PUBLICROOT}/filesystem_init.cpp
    ${NERVE_UTILS_COMMON_DIR}/filesystem_tools.cpp
)

nerve_target_defaults(vmpi)

target_compile_definitions(vmpi PRIVATE 
    PROTECTED_THINGS_DISABLE
)

target_link_libraries(vmpi PRIVATE zlibstatic)

target_link_libraries(vmpi PUBLIC ws2_32)

target_include_directories(vmpi PRIVATE 
    ${NERVE_UTILS_COMMON_DIR}
    ${NERVE_SRCROOT}/utils/vmpi
)

endif()
