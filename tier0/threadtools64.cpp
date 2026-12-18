////////////////////////////////////////////////////////////////////
//  COPYRIGHT (C) 2026 SAMUEL ZORMEISTER, ALL RIGHTS RESERVED.
//
//  Redistribution and use in source and binary forms, with or without modification, 
//  are permitted provided that the following conditions are met:
//
//  1. Redistributions of source code must retain the above copyright notice, this list of conditions and the following disclaimer.
//
//  2. Redistributions in binary form must reproduce the above copyright notice, this list of conditions and 
//     the following disclaimer in the documentation and/or other materials provided with the distribution.
//
//  3. Neither the name of the copyright holder nor the names of its contributors may be used to 
//     endorse or promote products derived from this software without specific prior written permission.
//
//  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS “AS IS” AND ANY EXPRESS OR IMPLIED WARRANTIES,
//  INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
//  IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
//  (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
//  HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
//  ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
////////////////////////////////////////////////////////////////////

#include "tier0/platform.h"
#include "tier0/threadtools.h"

/// This file exists soley to implement functions that for some reason are not explicitly done in
/// either the header for threadtools or the C++ file for it.

#ifdef POSIX
#ifdef USE_INTRINSIC_INTERLOCKED

int64 ThreadInterlockedDecrement64(volatile int64 *p)
{
    return __sync_fetch_and_sub(p, 1);
}

int64 ThreadInterlockedExchangeAdd64(volatile int64 *p, int64 value) 
{
    return __sync_fetch_and_add(p, value);
}

int64 ThreadInterlockedIncrement64(volatile int64 *p)
{
    return __sync_fetch_and_add(p, 1);
}

#endif

#elif defined (_WIN64)

int64 ThreadInterlockedExchangeAdd64(volatile int64 *p, int64 value) 
{
    /// HALLELUJAH! MSVC SUPPORTS THIS!
    return _InterlockedExchangeAdd64(p, value);
}

#endif
