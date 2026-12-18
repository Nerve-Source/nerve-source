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

# HACK: to comply with vpc's You Can C++ Everything, we must set_source_files_properties
set_source_files_properties(${CMAKE_CURRENT_LIST_DIR}/C/7zip/Compress/LZMA_C/LzmaDecode.c PROPERTIES LANGUAGE CXX)

add_library(lzma STATIC
    lzma.cpp
    C/7zip/Common/OutBuffer.cpp
    C/7zip/Common/StreamUtils.cpp
    C/Common/Alloc.cpp
    C/Common/CRC.cpp
    C/7zip/Compress/LZ/LZInWindow.cpp
    C/7zip/Compress/LZ/LZOutWindow.cpp
    C/7zip/Compress/LZMA/LZMADecoder.cpp
    C/7zip/Compress/LZMA/LZMAEncoder.cpp
    C/7zip/Compress/LZMA_C/LzmaDecode.c
    C/7zip/Compress/RangeCoder/RangeCoderBit.cpp
)

nerve_target_defaults(lzma)

target_include_directories(lzma PRIVATE ${CMAKE_CURRENT_LIST_DIR}/C)

target_compile_definitions(lzma PRIVATE 
    _NO_EXCEPTIONS
    _LZMA_PROB32
)
