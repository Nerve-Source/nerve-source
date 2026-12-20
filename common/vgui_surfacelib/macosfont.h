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

#ifndef MACOSFONT_H
#define MACOSFONT_H

#include "utlrbtree.h"
#include "utlsymbol.h"
#include "tier1/strtools.h"
#include "tier1/utlstring.h"
#include <tier0/memdbgoff.h>
#include <CoreText/CoreText.h>
#include <CoreGraphics/CoreGraphics.h>
#include <tier0/memdbgon.h>

///
/// This makes use of CoreText, which is an API seen starting from
/// Mac OS X Leopard, which really makes you question why the old
/// Carbon APIs were in use. CoreText was always usable in 32-bit land...
///

class CmacOSFont 
{
public:
    CmacOSFont();
    ~CmacOSFont();

    virtual bool Create(const char *windowsFontName, int tall, int weight, int blur, int scanlines, int flags);
    virtual void GetCharRGBA(wchar_t ch, int rgbaWide, int rgbaTall, unsigned char *rgba);
    virtual bool IsEqualTo(const char *name, int tall, int weight, int blur, int scanlines, int flags);
    virtual bool IsValid();
    virtual void GetCharABCWidths(int ch, int &a, int &b, int &c);
    virtual void SetAsActiveFont(CGContextRef cgContext);
    virtual int GetHeight();
    virtual int GetHeightRequested();
    virtual int GetAscent();
    virtual int GetMaxCharWidth();
    virtual int GetFlags();

    virtual bool GetUnderlined() { return m_bUnderlined; }

    const char *GetName() { return m_szName.String(); }

    const char *GetFamilyName() { return NULL; }

    virtual int GetWeight() { return m_iWeight; }

    void GetKernedCharWidth(wchar_t ch, wchar_t chBefore, wchar_t chAfter, float &wide, float &abcA, float &abcC);

    /// [samuelfzormeister]: Some layout semantics need to match...
protected:
    CUtlString m_szName;
    int m_iTall;
    int m_iWeight;
    int m_iFlags;
    bool m_bAntiAliased;
    bool m_bRotary;
    bool m_bAdditive;
    int m_iDropShadowOffset;
    bool m_bUnderlined;
    int m_iOutlineSize;
    int m_iHeight;
    int m_iMaxCharWidth;
    int m_iAscent;
    int m_iDescent;
    int m_iScanLines;
    int m_iBlur;
    float *m_pGaussianDistribution;

private:
    CTFontRef m_pFontReference;
    CGFontRef m_pCGFontReference;
    CGContextRef m_CGContext;
    uint8 *m_pCGScratchMem;

    /// [samuelfzormeister]: cache cg glyph...?
    struct char_cgglyph_t {
        wchar_t chr;
        CGGlyph glyph;
    };

};

#endif // MACOSFONT_H
