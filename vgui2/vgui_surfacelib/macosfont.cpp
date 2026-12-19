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

#include "vgui_surfacelib/ifontsurface.h"
#include "vgui_surfacelib/macosfont.h"

/*

    todo:

  "CmacOSFont::GetCharRGBA(wchar_t, int, int, unsigned char*)", referenced from:
      vtable for CBitmapFont in vgui_surfacelib.a[2](bitmapfont.cpp.o)
  "CmacOSFont::GetMaxCharWidth()", referenced from:
      vtable for CBitmapFont in vgui_surfacelib.a[2](bitmapfont.cpp.o)
  "CmacOSFont::SetAsActiveFont(CGContext*)", referenced from:
      vtable for CBitmapFont in vgui_surfacelib.a[2](bitmapfont.cpp.o)
  "CmacOSFont::GetHeightRequested()", referenced from:
      vtable for CBitmapFont in vgui_surfacelib.a[2](bitmapfont.cpp.o)
  "CmacOSFont::GetKernedCharWidth(wchar_t, wchar_t, wchar_t, float&, float&, float&)", referenced from:
      CFontManager::GetKernedCharWidth(unsigned long, wchar_t, wchar_t, wchar_t, float&, float&, float&) in vgui_surfacelib.a[5](fontmanager.cpp.o)
  "CmacOSFont::Create(char const*, int, int, int, int, int)", referenced from:
      vtable for CBitmapFont in vgui_surfacelib.a[2](bitmapfont.cpp.o)
  "CmacOSFont::IsValid()", referenced from:
      vtable for CBitmapFont in vgui_surfacelib.a[2](bitmapfont.cpp.o)
  "CmacOSFont::GetFlags()", referenced from:
      vtable for CBitmapFont in vgui_surfacelib.a[2](bitmapfont.cpp.o)
  "CmacOSFont::GetAscent()", referenced from:
      vtable for CBitmapFont in vgui_surfacelib.a[2](bitmapfont.cpp.o)
  "CmacOSFont::GetHeight()", referenced from:
      vtable for CBitmapFont in vgui_surfacelib.a[2](bitmapfont.cpp.o)
  "CmacOSFont::IsEqualTo(char const*, int, int, int, int, int)", referenced from:
      vtable for CBitmapFont in vgui_surfacelib.a[2](bitmapfont.cpp.o)
  "CmacOSFont::CmacOSFont()", referenced from:
      CFontManager::CreateOrFindWin32Font(char const*, int, int, int, int, int) in vgui_surfacelib.a[5](fontmanager.cpp.o)
  "CmacOSFont::CmacOSFont()", referenced from:
      CBitmapFont::CBitmapFont() in vgui_surfacelib.a[2](bitmapfont.cpp.o)
  "CmacOSFont::~CmacOSFont()", referenced from:
      CFontManager::ClearAllFonts() in vgui_surfacelib.a[5](fontmanager.cpp.o)
      CFontManager::CreateOrFindWin32Font(char const*, int, int, int, int, int) in vgui_surfacelib.a[5](fontmanager.cpp.o)
  "CmacOSFont::~CmacOSFont()", referenced from:
      CBitmapFont::CBitmapFont() in vgui_surfacelib.a[2](bitmapfont.cpp.o)
      CBitmapFont::~CBitmapFont() in vgui_surfacelib.a[2](bitmapfont.cpp.o)
  "typeinfo for CmacOSFont", referenced from:
      typeinfo for CBitmapFont in vgui_surfacelib.a[2](bitmapfont.cpp.o)
 */

/// [samuelfzormeister]: I doubt we need to do anything here.
CmacOSFont::CmacOSFont() {};

CmacOSFont::~CmacOSFont() {
    if (m_pFontReference) {
        CFRelease(m_pFontReference);
    }
}

bool CmacOSFont::Create(const char *windowsFontName, int tall, int weight, int blur, int scanlines, int flags) {

    /// [samuelfzormeister]: obligatory font setup...
    m_iFlags = flags;
    m_bUnderlined = (flags & FONTFLAG_UNDERLINE) != 0;
    m_bAntiAliased = (flags & FONTFLAG_ANTIALIAS) != 0;

    return false;
}

