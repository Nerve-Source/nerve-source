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

add_library(matsys_controls STATIC
    assetpicker.cpp
    baseassetpicker.cpp
    colorpickerpanel.cpp
    curveeditorpanel.cpp
    gamefiletreeview.cpp
    manipulator.cpp
    matsyscontrols.cpp
    mdlpanel.cpp
    mdlpicker.cpp
    mdlsequencepicker.cpp
    particlepicker.cpp
    picker.cpp
    potterywheelpanel.cpp
    proceduraltexturepanel.cpp
    qcgenerator.cpp
    sequencepicker.cpp
    sheetsequencepanel.cpp
    tgapicker.cpp
    tgapreviewpanel.cpp
    vmtpanel.cpp
    vmtpicker.cpp
    vmtpreviewpanel.cpp
    vtfpicker.cpp
    vtfpreviewpanel.cpp
)

nerve_target_defaults(matsys_controls)

if (NERVE_PLATFORM_WINDOWS)
    target_link_libraries(matsys_controls PRIVATE bitmap)
endif()
