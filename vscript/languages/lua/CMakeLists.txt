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

set(VLUA_LUA_ROOT ${CMAKE_CURRENT_LIST_DIR}/lua-5.1.4/src)

add_library(vlua STATIC
    ${VLUA_LUA_ROOT}/lapi.c
    ${VLUA_LUA_ROOT}/lauxlib.c
    ${VLUA_LUA_ROOT}/lbaselib.c
    ${VLUA_LUA_ROOT}/lcode.c
    ${VLUA_LUA_ROOT}/ldblib.c
    ${VLUA_LUA_ROOT}/ldebug.c
    ${VLUA_LUA_ROOT}/ldo.c
    ${VLUA_LUA_ROOT}/ldump.c
    ${VLUA_LUA_ROOT}/lfunc.c
    ${VLUA_LUA_ROOT}/lgc.c
    ${VLUA_LUA_ROOT}/linit.c
    ${VLUA_LUA_ROOT}/liolib.c
    ${VLUA_LUA_ROOT}/llex.c
    ${VLUA_LUA_ROOT}/lmathlib.c
    ${VLUA_LUA_ROOT}/lmem.c
    ${VLUA_LUA_ROOT}/loadlib.c
    ${VLUA_LUA_ROOT}/lobject.c
    ${VLUA_LUA_ROOT}/lopcodes.c
    ${VLUA_LUA_ROOT}/loslib.c
    ${VLUA_LUA_ROOT}/lparser.c
    ${VLUA_LUA_ROOT}/lstate.c
    ${VLUA_LUA_ROOT}/lstring.c
    ${VLUA_LUA_ROOT}/lstrlib.c
    ${VLUA_LUA_ROOT}/ltable.c
    ${VLUA_LUA_ROOT}/ltablib.c
    ${VLUA_LUA_ROOT}/ltm.c
    ${VLUA_LUA_ROOT}/lundump.c
    ${VLUA_LUA_ROOT}/lvm.c
    ${VLUA_LUA_ROOT}/lzio.c
    vlua/vec3.cpp
    vlua/vlua.cpp
)

nerve_target_defaults(vlua)

target_include_directories(vlua PRIVATE ${VLUA_LUA_ROOT})

