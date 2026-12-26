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
include(NerveLinkSteamworks)

#
# This entire CMake file is hot garbage and I hope that this engine
# burns in hell where it belongs for being such a monolithic mess.
#

set(ENGINE_BASE_SOURCES
    baseautocompletefilelist.cpp
    baseclient.cpp
    baseclientstate.cpp
    baseserver.cpp
    bitbuf_errorhandler.cpp
    blackbox.cpp
    buildnum.cpp
    changeframelist.cpp
    cheatcodes.cpp
    checksum_engine.cpp
    clockdriftmgr.cpp
    cl_rcon.cpp
    clientframe.cpp
    cmd.cpp
    cmodel.cpp
    cmodel_bsp.cpp
    cmodel_disp.cpp
    console.cpp
    common.cpp
    cvar.cpp
    decal_clip.cpp
    decals.cpp
    demobuffer.cpp
    demofile.cpp
    devshotgenerator.cpp
    disp.cpp
    disp_defs.cpp
    disp_helpers.cpp
    disp_interface.cpp
    disp_mapload.cpp
    download.cpp
    downloadlistgenerator.cpp
    downloadthread.cpp
    dt.cpp
    dt_common_eng.cpp
    dt_encode.cpp
    dt_instrumentation.cpp
    dt_instrumentation_server.cpp
    dt_localtransfer.cpp
    dt_recv_decoder.cpp
    dt_recv_eng.cpp
    dt_send_eng.cpp
    dt_stack.cpp
    dt_test.cpp
    enginesingleuserfilter.cpp
    enginesoundserver.cpp
    enginestats.cpp
    enginethreads.cpp
    enginetrace.cpp
    filesystem_engine.cpp
    filetransfermgr.cpp
    gameeventmanager.cpp
    gameeventmanagerold.cpp
    gameeventtransmitter.cpp
    gametrace_engine.cpp
    hltvclient.cpp
    hltvclientstate.cpp
    hltvdemo.cpp
    hltvserver.cpp
    hltvtest.cpp
    host.cpp
    host_cmd.cpp
    host_listmaps.cpp
    host_phonehome.cpp
    host_state.cpp
    imagepacker.cpp
    initmathlib.cpp
    keys.cpp
    localnetworkbackdoor.cpp
    mapreslistgenerator.cpp
    materialproxyfactory.cpp
    mem_fgets.cpp
    mod_vis.cpp
    modelinfo.cpp
    netconsole.cpp
    net_chan.cpp
    net_support.cpp
    net_synctags.cpp
    net_ws.cpp
    net_ws_queued_packet_sender.cpp
    net_steamsocketmgr.cpp
    networkstringtable.cpp
    networkstringtableclient.cpp
    networkstringtableitem.cpp
    networkstringtableserver.cpp
    packed_entity.cpp
    pure_server.cpp
    pr_edict.cpp
    precache.cpp
    quakedef.cpp
    randomstream.cpp
    replay.cpp
    replayclient.cpp
    replaydemo.cpp
    replayhistorymanager.cpp
    replayserver.cpp
    gl_draw.cpp
    gl_rsurf.cpp
    gl_shader.cpp
    l_studio.cpp
    matsys_interface.cpp
    modelloader.cpp
    occlusionsystem.cpp
    paint.cpp
    r_decal.cpp
    r_efx.cpp
    rpt_engine.cpp
    servermsghandler.cpp
    singleplayersharedmemory.cpp
    snd_io.cpp
    sound_shared.cpp
    spatialpartition.cpp
    staticpropmgr.cpp
    sv_client.cpp
    sv_ents_write.cpp
    sv_filter.cpp
    sv_framesnapshot.cpp
    sv_ipratelimit.cpp
    sv_log.cpp
    sv_main.cpp
    sv_master.cpp
    sv_master_legacy.cpp
    sv_packedentities.cpp
    sv_plugin.cpp
    sv_precache.cpp
    sv_rcon.cpp
    sv_redirect.cpp
    sv_remoteaccess.cpp
    sv_steamauth.cpp
    sv_uploaddata.cpp
    sv_uploadgamestats.cpp
    sys_dll.cpp
    sys_dll2.cpp
    sys_engine.cpp
    testscriptmgr.cpp
    traceinit.cpp
    tmessage.cpp
    vengineserver_impl.cpp
    voiceserver_impl.cpp
    vprof_engine.cpp
    vprof_record.cpp
    xboxsystem.cpp
    world.cpp
    zone.cpp

    audio/private/mpaheader.cpp
    audio/private/mpafile.cpp
    audio/private/snd_mp3_source.cpp
    audio/private/snd_stubs.cpp
    audio/private/snd_wave_mixer_mp3.cpp
    audio/private/vbrheader.cpp
    audio/private/voice_sound_engine_interface.cpp
    audio/private/voice_wavefile.cpp
    audio/private/voice.cpp
    audio/private/vox.cpp

    ${NERVE_PUBLICROOT}/blockingudpsocket.cpp
    ${NERVE_PUBLICROOT}/bsptreedata.cpp
    ${NERVE_PUBLICROOT}/builddisp.cpp
    ${NERVE_PUBLICROOT}/collisionutils.cpp
    ${NERVE_PUBLICROOT}/crtmemdebug.cpp
    ${NERVE_PUBLICROOT}/disp_common.cpp
    ${NERVE_PUBLICROOT}/disp_powerinfo.cpp
    ${NERVE_PUBLICROOT}/dispcoll_common.cpp
    ${NERVE_PUBLICROOT}/dt_recv.cpp
    ${NERVE_PUBLICROOT}/dt_send.cpp
    ${NERVE_PUBLICROOT}/dt_utlvector_common.cpp
    ${NERVE_PUBLICROOT}/dt_utlvector_recv.cpp
    ${NERVE_PUBLICROOT}/dt_utlvector_send.cpp
    ${NERVE_PUBLICROOT}/editor_sendcommand.cpp
    ${NERVE_PUBLICROOT}/filesystem_helpers.cpp
    ${NERVE_PUBLICROOT}/filesystem_init.cpp
    ${NERVE_PUBLICROOT}/lumpfiles.cpp
    ${NERVE_PUBLICROOT}/networkvar.cpp
    ${NERVE_PUBLICROOT}/phonemeconverter.cpp
    ${NERVE_PUBLICROOT}/registry.cpp
    ${NERVE_PUBLICROOT}/scratchpad3d.cpp
    ${NERVE_PUBLICROOT}/sentence.cpp
    ${NERVE_PUBLICROOT}/studio.cpp
    ${NERVE_PUBLICROOT}/vallocator.cpp

    ${NERVE_SRCROOT}/common/language.cpp
    ${NERVE_SRCROOT}/common/netmessages.cpp
    ${NERVE_SRCROOT}/common/sourceappinfo.cpp
    ${NERVE_SRCROOT}/common/steamid.cpp
    ${NERVE_SRCROOT}/common/randoverride.cpp
)

