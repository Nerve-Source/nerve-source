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

#ifndef IMOVIESYSTEM_H
#define IMOVIESYSTEM_H

#include "appframework/iappsystem.h"

///
/// MOVIESYSTEM:
///     A replacement for the Bink and AVI layers to provide an abstract and nice interface for the future.
///
///     The reason that we have our own public folder is to keep everything nice and separate from Valve's
///     original source code.
///

/// [samuelfzormeister]: should we prefix custom interfaces with Nerve?
#define MOVIESYSTEM_INTERFACE_VERSION "NerveMovieSystem001"

/// [samuelfzormeister]: For now, let's only handle AVIs and BIKs.
enum MovieFormat_t {
    MOVIE_FORMAT_INVALID,
    MOVIE_FORMAT_BIK,
    MOVIE_FORMAT_AVI,
};

typedef uintp MovieMaterial_t;

abstract_class IMovieSystem : public IAppSystem {

    /// [samuelfzormeister]: To make porting legacy code easier, we export similar interfaces to IBik and IAvi

    virtual MovieMaterial_t CreateMaterial(const char *pMaterialName, const char *pFileName, const char *pPathID, int flags = 0) = 0;
    virtual void DestroyMaterial(MovieMaterial_t hMaterial) = 0;



    /// [samuelfzormeister]: get codec support lmao.
    virtual bool IsFormatSupported(MovieFormat_t format) = 0;
};

#endif
