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

set(CMAKE_SYSTEM_NAME "Darwin")
set(CMAKE_SYSTEM_PROCESSOR x86_64)

#
# ABSOLUTE PATHS BECAUSE CMAKE IS A PILE OF SHIT!!!
#
set(__CLANG_ABSOLUTE_PATH   "C:/Program Files/LLVM/bin/clang.exe")
set(__CLANGXX_ABSOLUTE_PATH "C:/Program Files/LLVM/bin/clang++.exe")

################# C Compiler Configuration #################
set(CMAKE_C_COMPILER ${__CLANG_ABSOLUTE_PATH})
set(CMAKE_C_COMPILER_TARGET x86_64-apple-macosx10.15)
############################################################

################# C++ Compiler Configuration #################
set(CMAKE_CXX_COMPILER ${__CLANGXX_ABSOLUTE_PATH})
set(CMAKE_CXX_COMPILER_TARGET x86_64-apple-macosx10.15)
##############################################################

################# Objective-C Compiler Configuration #################
set(CMAKE_OBJC_COMPILER ${__CLANG_ABSOLUTE_PATH})
set(CMAKE_OBJC_COMPILER_TARGET x86_64-apple-macosx10.15)
######################################################################

################# Objective-C++ Compiler Configuration #################
set(CMAKE_OBJCXX_COMPILER ${__CLANGXX_ABSOLUTE_PATH})
set(CMAKE_OBJCXX_COMPILER_TARGET x86_64-apple-macosx10.15)
########################################################################

set(CMAKE_C_FLAGS "-target x86_64-apple-macosx10.15" CACHE STRING "" FORCE)
set(CMAKE_CXX_FLAGS "-target x86_64-apple-macosx10.15" CACHE STRING "" FORCE)
set(CMAKE_OBJC_FLAGS "-target x86_64-apple-macosx10.15" CACHE STRING "" FORCE)
set(CMAKE_OBJCXX_FLAGS "-target x86_64-apple-macosx10.15" CACHE STRING "" FORCE)

set(CMAKE_LINKER_TYPE LLD)

