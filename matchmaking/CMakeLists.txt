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

include(NerveTargetDefaults)
include(NerveAddGameLibrary)

# base library for Matchmaking.
add_library(matchmakingbase STATIC
    datacenter.cpp
    ds_searcher.cpp
    extkeyvalues.cpp
    leaderboards.cpp
    main.cpp
    match_searcher.cpp
    matchmakingqos.cpp
    matchsystem.cpp
    mm_dlc.cpp
    mm_events.cpp
    mm_extensions.cpp
    mm_framework.cpp
    mm_netmgr.cpp
    mm_netmsgcontroller.cpp
    mm_session_offline_custom.cpp
    mm_session_online_client.cpp
    mm_session_online_host.cpp
    mm_session_online_search.cpp
    mm_session_online_teamsearch.cpp
    mm_session.cpp
    mm_voice.cpp
    player.cpp
    playermanager.cpp
    searchmanager.cpp
    servermanager.cpp
    steam_apihook.cpp
    steam_datacenterjobs.cpp
    steam_lobbyapi.cpp
    sys_session.cpp
    x360_lobbyapi.cpp
    x360_netmgr.cpp
    x360_xlsp_cmd.cpp
)

nerve_target_defaults(matchmakingbase)

target_compile_definitions(matchmakingbase PRIVATE MATCHMAKING_DLL)

target_include_directories(matchmakingbase PRIVATE
    ${NERVE_SRCROOT}/common
    ${NERVE_SRCROOT}/gcsdk/steamextras
    ${NERVE_SRCROOT}/game/shared
)

target_compile_definitions(matchmakingbase PRIVATE 
    NO_STRING_T
    VECTOR
    NO_STEAM_GAMECOORDINATOR
    strncpy=use_Q_strncpy_instead
    _snprintf=use_Q_snprintf_instead
    PROTECTED_THINGS_ENABLE
    VERSION_SAFE_STEAM_API_INTERFACES
)

if (NERVE_PLATFORM_WINDOWS)
    set(MATCHMAKING_REQUIRED_LIBS 
        wsock32
        ws2_32
        wininet
    )
elseif (NERVE_PLATFORM_DARWIN)
    set(MATCHMAKING_REQUIRED_LIBS iconv)
endif()

nerve_add_game_library(matchmaking SHARED
    USE_STEAMWORKS YES
    LINK_LIBRARIES matchmakingbase tier2 tier3 mathlib ${MATCHMAKING_REQUIRED_LIBS}
    INCLUDE_DIRECTORIES ${NERVE_SRCROOT}/gcsdk/steamextras ${NERVE_SRCROOT}/common/xlast_portal2
    PREPROCESSOR_DEFINITIONS MATCHMAKING_DLL VERSION_SAFE_STEAM_API_INTERFACES
)
