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

function(nerve_target_add_protobuf target)
    foreach(protofile IN LISTS ARGN)
        cmake_path(RELATIVE_PATH protofile OUTPUT_VARIABLE protofile_rel)
        cmake_path(ABSOLUTE_PATH protofile NORMALIZE OUTPUT_VARIABLE protofile_abs)
        cmake_path(GET protofile STEM LAST_ONLY protofile_base)
        cmake_path(GET protofile_abs PARENT_PATH protofile_path)

        add_custom_command(
            OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/proto/${protofile_base}.pb.cc"
            COMMAND ${CMAKE_BINARY_DIR}/thirdparty/protobuf/protoc
                        --proto_path=${protofile_path}
                        --proto_path=${NERVE_SRCROOT}/thirdparty/protobuf/src
                        --proto_path=${NERVE_SRCROOT}/gcsdk
                        --cpp_out=${CMAKE_CURRENT_BINARY_DIR}/proto
                        ${protofile_abs}
            DEPENDS protoc_exec
        )

        target_sources(${target} PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/proto/${protofile_base}.pb.cc)
        target_include_directories(${target} PRIVATE 
            ${CMAKE_CURRENT_BINARY_DIR}/proto
            ${NERVE_SRCROOT}/thirdparty/protobuf/src
        )
    endforeach()
endfunction()
