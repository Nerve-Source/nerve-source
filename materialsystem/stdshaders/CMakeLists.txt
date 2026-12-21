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

######################## stdshader_dx9 ########################

add_library(stdshader_dx9 SHARED
    aftershock.cpp
    aftershock_helper.cpp
    accumbuff4sample.cpp
    accumbuff5sample.cpp
    basevsshader.cpp
    bik_dx90.cpp
    black.cpp
    bloom.cpp
    blurfilterx.cpp
    blurfiltery.cpp
    bufferclearobeystencil_dx9.cpp
    cable_dx9.cpp
    cloak.cpp
    cloak_blended_pass_helper.cpp
    cloak_dx9_helper.cpp
    colorcorrection.cpp
    debugmrttexture.cpp
    debugtextureview.cpp
    decalmodulate_dx9.cpp
    depthoffield_dx9.cpp
    depthwrite.cpp
    downsample.cpp
    downsample_nohdr.cpp
    engine_post_dx9.cpp
    emissive_scroll_blended_pass_helper.cpp
    eye_refract.cpp
    eye_refract_helper.cpp
    eyes_dx8_dx9_helper.cpp
    eyes_dx9.cpp
    eyeglint_dx9.cpp
    filmgrain.cpp
    filmdust.cpp
    flesh_interior_blended_pass_helper.cpp
    floatcombine.cpp
    floatcombine_autoexpose.cpp
    floattoscreen.cpp
    floattoscreen_vanilla.cpp
    gamecontrols.cpp
    hdrcombineto16bit.cpp
    hdrselectrange.cpp
    hsl_filmgrain_pass1.cpp
    hsl_filmgrain_pass2.cpp
    hsv.cpp
    introscreenspaceeffect.cpp
    lightmappedgeneric_dx9.cpp
    lightmappedgeneric_dx9_helper.cpp
    lightmappedpaint_dx9_helper.cpp
    lightmappedreflective.cpp
    modulate_dx9.cpp
    motion_blur_dx9.cpp
    object_motion_blur_dx9.cpp
    occlusion_dx9.cpp
    paintblob_dx9.cpp
    paintblob_helper.cpp
    particlelitgeneric_dx9.cpp
    particlelitgeneric_dx9_helper.cpp
    particlesphere_dx9.cpp
    phong_dx9_helper.cpp
    portal.cpp
    portalstaticoverlay.cpp
    portal_refract.cpp
    portal_refract_helper.cpp
    proto_ice.cpp
    proto_ice_helper.cpp
    prototype.cpp
    prototype_helper.cpp
    refract.cpp
    refract_dx9_helper.cpp
    sample4x4.cpp
    sample4x4_blend.cpp
    screenspace_general.cpp
    shadow.cpp
    shadowbuild_dx9.cpp
    shadowmodel_dx9.cpp
    shatteredglass.cpp
    showz.cpp
    solidenergy_dx9.cpp
    solidenergy_dx9_helper.cpp
    sky_hdr_dx9.cpp
    splinerope.cpp
    sprite_dx9.cpp
    spritecard.cpp
    teeth.cpp
    treeleaf.cpp
    unlitgeneric_dx9.cpp
    unlittwotexture_dx9.cpp
    vertexlitgeneric_dx9.cpp
    vertexlitgeneric_dx9_helper.cpp
    volume_clouds.cpp
    volume_clouds_helper.cpp
    vortwarp_dx9.cpp
    water.cpp
    windowimposter_dx90.cpp
    wireframe_dx9.cpp
    worldimposter.cpp
    worldtwotextureblend.cpp
    worldvertextransition.cpp
    worldvertextransition_dx8_helper.cpp
    writez_dx9.cpp
    writestencil_dx9.cpp
)

nerve_target_defaults(stdshader_dx9)

target_compile_definitions(stdshader_dx9 PRIVATE
    STDSHADER_DX9_DLL_EXPORT
    FAST_MATERIALVAR_ACCESS
)

target_include_directories(stdshader_dx9 PRIVATE 
    ${NERVE_SRCROOT}/materialsystem
    ${CMAKE_CURRENT_LIST_DIR}/fxctmp9
    ${CMAKE_CURRENT_LIST_DIR}/vshtmp9
)

target_link_libraries(stdshader_dx9 PRIVATE 
    bitmap 
    mathlib
    shaderlib
)

if (NERVE_PLATFORM_WINDOWS)
    target_sources(stdshader_dx9 PRIVATE
        blob_dx9.cpp
        blob_helper.cpp
        debugmorphaccumulator_dx9.cpp
        icesurface_dx9.cpp
        icesurface_helper.cpp
        lightshafts.cpp
        lightshafts_helper.cpp
        morphaccumulate_dx9.cpp
        morphweight_dx9.cpp
        multiblend.cpp
        multiblend_dx9_helper.cpp
        parallaxtest.cpp
        projected.cpp
        projected_dx9_helper.cpp
        sfm_blurfilterx.cpp
        sfm_blurfiltery.cpp
        sfm_shape.cpp
        sfm_downsample.cpp
        sfm_integercombine.cpp
        sfm_ambientocclusion.cpp
        sfm_ao_blur.cpp

        ${NERVE_SRCROOT}/tier1/checksum_crc.cpp
        ${NERVE_SRCROOT}/tier1/checksum_md5.cpp
        ${NERVE_SRCROOT}/materialsystem/shader_dll_verify.cpp
    )

    if (NERVE_DO_YOU_REALLY_WANT_TO_USE_OLD_SOFTWARE)
        target_link_libraries(stdshader_dx9 PRIVATE d3dx9)
    endif()

    target_compile_definitions(stdshader_dx9 PRIVATE USE_ACTUAL_DX)
endif()

install(TARGETS stdshader_dx9 DESTINATION bin/${NERVE_PLATFORM_NAME})