set(ENGINE_CLIENT_SOURCES
    brushbatchrender.cpp
    buildcubemaps.cpp
    buildmodelforworld.cpp
    bugreporter.cpp
    cbenchmark.cpp
    cdll_engine_int.cpp
    client.cpp
    cl_bounded_cvars.cpp
    cl_demo.cpp
    cl_demoaction.cpp
    cl_demoaction_types.cpp
    cl_demoactioneditors.cpp
    cl_demoactionmanager.cpp
    cl_demoeditorpanel.cpp
    cl_demosmootherpanel.cpp
    cl_demouipanel.cpp
    cl_entityreport.cpp
    cl_ents_parse.cpp
    cl_foguipanel.cpp
    cl_localnetworkbackdoor.cpp
    cl_main.cpp
    cl_parse_event.cpp
    cl_pluginhelpers.cpp
    cl_pred.cpp
    cl_splitscreen.cpp
    cl_steamauth.cpp
    cl_texturelistpanel.cpp
    cl_txviewpanel.cpp
    colorcorrectionpanel.cpp
    debug_leafvis.cpp
    debugoverlay.cpp
    enginesoundclient.cpp
    enginetool.cpp
    engsoundservice.cpp
    gl_drawlights.cpp
    gl_lightmap.cpp
    gl_matsysiface.cpp
    gl_rlight.cpp
    gl_rmain.cpp
    gl_rmisc.cpp
    gl_screen.cpp
    gl_warp.cpp
    host_saverestore.cpp
    loadscreenupdate.cpp
    lightcache.cpp
    overlay.cpp
    r_areaportal.cpp
    r_linefile.cpp
    saverestore_filesystem_passthrough.cpp
    saverestore_filesystem.cpp
    shadowmgr.cpp
    sys_getmodes.cpp
    sys_mainwind.cpp
    toolframework.cpp
    vgui_askconnectpanel.cpp
    vgui_watermark.cpp
    view.cpp

    audio/private/snd_dev_common.cpp
    audio/private/snd_dma.cpp
    audio/private/snd_dsp.cpp
    audio/private/snd_mixgroups.cpp
    audio/private/snd_mix.cpp
    audio/private/snd_op_sys/sos_system.cpp
    audio/private/snd_op_sys/sos_entry_match_system.cpp
    audio/private/snd_op_sys/sos_op.cpp
    audio/private/snd_op_sys/sos_op_block_entry.cpp
    audio/private/snd_op_sys/sos_op_convar.cpp
    audio/private/snd_op_sys/sos_op_dashboard.cpp
    audio/private/snd_op_sys/sos_op_delta.cpp
    audio/private/snd_op_sys/sos_op_distant_dsp.cpp
    audio/private/snd_op_sys/sos_op_entry_time.cpp
    audio/private/snd_op_sys/sos_op_entity_info.cpp
    audio/private/snd_op_sys/sos_op_falloff.cpp
    audio/private/snd_op_sys/sos_op_filters.cpp
    audio/private/snd_op_sys/sos_op_iterate_merge_speakers.cpp
    audio/private/snd_op_sys/sos_op_map_name.cpp
    audio/private/snd_op_sys/sos_op_math.cpp
    audio/private/snd_op_sys/sos_op_mixer.cpp
    audio/private/snd_op_sys/sos_op_mixlayer.cpp
    audio/private/snd_op_sys/sos_op_occlusion.cpp
    audio/private/snd_op_sys/sos_op_opvar.cpp
    audio/private/snd_op_sys/sos_op_output.cpp
    audio/private/snd_op_sys/sos_op_platform.cpp
    audio/private/snd_op_sys/sos_op_player_info.cpp
    audio/private/snd_op_sys/sos_op_pos_vec8.cpp
    audio/private/snd_op_sys/sos_op_source_info.cpp
    audio/private/snd_op_sys/sos_op_spatialize.cpp
    audio/private/snd_op_sys/sos_op_start_entry.cpp
    audio/private/snd_op_sys/sos_op_stop_entry.cpp
    audio/private/snd_op_sys/sos_op_sys_time.cpp
    audio/private/snd_op_sys/sos_op_tracks.cpp
    audio/private/snd_op_sys/sos_op_util.cpp
    audio/private/snd_sentence_mixer.cpp
    audio/private/snd_wave_data.cpp
    audio/private/snd_wave_mixer.cpp
    audio/private/snd_wave_mixer_adpcm.cpp
    audio/private/snd_wave_source.cpp
    audio/private/snd_wave_temp.cpp
    audio/private/snd_win.cpp
    audio/private/voice_gain.cpp

    perfuipanel.cpp
    vgui_basepanel.cpp
    vgui_baseui_interface.cpp
    vgui_budgetpanel.cpp
    vgui_debugsystempanel.cpp
    vgui_drawtreepanel.cpp
    vgui_helpers.cpp
    vgui_texturebudgetpanel.cpp
    vgui_vprofgraphpanel.cpp
    vgui_vprofpanel.cpp

    ${NERVE_PUBLICROOT}/vgui_controls/vgui_controls.cpp
    ${NERVE_PUBLICROOT}/xzip.cpp
    ${NERVE_PUBLICROOT}/xunzip.cpp

    ${NERVE_SRCROOT}/common/vgui/vgui_basebudgetpanel.cpp
    ${NERVE_SRCROOT}/common/vgui/vgui_budgetbargraphpanel.cpp
    ${NERVE_SRCROOT}/common/vgui/vgui_budgethistorypanel.cpp
    ${NERVE_SRCROOT}/common/vgui/vgui_budgetpanelshared.cpp
)

