Unicode true
!include "MUI2.nsh"
!ifndef STAGE
  !define STAGE "..\stage"
!endif
!ifndef VERSION
  !define VERSION "0.1.0"
!endif
Name "REBELS Rig"
OutFile "REBELS-Rig-Setup.exe"
InstallDir "$PROGRAMFILES64\REBELS Rig"
RequestExecutionLevel admin
!define MUI_ABORTWARNING
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "Italian"
!insertmacro MUI_LANGUAGE "English"

Section "Plugin VST3" SecVST3
  SetRegView 64
  SetOutPath "$COMMONFILES64\VST3"
  File /r "${STAGE}\VST3\REBELS Rig.vst3"
SectionEnd

Section "App Standalone" SecApp
  SetRegView 64
  SetOutPath "$INSTDIR"
  File "${STAGE}\Standalone\REBELS Rig.exe"
  WriteUninstaller "$INSTDIR\Uninstall.exe"
  CreateDirectory "$SMPROGRAMS\REBELS Rig"
  CreateShortcut "$SMPROGRAMS\REBELS Rig\REBELS Rig.lnk" "$INSTDIR\REBELS Rig.exe"
  CreateShortcut "$SMPROGRAMS\REBELS Rig\Disinstalla.lnk" "$INSTDIR\Uninstall.exe"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\REBELSRig" "DisplayName" "REBELS Rig"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\REBELSRig" "DisplayVersion" "${VERSION}"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\REBELSRig" "Publisher" "Rebels Under Rain"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\REBELSRig" "UninstallString" '"$INSTDIR\Uninstall.exe"'
SectionEnd

Section "Uninstall"
  SetRegView 64
  RMDir /r "$COMMONFILES64\VST3\REBELS Rig.vst3"
  Delete "$COMMONFILES64\VST3\REBELS Rig.vst3"
  Delete "$SMPROGRAMS\REBELS Rig\*.lnk"
  RMDir "$SMPROGRAMS\REBELS Rig"
  Delete "$INSTDIR\REBELS Rig.exe"
  Delete "$INSTDIR\Uninstall.exe"
  RMDir "$INSTDIR"
  DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\REBELSRig"
SectionEnd
