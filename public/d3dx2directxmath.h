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

#ifndef D3DX2DIRECTXMATH_H
#define D3DX2DIRECTXMATH_H

#include "tier0/platform.h"
#include "tier0/dbg.h"

///
/// [samuelfzormeister]:    Having to still use D3DX and the legacy SDK is an unnecessary burden.
///                         It would be much more efficient if I removed everything involving
///                         pointers, but I have not the patience for such a task.
///
///                         I am hoping that the compiler is able to see this fuckery and optimise.
///
///                         This file contains the bare minimum hacks and stubs to get the DirectX 9 subsystem
///                         to function.
///

#if USE_DIRECTXMATH == 1
/// [samuelfzormeister]: 'modernise the codebase' they said.
#include "DirectXMath.h"

using namespace DirectX;

/// [samuelfzormeister]: what the fuck man why can't i compare the two matrices in directxmath
FORCEINLINE bool XMMatrixEqual(FXMMATRIX m1, FXMMATRIX m2)
{
    return XMVector4Equal(m1.r[0], m2.r[0]) &&
           XMVector4Equal(m1.r[1], m2.r[1]) &&
           XMVector4Equal(m1.r[2], m2.r[2]) &&
           XMVector4Equal(m1.r[3], m2.r[3]);
}


/// [samuelfzormeister]: define our required types here...
struct D3DXMATRIX : public XMFLOAT4X4 {
    const D3DXMATRIX operator*(const D3DXMATRIX &in) {
        D3DXMATRIX res;
        XMStoreFloat4x4(&res, XMLoadFloat4x4(this) * XMLoadFloat4x4(&in));
        return res;
    }

    operator float *() { return &_11; }
    operator const float *() { return &_11; }

    float &operator[](int index) {
        /// [samuelfzormeister]: bit hack
        int column = (index & 3);
        int row = index / 4;

        Assert(index >= 4);
        Assert(row >= 4);

        return m[row][column];
    };

    bool operator==(const D3DXMATRIX &v) {
        XMMATRIX mat1 = XMLoadFloat4x4(this);
        XMMATRIX mat2 = XMLoadFloat4x4(&v);

        return XMMatrixEqual(mat1, mat2);
    };

    bool operator!=(const D3DXMATRIX &v) { return !(*this == v); }
};

/// [samuelfzormeister]: would it be just easier to containerise.

struct D3DXPLANE : public XMFLOAT4 {
    D3DXPLANE() : XMFLOAT4() {};
    D3DXPLANE(float _x, float _y, float _z, float _w) : XMFLOAT4(_x, _y, _z, _w) {};

    float &operator[](int index) {
        switch (index) {
            case 0:
                return x;
            case 1:
                return y;
            case 2:
                return z;
            case 3:
                return w;
        }

        /// [samuelfzormeister]: ILLEGAL
        DebuggerBreak();
    }

    bool operator==(const D3DXPLANE &plane) {
        if (x == plane.x &&
            y == plane.y &&
            z == plane.z &&
            w == plane.w) {
            return true;
        } else {
            return false;
        }
    }

    bool operator!=(const D3DXPLANE &plane) { return !(*this == plane); }

    operator float *() { return &x; }
    operator const float *() { return &x; }
};

struct D3DXVECTOR2 : public XMFLOAT2 {
    D3DXVECTOR2() : XMFLOAT2() {};
    D3DXVECTOR2(float _x, float _y) : XMFLOAT2(_x, _y) {};

    float &operator[](int index) {
        switch (index) {
            case 0:
                return x;
            case 1:
                return y;
        }

        /// [samuelfzormeister]: ILLEGAL
        DebuggerBreak();
    }

    bool operator==(const D3DXVECTOR2 &v) {
        if (x == v.x &&
            y == v.y) {
            return true;
        } else {
            return false;
        }
    }
};

struct D3DXVECTOR3 : public XMFLOAT3 {
    D3DXVECTOR3() : XMFLOAT3() {};
    D3DXVECTOR3(float _x, float _y, float _z) : XMFLOAT3(_x, _y, _z) {};