if (NERVE_PLATFORM_LINUX)
    list(APPEND ENGINE_BASE_SOURCES sys_linuxwind.cpp)
endif()

if (NERVE_PLATFORM_DARWIN OR NERVE_PLATFORM_LINUX)
    list(APPEND ENGINE_BASE_SOURCES 
        audio/private/voice_mixer_controls_openal.cpp
        audio/private/voice_record_openal.cpp
    )
endif()


if (NERVE_PLATFORM_DARWIN)
    list(APPEND ENGINE_BASE_SOURCES 
        audio/private/snd_dev_openal.cpp
        audio/private/snd_dev_mac_audioqueue.cpp
        audio/private/voice_record_mac_audioqueue.cpp
    )
endif()

if (NERVE_PLATFORM_POSIX)
    list(APPEND ENGINE_BASE_SOURCES 
        audio/private/snd_posix.cpp
    )
endif()

if (NERVE_ENABLE_SDL)
    list(APPEND ENGINE_BASE_SOURCES 
        audio/private/snd_dev_sdl.cpp
    )
endif()

if (NERVE_PLATFORM_WINDOWS)
    list(APPEND ENGINE_BASE_SOURCES 
        audio/private/snd_dev_direct.cpp
        audio/private/snd_dev_wave.cpp
        audio/private/voice_mixer_controls.cpp
        audio/private/voice_record_dsound.cpp
        audio/private/windows_audio.cpp
    )
