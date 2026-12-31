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

#ifndef CBPHYSICSOBJECT_H
#define CBPHYSICSOBJECT_H

#include "appframework/iappsystem.h"
#include "bphysics.h"

class CBPhysicsInterface : public CTier1AppSystem<IPhysics> {
    typedef CTier1AppSystem<IPhysics> BaseClass;

public:
    IPhysicsEnvironment *CreateEnvironment() override;

    void DestroyEnvironment(IPhysicsEnvironment *) override;

    IPhysicsEnvironment *GetActiveEnvironmentByIndex(int index) override;

    IPhysicsObjectPairHash *CreateObjectPairHash() override;

    void DestroyObjectPairHash(IPhysicsObjectPairHash *pHash) override;

    IPhysicsCollisionSet *FindOrCreateCollisionSet(unsigned int id,
                                                 int maxElementCount) override;

    IPhysicsCollisionSet *FindCollisionSet(unsigned int id) override;

    void DestroyAllCollisionSets() override;

    void *QueryInterface(const char *pInterfaceName) override;
    InitReturnVal_t Init() override;

    static void B3Log(const char *fmt);
    static void *B3Alloc(size_t bytes, int32_t align);
    static void B3Free(void *mem, size_t bytes);
    static int B3Assert(const char *condition, const char *fileName, int lineNumber);
};

#define BPHYSICS_IXMSG(...) BPHSYICS_FMSG(CBPhysicsInterface, __VA_ARGS__)

#endif 