    float &operator[](int index) {
        switch (index) {
            case 0:
                return x;
            case 1:
                return y;
            case 2:
                return z;
        }

        /// [samuelfzormeister]: ILLEGAL
        DebuggerBreak();
    }

    bool operator==(const D3DXVECTOR3 &v) {
        if (x == v.x &&
            y == v.y &&
            z == v.z) {
            return true;
        } else {
            return false;
        }
    }

    operator float *() { return &x; }
    operator const float *() { return &x; }
};

struct D3DXVECTOR4 : public XMFLOAT4 {
    D3DXVECTOR4() : XMFLOAT4() {};
    D3DXVECTOR4(float _x, float _y, float _z, float _w) : XMFLOAT4(_x, _y, _z, _w) {};

    float &operator[](int index) {
        switch (index) {
            case 0:
                return x;
            case 1:
                return y;
            case 2:
                return z;
            case 3:
                return w;
        }

        /// [samuelfzormeister]: ILLEGAL
        DebuggerBreak();
    }

    bool operator==(const D3DXVECTOR4 &v) {
        if (x == v.x &&
            y == v.y &&
            z == v.z &&
            w == v.w) {
            return true;
        } else {
            return false;
        }
    }
};

FORCEINLINE D3DXVECTOR3 *D3DXVec3Cross(D3DXVECTOR3 *pOut, const D3DXVECTOR3 *pV1, const D3DXVECTOR3 *pV2)
{
    XMVECTOR v1 = XMLoadFloat3(pV1);
    XMVECTOR v2 = XMLoadFloat3(pV2);
    XMVECTOR out = XMVector3Cross(v1, v2);
    XMStoreFloat3(pOut, out);
    return pOut;
}


FORCEINLINE float D3DXVec3Dot(const D3DXVECTOR3 *pV1, const D3DXVECTOR3 *pV2)
{
    float res;
    XMVECTOR v1 = XMLoadFloat3(pV1);
    XMVECTOR v2 = XMLoadFloat3(pV2);
    XMVECTOR v = XMVector3Cross(v1, v2);
    XMStoreFloat(&res, v);
    return res;
}

FORCEINLINE D3DXVECTOR3 *D3DXVec3Subtract(D3DXVECTOR3 *pOut, const D3DXVECTOR3 *pV1, const D3DXVECTOR3 *pV2)
{
    XMVECTOR v1 = XMLoadFloat3(pV1);
    XMVECTOR v2 = XMLoadFloat3(pV2);
    XMVECTOR out = XMVectorSubtract(v1, v2);
    XMStoreFloat3(pOut, out);
    return pOut;
}

FORCEINLINE D3DXVECTOR3 *D3DXVec3TransformCoord(D3DXVECTOR3 *pOut, const D3DXVECTOR3 *pV, const D3DXMATRIX *pM)
{
    XMVECTOR vec = XMLoadFloat3(pV);
    XMMATRIX mat = XMLoadFloat4x4(pM);
    vec = XMVector3TransformCoord(vec, mat);
    XMStoreFloat3(pOut, vec);
    return pOut;
}

FORCEINLINE D3DXVECTOR3 *D3DXVec3Normalize(D3DXVECTOR3 *pOut, const D3DXVECTOR3 *pV)
{
    XMVECTOR vec = XMLoadFloat3(pV);
    vec = XMVector3Normalize(vec);
    XMStoreFloat3(pOut, vec);
    return pOut;
}

FORCEINLINE D3DXVECTOR3 *D3DXVec3Transform(D3DXVECTOR3 *pOut, const D3DXVECTOR3 *pV, const D3DXMATRIX *pM)
{
    XMVECTOR vec = XMLoadFloat3(pV);
    XMMATRIX mat = XMLoadFloat4x4(pM);
    vec = XMVector3Transform(vec, mat);
    XMStoreFloat3(pOut, vec);
    return pOut;
}

FORCEINLINE D3DXVECTOR4 *D3DXVec4Normalize(D3DXVECTOR4 *pOut, const D3DXVECTOR4 *pV)
{
    XMVECTOR vec = XMLoadFloat4(pV);
    vec = XMVector4Normalize(vec);
    XMStoreFloat4(pOut, vec);
    return pOut;
}

