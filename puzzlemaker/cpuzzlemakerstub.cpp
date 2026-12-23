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

#include "cpuzzlemaker.h"

static CPuzzleMaker s_CPuzzleMaker;
IPuzzleMaker * g_pPuzzleMaker = &s_CPuzzleMaker;

CPuzzleMaker::CPuzzleMaker()
{
    m_sPuzzleFileInfo = {
        "executing crilex",
        "vague description",
        "sector13_epilogue",
        "map_file_name",
        "screenshot_file_name",
        "steamid_path",
        0,
        0,
        0,
        false,  /// [samuelfzormeister]: how do i know if its even a co-op chamber? gui?
      };
}

void CPuzzleMaker::Connect(IFileSystem *pFullFileSystem, 
    IVEngineClient *pEngine, IMaterialSystem *pMaterials, 
    CGlobalVarsBase *pGlobals, IMDLCache *pMDLCache, 
    IVModelInfoClient *pModelInfo, IVModelRender *pModelRender, 
    IStudioRender *pStudioRender, vgui::ISurface *pVGuiSurface, 
    vgui::IInput *pVGuiInput, vgui::IVGUILocalize *pVGuiLocalize, 
    IProcessUtils *pProcessUtils, ICvar *pCVar, 
    IGameEventManager2 *pGameEventManager)
{
    Msg("CPuzzleMaker::Connect(%p) --- Welcome to the Aperture Science Computer Aided Enrichment Center.", this);
    Msg("CPuzzleMaker::Connect(%p) --- We are currently experiencing technical difficulties, due to circumstances of potentially apocalyptic significance beyond our control.", this);

    m_pFullFileSystem = pFullFileSystem;
    m_pEngineClient = pEngine;
    m_pMaterialSystem = pMaterials;
    m_pGlobalVarsBase = pGlobals;
    m_pMDLCache = pMDLCache;
}

void CPuzzleMaker::ApplySchemeSettings(vgui::IScheme *pScheme)
{
    /// [samuelfzormeister]: no idea what this does.
}
