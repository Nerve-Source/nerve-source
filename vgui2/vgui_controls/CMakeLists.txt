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

add_library(vgui_controls STATIC
    analogbar.cpp
    animatingimagepanel.cpp
    animationcontroller.cpp
    bitmapimagepanel.cpp
    buildfactoryhelper.cpp
    buildgroup.cpp
    buildmodedialog.cpp
    button.cpp
    checkbutton.cpp
    checkbuttonlist.cpp
    circularprogressbar.cpp
    combobox.cpp
    consoledialog.cpp
    controllermap.cpp
    controls.cpp
    cvartogglecheckbutton.cpp
    directoryselectdialog.cpp
    divider.cpp
    editablepanel.cpp
    expandbutton.cpp
    fileopendialog.cpp
    fileopenstatemachine.cpp
    focusnavgroup.cpp
    frame.cpp
    graphpanel.cpp
    html.cpp
    image.cpp
    imagelist.cpp
    imagepanel.cpp
    inputdialog.cpp
    #joypadfocus.cpp
    keybindinghelpdialog.cpp
    label.cpp
    listpanel.cpp
    listviewpanel.cpp
    menu.cpp
    menubar.cpp
    menubutton.cpp
    menuitem.cpp
    messagebox.cpp
    messagedialog.cpp
    panel.cpp
    panellistpanel.cpp
    perforcefileexplorer.cpp
    perforcefilelist.cpp
    perforcefilelistframe.cpp
    progressbar.cpp
    progressbox.cpp
    propertydialog.cpp
    propertypage.cpp
    propertysheet.cpp
    querybox.cpp
    radiobutton.cpp
    richtext.cpp
    rotatingprogressbar.cpp
    savedocumentquery.cpp
    scalableimagepanel.cpp
    scrollableeditablepanel.cpp
    scrollbar.cpp
    scrollbarslider.cpp
    sectionedlistpanel.cpp
    slider.cpp
    splitter.cpp
    subrectimage.cpp
    textentry.cpp
    textimage.cpp
    tgaimagepanel.cpp
    togglebutton.cpp
    tooltip.cpp
    toolwindow.cpp
    treeview.cpp
    treeviewlistcontrol.cpp
    urllabel.cpp
    wizardpanel.cpp
    wizardsubpanel.cpp
    ${NERVE_PUBLICROOT}/filesystem_helpers.cpp
)

nerve_target_defaults(vgui_controls)

