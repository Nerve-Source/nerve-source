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

function(nerve_link_steamworks target)
    if (SOURCE_PLATFORM_DARWIN)
        target_link_directories(inputsystem PRIVATE ${NERVE_SRCROOT}/thirdparty/steamworks/lib/osx)
        target_link_libraries(inputsystem PRIVATE steam_api)
    elseif (SOURCE_PLATFORM_WIN64)
        target_link_directories(inputsystem PRIVATE ${NERVE_SRCROOT}/thirdparty/steamworks/lib/win64)
        target_link_libraries(inputsystem PRIVATE steam_api64)
    elseif (NERVE_PLATFORM_NAME STREQUAL linux64)
        target_link_directories(inputsystem PRIVATE ${NERVE_SRCROOT}/thirdparty/steamworks/lib/linux64)
        target_link_libraries(inputsystem PRIVATE steam_api)
    elseif (NERVE_PLATFORM_NAME STREQUAL linux32)
        target_link_directories(inputsystem PRIVATE ${NERVE_SRCROOT}/thirdparty/steamworks/lib/linux32)
        target_link_libraries(inputsystem PRIVATE steam_api)
    else()
        target_link_directories(inputsystem PRIVATE ${NERVE_SRCROOT}/thirdparty/steamworks/lib)
        target_link_libraries(inputsystem PRIVATE steam_api)
    endif()

    target_include_directories(${target} PRIVATE
        ${NERVE_SRCROOT}/thirdparty/steamworks/public
    )
endfunction()
