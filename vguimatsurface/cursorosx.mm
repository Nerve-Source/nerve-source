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

///
/// Cursor setting needs to be deferred to ObjC++ for AppKit...
///

#define DONT_DEFINE_BOOL
#include "vgui/cursor.h"

#import <AppKit/AppKit.h>

using namespace vgui;

void SetThemeCursorAppKit(HCursor cursor)
{
    switch (cursor) {
        case dc_arrow:
            [[NSCursor arrowCursor] set];
            break;
        case dc_ibeam:
            [[NSCursor IBeamCursor] set];
            break;
        case dc_crosshair:
            [[NSCursor crosshairCursor] set];
            break;
        case dc_up:
            [[NSCursor resizeUpCursor] set];
            break;
        case dc_sizenesw:
        case dc_sizens:
            [[NSCursor resizeUpDownCursor] set];
            break;
        case dc_sizewe:
            [[NSCursor resizeLeftRightCursor] set];
            break;
        case dc_sizeall:
            [[NSCursor contextualMenuCursor] set];
            break;
        case dc_no:
            [[NSCursor operationNotAllowedCursor] set];
            break;
        case dc_hand:
            [[NSCursor pointingHandCursor] set];
            break;
        default:
            break;
    }
}