FORCEINLINE D3DXVECTOR4 *D3DXVec4Transform(D3DXVECTOR4 *pOut, const D3DXVECTOR4 *pV, const D3DXMATRIX *pM)
{
    XMVECTOR vec = XMLoadFloat4(pV);
    XMMATRIX mat = XMLoadFloat4x4(pM);
    vec = XMVector4Transform(vec, mat);
    XMStoreFloat4(pOut, vec);
    return pOut;
}

/// [samuelfzormeister]: D3DXMATRIX conversions go here.

FORCEINLINE D3DXMATRIX * D3DXMatrixIdentity(D3DXMATRIX *pOut)
{
    XMStoreFloat4x4(pOut, XMMatrixIdentity());
    return pOut;
}

FORCEINLINE D3DXMATRIX * D3DXMatrixInverse(D3DXMATRIX *pOut, float *pDeterminant, const D3DXMATRIX *pM)
{
    XMVECTOR vec = XMLoadFloat(pDeterminant);
    XMMATRIX mat = XMLoadFloat4x4(pM);
    XMStoreFloat4x4(pOut, XMMatrixInverse(&vec, mat));
    return pOut;
}

FORCEINLINE D3DXMATRIX * D3DXMatrixMultiply(D3DXMATRIX *pOut, const D3DXMATRIX *pM1,  const D3DXMATRIX *pM2)
{
    XMMATRIX mat1 = XMLoadFloat4x4(pM1);
    XMMATRIX mat2 = XMLoadFloat4x4(pM2);
    XMStoreFloat4x4(pOut, XMMatrixMultiply(mat1, mat2));
    return pOut;
}

FORCEINLINE D3DXMATRIX *D3DXMatrixOrthoOffCenterRH(D3DXMATRIX *pOut, float l, float r, float b, float t, float zn, float zf)
{
    XMStoreFloat4x4(pOut,XMMatrixOrthographicOffCenterRH(l, r, b, t, zn, zf));
    return pOut;
}

FORCEINLINE D3DXMATRIX *D3DXMatrixPerspectiveOffCenterRH(D3DXMATRIX *pOut, float l, float r, float b, float t, float zn, float zf)
{
    XMStoreFloat4x4(pOut,XMMatrixPerspectiveOffCenterRH(l, r, b, t, zn, zf));
    return pOut;
}

FORCEINLINE D3DXMATRIX *D3DXMatrixPerspectiveRH(D3DXMATRIX *pOut, float w, float h, float zn, float zf)
{
    XMStoreFloat4x4(pOut,XMMatrixPerspectiveRH(w, h, zn, zf));
    return pOut;
}

FORCEINLINE D3DXMATRIX * D3DXMatrixTranspose(D3DXMATRIX *pOut, const D3DXMATRIX *pM)
{
    XMMATRIX mat = XMLoadFloat4x4(pM);
    XMStoreFloat4x4(pOut, XMMatrixTranspose(mat));
    return pOut;
}

FORCEINLINE D3DXMATRIX * D3DXMatrixTranslation(D3DXMATRIX *pOut, float x, float y, float z)
{
    XMStoreFloat4x4(pOut, XMMatrixTranslation(x, y, z));
    return pOut;
}

FORCEINLINE D3DXPLANE *D3DXPlaneTransform(D3DXPLANE *pOut, const D3DXPLANE *pP, const D3DXMATRIX *pM)
{
    XMVECTOR vec = XMLoadFloat4(pP);
    XMMATRIX mat = XMLoadFloat4x4(pM);
    vec = XMPlaneTransform(vec, mat);
    XMStoreFloat4(pOut, vec);
    return pOut;
}

FORCEINLINE D3DXPLANE *D3DXPlaneNormalize(D3DXPLANE *pOut, const D3DXPLANE *pP)
{
    XMVECTOR vec = XMLoadFloat4(pP);
    vec = XMPlaneNormalize(vec);
    XMStoreFloat4(pOut, vec);
    return pOut;
}

#else
/// [samuelfzormeister]: i believe togl has its own?
#include "d3dx9.h"
#endif


#endif
