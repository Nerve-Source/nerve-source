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

include(${CMAKE_CURRENT_LIST_DIR}/base.cmake)

set(NERVE_PLATFORM_POSIX YES)

# We can comfortably assume that we aren't windows.
set(NERVE_PLATFORM_WINDOWS NO)
set(NERVE_PLATFORM_WIN32 NO)
set(NERVE_PLATFORM_WIN64 NO)

function(nerve_posix_defaults target)
    nerve_base_defaults(${target})

    target_compile_definitions(${target} PRIVATE
        POSIX
        _POSIX
        PLATFORM_POSIX
        GNUC
        COMPILER_GCC            # Despite the fact that clang is not GCC, we still declare it as such. They're compatible enough.
    )

    target_compile_options(${target} PRIVATE
        -fpermissive
    )

    set_target_properties(${target} PROPERTIES
        C_VISIBILITY_PRESET hidden
        CXX_VISIBILITY_PRESET hidden
        VISIBILITY_INLINES_HIDDEN YES
        CXX_EXTENSIONS ON
    )

    if (CMAKE_C_COMPILER_ID STREQUAL Clang OR CMAKE_C_COMPILER_ID STREQUAL "AppleClang")
        target_compile_options(${target} PRIVATE 
            -Wno-return-type-c-linkage
            -Wno-ignored-attributes
            -Wno-deprecated-declarations
            -Wno-writable-strings
            -Wno-null-conversion
            -Wno-inconsistent-missing-override
            -Wno-declaration-after-statement
        )
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL GNU)
        target_compile_options(${target} PRIVATE 
            -Wno-ignored-attributes
            -Wno-write-strings
            -Wno-attributes
        )
    endif()
endfunction()
