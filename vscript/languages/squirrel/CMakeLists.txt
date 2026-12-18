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

# [samuelfzormeister]: This isn't actually a VPC target. This is to save my sanity in the top-level CMakeLists.txt

add_library(vsquirrel STATIC
    sqdbg/sqdbgserver.cpp
    sqdbg/sqrdbg.cpp
    sqplus/SqPlus.cpp
    sqplus/SquirrelBindingsUtils.cpp
    sqplus/SquirrelObject.cpp
    sqplus/SquirrelVM.cpp
    sqstdlib/sqstdaux.cpp
    sqstdlib/sqstdblob.cpp
    sqstdlib/sqstdio.cpp
    sqstdlib/sqstdmath.cpp
    sqstdlib/sqstdrex.cpp
    sqstdlib/sqstdstream.cpp
    sqstdlib/sqstdstring.cpp
    squirrel/sqapi.cpp
    squirrel/sqbaselib.cpp
    squirrel/sqclass.cpp
    squirrel/sqcompiler.cpp
    squirrel/sqdebug.cpp
    squirrel/sqfuncstate.cpp
    squirrel/sqlexer.cpp
    squirrel/sqmem.cpp
    squirrel/sqobject.cpp
    squirrel/sqstate.cpp
    squirrel/sqtable.cpp
    squirrel/sqvm.cpp
    vsquirrel/vsquirrel.cpp
)

add_custom_command(
    OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/init_nut.h"
    COMMAND perl ${NERVE_SRCROOT}/devtools/bin/texttoarray.pl 
                 ${CMAKE_CURRENT_LIST_DIR}/vsquirrel/init.nut
                 g_Script_init
                 > ${CMAKE_CURRENT_BINARY_DIR}/init_nut.h
)

add_custom_target(do_vsquirrel_init ALL
            DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/init_nut.h
        )

add_dependencies(vsquirrel do_vsquirrel_init)

nerve_target_defaults(vsquirrel)

if (NERVE_PLATFORM_WINDOWS)
    target_sources(vsquirrel PRIVATE sqplus/SquirrelBindingsUtilsWin32.cpp)
endif()

target_compile_definitions(vsquirrel PRIVATE 
    PROTECTED_THINGS_DISABLE
    VSCRIPT_DLL_EXPORT
)

target_include_directories(vsquirrel PRIVATE ${CMAKE_CURRENT_LIST_DIR}/include ${CMAKE_CURRENT_LIST_DIR}/sqplus ${CMAKE_CURRENT_BINARY_DIR})
