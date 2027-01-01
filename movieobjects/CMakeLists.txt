#######################################################################
#  COPYRIGHT (C) 2027 SAMUEL ZORMEISTER, ALL RIGHTS RESERVED.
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

add_library(movieobjects STATIC
    dmeanimationlist.cpp
    dmeanimationset.cpp
    dmeattachment.cpp
    dmeattributereference.cpp
    dmeaxissystem.cpp
    dmebookmark.cpp
    #dmebalancetostereocalculatoroperator.cpp
    dmecamera.cpp
    dmechannel.cpp
    dmeclip.cpp
    dmecombinationoperator.cpp
    dmeconnectionoperator.cpp
    dmecontrolgroup.cpp
    dmecycle.cpp
    dmedag.cpp
    dmedccmakefile.cpp
    dmedrawsettings.cpp
    dmeeditortypedictionary.cpp
    dmeexpressionoperator.cpp
    dmeexporttags.cpp
    dmefaceset.cpp
    dmeflexrules.cpp
    dmegamemodel.cpp
    dmeinput.cpp
    dmejoint.cpp
    dmekeyboardinput.cpp
    dmelight.cpp
    dmelog.cpp
    dmemakefile.cpp
    dmemakefileutils.cpp
    dmematerial.cpp
    dmematerialoverlayfxclip.cpp
    dmemdl.cpp
    dmemdlmakefile.cpp
    dmemesh.cpp
    dmemodel.cpp
    dmemorphoperator.cpp
    dmemouseinput.cpp
    dmeoperator.cpp
    dmeoverlay.cpp
    dmepackoperators.cpp
    dmeparticlesystemdefinition.cpp
    dmephonememapping.cpp
    dmerig.cpp
    dmerigconstraintoperators.cpp
    dmerighandle.cpp
    dmeselection.cpp
    dmeshader.cpp
    dmeshape.cpp
    dmesound.cpp
    dmetestmesh.cpp
    dmetimeframe.cpp
    dmetimeselection.cpp
    dmetrack.cpp
    dmetrackgroup.cpp
    dmetransform.cpp
    dmetransformcontrol.cpp
    dmetransforminput.cpp
    dmetransformlist.cpp
    dmetransformoperator.cpp
    dmeunpackoperators.cpp
    dmeusersettings.cpp
    dmevertexdata.cpp
    dmmeshcomp.cpp
    dmobjserializer.cpp
    exportfacialanimation.cpp
    movieobjects_interfaces.cpp
    timeutils.cpp

    ${NERVE_PUBLICROOT}/collisionutils.cpp
    ${NERVE_PUBLICROOT}/phonemeconverter.cpp
    ${NERVE_PUBLICROOT}/studio.cpp
)

nerve_target_defaults(movieobjects)

target_compile_definitions(movieobjects PRIVATE MOVIEOBJECTS_LIB)
