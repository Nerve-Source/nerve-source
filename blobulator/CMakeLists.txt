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

add_library(blobulator STATIC
    bucket_implementation/cbucket_blob_renderer.cpp
    common/blobrender.cpp
    implicit/hashparticlecache.cpp
    implicit/hashrenderer.cpp
    implicit/impparticle.cpp
    implicit/imprenderer.cpp
    implicit/mcparticlecache.cpp
    implicit/mcrenderer.cpp
    implicit/projectingparticlecache.cpp
    implicit/sideprojectingparticlecache.cpp
    implicit/sweeprenderer.cpp
    implicit/syncro.cpp
    implicit/userfunctions.cpp
    implicit/volumetricparticlecache.cpp
    implicit/volumetricsweeprenderer.cpp
    job_implementation/job_cfragmented_vertex_buffer.cpp
    job_implementation/job_cjob_cache.cpp
    job_implementation/job_csection_blob_renderer.cpp
    job_implementation/job_csection.cpp
    job_implementation/job_cthread_data.cpp
    light_bucket_implementation/light_cfragmented_vertex_buffer.cpp
    light_bucket_implementation/light_cjob_cache.cpp
    light_bucket_implementation/light_csection_blob_renderer.cpp
    light_bucket_implementation/light_csection.cpp
    light_bucket_implementation/light_cthread_data.cpp
    physics/physparticle.cpp
    physics/physparticlecache.cpp
    physics/phystiler.cpp
    section_implementation/cfragmented_vertex_buffer.cpp
    section_implementation/cjob_cache.cpp
    section_implementation/csection_blob_renderer.cpp
    section_implementation/cthread_data.cpp
    util/Constants.cpp
    util/fasttrunc.cpp
    vertexbuffers/indextristripvertexbuffer.cpp
    vertexbuffers/indextrivertexbuffer.cpp
    vertexbuffers/localbuffer.cpp
    vertexbuffers/mtindextrivertexbuffer.cpp
    vertexbuffers/sortedindextrivertexbuffer.cpp
    vertexbuffers/tristripvertexbuffer.cpp
)

nerve_target_defaults(blobulator)

target_compile_definitions(blobulator PRIVATE BLOBULATOR_LIB)

target_include_directories(blobulator PRIVATE ${NERVE_SRCROOT}/game/client)

if (NERVE_PLATFORM_WINDOWS AND MSVC)
    target_compile_options(blobulator PRIVATE "/FI${NERVE_PUBLICROOT}/tier0/platform.h")
else()
    target_compile_options(blobulator PRIVATE "-include" "${NERVE_PUBLICROOT}/tier0/platform.h")
endif()
