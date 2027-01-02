#######################################################################
#  COPYRIGHT (C) 2026-2027 SAMUEL ZORMEISTER, ALL RIGHTS RESERVED.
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

add_library(tier1 STATIC
    appinstance.cpp
    bitbuf.cpp
    byteswap.cpp
    characterset.cpp
    checksum_crc.cpp
    checksum_md5.cpp
    checksum_sha1.cpp
    circularbuffer.cpp
    commandbuffer.cpp
    convar.cpp
    datamanager.cpp
    diff.cpp
    exprevaluator.cpp
    fileio.cpp
    generichash.cpp
    interface.cpp
    keyvalues.cpp
    keyvaluesjson.cpp
    kvpacker.cpp
    lzmadecoder.cpp
    lzss.cpp
    memoverride_dummy.cpp
    mempool.cpp
    memstack.cpp
    miniprofiler_hash.cpp
    netadr.cpp
    newbitbuf.cpp
    rangecheckedvar.cpp
    sparsematrix.cpp
    splitstring.cpp
    stringpool.cpp
    strtools_unicode.cpp
    strtools.cpp
    tier1_logging.cpp
    tier1.cpp
    timeutils.cpp
    uniqueid.cpp
    utlbuffer.cpp
    utlbufferutil.cpp
    utlsoacontainer.cpp
    utlstring.cpp
    utlstringtoken.cpp
    utlsymbol.cpp
)

nerve_target_defaults(tier1)

target_compile_definitions(tier1 PRIVATE TIER1_STATIC_LIB)

if (NERVE_PLATFORM_WINDOWS)
    target_sources(tier1 PRIVATE
        processor_detect.cpp
    )

    target_link_libraries(tier1 PUBLIC Rpcrt4)

    get_target_property(TIER1_COMPILE_OPTIONS tier1 COMPILE_OPTIONS)

    # the VPC file allows for exceptions here explicitly.
    if (TIER1_COMPILE_OPTIONS)
        list(REMOVE_ITEM TIER1_COMPILE_OPTIONS $<$<COMPILE_LANGUAGE:C,CXX>:/EHs->)
        list(REMOVE_ITEM TIER1_COMPILE_OPTIONS $<$<COMPILE_LANGUAGE:C,CXX>:/EHc->)
        set_target_properties(tier1 PROPERTIES COMPILE_OPTIONS "${TIER1_COMPILE_OPTIONS}")
    endif()
elseif (NERVE_PLATFORM_POSIX)
    target_sources(tier1 PRIVATE
        processor_detect_linux.cpp
    )
endif()

if (NERVE_PLATFORM_LINUX)
    target_sources(tier1 PRIVATE
        pathmatch.cpp
    )
endif()

if (NERVE_PLATFORM_DARWIN)
    target_link_libraries(tier1 PUBLIC iconv)
endif()

