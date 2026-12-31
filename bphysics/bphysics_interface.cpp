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

#include "box3d/base.h"
#include "box3d/box3d.h"
#include "box3d/constants.h"
#include "box3d/types.h"
#include "bphysics.h"
#include "cbphysicsinterface.h"
#include "dbg.h"
#include "interface.h"
#include "memalloc.h"
#include "vphysics_interface.h"

static CBPhysicsInterface s_BPhysicsInterface;
EXPOSE_SINGLE_INTERFACE(CBPhysicsInterface, IPhysics, VPHYSICS_INTERFACE_VERSION);

void CBPhysicsInterface::B3Log(const char *fmt)
{
    /// [samuelfzormeister]: let box3d send messages to the console...
    Msg("[bphysics][box3d]: %s\n", fmt);
}

void *CBPhysicsInterface::B3Alloc(size_t bytes, int32_t align)
{
    /// [samuelfzormeister]: allocate based on our API.
    return MemAlloc_AllocAligned(bytes, align);
}

void CBPhysicsInterface::B3Free(void *mem, size_t bytes)
{
    MemAlloc_FreeAligned(mem);
}

int CBPhysicsInterface::B3Assert(const char *condition, const char *fileName, int lineNumber)
{
    /// [samuelfzormeister]: assume that any ASSERT is bad and abort.
    Error("[bphysics][box3d] | ASSERT: %s @ %s:%d\n", condition, fileName, lineNumber);

    /// [samuelfzormeister]: we already handle it above.
    return 0;
}

InitReturnVal_t CBPhysicsInterface::Init()
{
    if (BaseClass::Init() != INIT_OK) {
        return INIT_FAILED;
    }

    /// [samuelfzormeister]: are we GLaDOS now?
    BPHYSICS_IXMSG("======== POWER UP INITIATED ========\n");

    b3SetLogFcn(&B3Log);
    b3SetAllocator(&B3Alloc, &B3Free);
    b3SetAssertFcn(&B3Assert);

    return INIT_OK;
}