endif()


set(ENGINE_DEDICATED_SOURCES
    cl_null.cpp
)

add_library(engine SHARED
    ${ENGINE_BASE_SOURCES}
    ${ENGINE_CLIENT_SOURCES}
)

nerve_target_defaults(engine)

target_link_libraries(engine PRIVATE
    appframework
    bitmap
    dmxloader
    matsys_controls
    tier2
    tier3
    videocfg
    vtf
    vgui_controls
    bzip2
    jpeglib
    mathlib
)

nerve_link_steamworks(engine)

if (NERVE_ENABLE_SDL)
    target_link_libraries(engine PRIVATE SDL2)
endif()

if (NERVE_PLATFORM_WINDOWS)
    target_link_libraries(engine PRIVATE
        dinput8
        dsound
        dxguid
        winmm
        wsock32
        ws2_32
        wininet
        vfw32
        Rpcrt4
        Iphlpapi
    )
endif()

nerve_link_steamworks(engine)

target_compile_definitions(engine PRIVATE
    USE_CONVARS
    VOICE_OVER_IP
    BUMPMAP
    __USEA3D
    __ADD_EAX_
    ENGINE_DLL
    PROTECTED_THINGS_ENABLE
    USE_BREAKPAD_HANDLER
    VERSION_SAFE_STEAM_API_INTERFACES
)

target_include_directories(engine PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_CURRENT_LIST_DIR}/audio
    ${CMAKE_CURRENT_LIST_DIR}/audio/public
    ${CMAKE_CURRENT_LIST_DIR}/audio/private
    ${CMAKE_CURRENT_LIST_DIR}/audio/private/snd_op_sys
)

if (portal2 IN_LIST NERVE_ENABLE_GAMES)
    target_compile_definitions(engine PRIVATE 
        PORTAL2
        PORTAL2_PUZZLEMAKER
    )
endif()
