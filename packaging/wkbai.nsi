; wkbai - the Windows installer (NSIS 3, https://nsis.sourceforge.io, zlib/libpng licence)
; Licensed under the GNU General Public License 3
;
; Built by packaging/make_installer.py, which stages the release's files (tools/package.py's
; collect(): the exe, its DLLs, redata, the licences, SOURCE.txt) and writes the two lists this
; script includes, then runs makensis with:
;   /DVERSION=0.9.0  /DVERSION_TEXT="0.9.0 (prerelease)"  /DREF=<commit or tag>  /DCOMMIT=<full sha>
;   /DSTAGE=<staged folder>  /DOUTFILE=<installer.exe>
;
; What it does:
; - installs wkbai's own files for the current user (no admin rights): %LOCALAPPDATA%\Programs\wkbai.
;   wkbai keeps wkconfig.json in its working folder and writes it, so it can't live in Program Files.
; - never installs, copies or changes anything of Warrior Kings: Battles. It finds the game's folder
;   (Steam's libraries) or asks for it, checks that data.bcp is there, and writes that path into
;   wkbai's own wkconfig.json. It refuses to install into the game's folder.
; - ships LICENSE (GPL-3), THIRD-PARTY-NOTICES.md, licenses\ and SOURCE.txt, and links the source at
;   the release's tag.
; - its uninstaller removes exactly the files it installed. The settings (wkconfig.json), the user
;   folder %APPDATA%\wkbai (saves, mods, caches) and a mods folder beside wkbai stay unless the
;   user ticks "Also remove my settings, saves and mods".
;
; Its texts are in packaging/installer-texts.tsv, their translations with the game's in
; redata/lang/<code>.po; make_installer.py writes them as LangStrings for the languages the release
; has (languages.nsh). The GPL stays in English, the names of files and shortcuts too.
;
; Silent install (tests): setup.exe /S [/LANG=<code, as "de">] [/GAMEDIR=<game folder>] /D=<install folder>
; (/D last). /LANG= skips the question for the language in an ordinary install as well.
; Silent uninstall: uninstall.exe /S [/REMOVEUSERDATA]

!macro _NeedDefine NAME
  !ifndef ${NAME}
    !error "${NAME} is not set: run packaging/make_installer.py, which passes VERSION, VERSION_TEXT, REF, COMMIT, STAGE and OUTFILE"
  !endif
!macroend
!insertmacro _NeedDefine VERSION
!insertmacro _NeedDefine VERSION_TEXT
!insertmacro _NeedDefine REF
!insertmacro _NeedDefine COMMIT
!insertmacro _NeedDefine STAGE
!insertmacro _NeedDefine OUTFILE

!define APPNAME "wkbai"
!define REPO "https://github.com/TobiWahnKenobi/wkbai"
!define UNINSTKEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\wkbai"
!define GAMESUB "steamapps\common\Warrior Kings Battles"

Unicode true
ManifestDPIAware true
RequestExecutionLevel user
SetCompressor /SOLID lzma
Name "${APPNAME} ${VERSION_TEXT}"
OutFile "${OUTFILE}"
InstallDir "$LOCALAPPDATA\Programs\${APPNAME}"
InstallDirRegKey HKCU "${UNINSTKEY}" "InstallLocation"
BrandingText "${APPNAME} ${VERSION_TEXT} - GPL-3.0"

VIProductVersion "${VERSION}.0"
VIAddVersionKey "ProductName" "${APPNAME}"
VIAddVersionKey "ProductVersion" "${VERSION_TEXT}"
VIAddVersionKey "FileVersion" "${VERSION}"
VIAddVersionKey "FileDescription" "${APPNAME} ${VERSION_TEXT} setup"
VIAddVersionKey "LegalCopyright" "wkbre2 (C) 2021 AdrienTD; wkbai (C) 2026 TobiWahnKenobi. GPL-3.0. Not affiliated with the rights holders of Warrior Kings."

!include "MUI2.nsh"
!include "LogicLib.nsh"
!include "x64.nsh"
!include "WinVer.nsh"
!include "FileFunc.nsh"
!include "StrFunc.nsh"
${StrStr}
${StrRep}
${StrTrimNewLines}
${UnStrStr}

Var GameDir
Var HasConfig  ; 1: wkconfig.json is already there (an update): it and its game folder are kept

; ---- pages ----
!define MUI_ICON "${STAGE}\..\wkbai.ico"
!define MUI_UNICON "${STAGE}\..\wkbai.ico"
!define MUI_ABORTWARNING

!define MUI_WELCOMEPAGE_TITLE "${APPNAME} ${VERSION_TEXT}"
!define MUI_WELCOMEPAGE_TEXT "$(I_welcome)"
!insertmacro MUI_PAGE_WELCOME

!define MUI_LICENSEPAGE_TEXT_TOP "$(I_license_top)"
!define MUI_LICENSEPAGE_TEXT_BOTTOM "$(I_license_bottom)"
!define MUI_LICENSEPAGE_BUTTON "$(^NextBtn)"
!insertmacro MUI_PAGE_LICENSE "${STAGE}\LICENSE"

!define MUI_DIRECTORYPAGE_TEXT_TOP "$(I_folder)"
!define MUI_PAGE_CUSTOMFUNCTION_LEAVE InstallDirLeave
!insertmacro MUI_PAGE_DIRECTORY

; the game's folder (skipped on an update, which keeps wkconfig.json)
!define MUI_PAGE_HEADER_TEXT "Warrior Kings: Battles"
!define MUI_PAGE_HEADER_SUBTEXT "$(I_game_where)"
!define MUI_DIRECTORYPAGE_TEXT_TOP "$(I_game_folder)"
!define MUI_DIRECTORYPAGE_TEXT_DESTINATION "$(I_game_folder_label)"
!define MUI_DIRECTORYPAGE_VARIABLE $GameDir
!define MUI_PAGE_CUSTOMFUNCTION_PRE GamePagePre
!define MUI_PAGE_CUSTOMFUNCTION_LEAVE GamePageLeave
!insertmacro MUI_PAGE_DIRECTORY

!insertmacro MUI_PAGE_COMPONENTS
!insertmacro MUI_PAGE_INSTFILES

!define MUI_FINISHPAGE_RUN "$INSTDIR\wkbai.exe"
!define MUI_FINISHPAGE_RUN_NOTCHECKED
!define MUI_FINISHPAGE_SHOWREADME "$INSTDIR\README.md"
!define MUI_FINISHPAGE_SHOWREADME_NOTCHECKED
!define MUI_FINISHPAGE_SHOWREADME_TEXT "$(I_show_readme)"
!define MUI_FINISHPAGE_LINK "$(I_source_link)"
!define MUI_FINISHPAGE_LINK_LOCATION "${REPO}/tree/${REF}"
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_COMPONENTS
!insertmacro MUI_UNPAGE_INSTFILES

!define MUI_LANGDLL_ALLLANGUAGES
!define MUI_LANGDLL_WINDOWTITLE "${APPNAME} ${VERSION_TEXT}"

; MUI_LANGUAGE and the LangStrings of each language; SEVERAL_LANGUAGES when there is more than
; English; the macros LanguageFromCode and CodeFromLanguage ("de" <-> 1031)
!include "${STAGE}\..\languages.nsh"
!ifdef SEVERAL_LANGUAGES
  Var LanguageChosen  ; 1: asked for here, or given with /LANG=
  ; the language chosen is kept for updates and the uninstaller (deleted with the uninstall entry).
  ; Never by an installer with English alone: with a value there, the first update that has
  ; languages wouldn't ask for one
  !define MUI_LANGDLL_REGISTRY_ROOT "HKCU"
  !define MUI_LANGDLL_REGISTRY_KEY "${UNINSTKEY}"
  !define MUI_LANGDLL_REGISTRY_VALUENAME "InstallerLanguage"
  !insertmacro MUI_RESERVEFILE_LANGDLL
!endif

; ---- the game's folder ----

; $GameDir: the first Steam library that has Warrior Kings Battles\data.bcp (as wkbai's own
; FindSteamGameFolder does: Steam's folder, then the libraries in steamapps\libraryfolders.vdf)
Function FindSteamGame
  Push $0
  Push $1
  Push $2
  Push $3
  ReadRegStr $0 HKCU "Software\Valve\Steam" "SteamPath"
  StrCmp $0 "" done
  ${StrRep} $0 $0 "/" "\"
  ${If} ${FileExists} "$0\${GAMESUB}\data.bcp"
    StrCpy $GameDir "$0\${GAMESUB}"
    Goto done
  ${EndIf}
  ClearErrors
  FileOpen $1 "$0\steamapps\libraryfolders.vdf" r
  IfErrors done
  loop:
    ClearErrors
    FileRead $1 $2
    IfErrors close
    ; 		"path"		"D:\\SteamLibrary"
    ${StrStr} $3 $2 '"path"'
    StrCmp $3 "" loop
    StrCpy $3 $3 "" 6
    ${StrStr} $3 $3 '"'
    StrCpy $3 $3 "" 1
    ${StrTrimNewLines} $3 $3
    StrCpy $3 $3 -1
    ${StrRep} $3 $3 "\\" "\"
    ${IfNot} ${FileExists} "$3\${GAMESUB}\data.bcp"
      Goto loop
    ${EndIf}
    StrCpy $GameDir "$3\${GAMESUB}"
  close:
  FileClose $1
  done:
  Pop $3
  Pop $2
  Pop $1
  Pop $0
FunctionEnd

; $0 = 1 if $1 (a folder) is $2 or inside it, else 0 (both without a trailing backslash)
Function IsSameOrInside
  Push $3
  Push $4
  StrCpy $0 0
  StrLen $3 $2
  StrCpy $4 $1 $3
  ${If} $2 != ""
  ${AndIf} $4 == $2  ; (StrCmp is case-insensitive, as Windows paths are)
    StrCpy $4 $1 1 $3
    ${If} $4 == ""
    ${OrIf} $4 == "\"
      StrCpy $0 1
    ${EndIf}
  ${EndIf}
  Pop $4
  Pop $3
FunctionEnd

Function GamePagePre
  ${If} $HasConfig == 1
    Abort
  ${EndIf}
FunctionEnd

Function GamePageLeave
  ${IfNot} ${FileExists} "$GameDir\data.bcp"
    MessageBox MB_ICONEXCLAMATION|MB_OK "$(I_no_data_bcp)" /SD IDOK
    Abort
  ${EndIf}
  Call CheckNotInGame
FunctionEnd

; wkbai is never installed into the game's folder or below it
Function CheckNotInGame
  StrCpy $1 $INSTDIR
  StrCpy $2 $GameDir
  Call IsSameOrInside
  ${If} $0 == 1
    MessageBox MB_ICONSTOP|MB_OK "$(I_inside_game_folder)" /SD IDOK
    Abort
  ${EndIf}
FunctionEnd

Function InstallDirLeave
  ; an update keeps its wkconfig.json (and the game folder in it)
  ${If} ${FileExists} "$INSTDIR\wkconfig.json"
    StrCpy $HasConfig 1
  ${Else}
    StrCpy $HasConfig 0
  ${EndIf}
  ${If} ${FileExists} "$INSTDIR\data.bcp"
    MessageBox MB_ICONSTOP|MB_OK "$(I_is_game_folder)" /SD IDOK
    Abort
  ${EndIf}
FunctionEnd

; writes $R0 to the open file $R1 as UTF-8 (wkconfig.json is UTF-8; FileWrite would write ANSI)
Function WriteUtf8
  Push $R2
  Push $R3
  System::Call 'kernel32::WideCharToMultiByte(i 65001, i 0, w R0, i -1, p 0, i 0, p 0, p 0) i .R2'
  System::Alloc $R2
  Pop $R3
  System::Call 'kernel32::WideCharToMultiByte(i 65001, i 0, w R0, i -1, p R3, i R2, p 0, p 0)'
  IntOp $R2 $R2 - 1
  System::Call 'kernel32::WriteFile(p R1, p R3, i R2, *i 0, p 0)'
  System::Free $R3
  Pop $R3
  Pop $R2
FunctionEnd

; ---- install ----

Function .onInit
!ifdef SEVERAL_LANGUAGES
  ; first the language. (NSIS changes over after .onInit: the two messages below are still in
  ; Windows' language, or English)
  ${GetParameters} $0
  ClearErrors
  ${GetOptions} $0 "/LANG=" $1
  ${IfNot} ${Errors}
    !insertmacro LanguageFromCode $1
    StrCpy $LanguageChosen 1
  ${Else}
    ${IfNot} ${Silent}
      StrCpy $LanguageChosen 1
    ${EndIf}
    !insertmacro MUI_LANGDLL_DISPLAY  ; (an update: the one chosen before; silent: that or Windows')
  ${EndIf}
!endif
  ${IfNot} ${RunningX64}
    MessageBox MB_ICONSTOP|MB_OK "$(I_needs_x64)" /SD IDOK
    Abort
  ${EndIf}
  ${IfNot} ${AtLeastWin10}
    MessageBox MB_ICONSTOP|MB_OK "$(I_needs_windows_10)" /SD IDOK
    Abort
  ${EndIf}
  ${GetParameters} $0
  ClearErrors
  ${GetOptions} $0 "/GAMEDIR=" $1
  ${IfNot} ${Errors}
    StrCpy $GameDir $1
  ${Else}
    Call FindSteamGame
  ${EndIf}
  ${If} ${Silent}
    ; the pages' checks, for a silent install ($INSTDIR is /D's here)
    Call InstallDirLeave
    ${If} ${FileExists} "$GameDir\data.bcp"
      Call CheckNotInGame
    ${EndIf}
    ${If} $HasConfig != 1
    ${AndIfNot} ${FileExists} "$GameDir\data.bcp"
      ; no game folder: wkbai looks for a Steam install itself at its first start
      StrCpy $GameDir ""
    ${EndIf}
  ${EndIf}
FunctionEnd

Section "wkbai" SecMain
  SectionIn RO
  ; the files, folder by folder (make_installer.py's list)
  !include "${STAGE}\..\install-files.nsh"

  ; wkconfig.json: only on a first install; an update keeps the player's settings
  ; (with no game folder too: "." as wkbai's own default, it then looks for Steam's at its start)
  ${If} $HasConfig != 1
    ; the defaults wkbai writes itself (settings.cpp, ResetDefaultSettings), with the game folder
    ; and the language chosen here
    ${StrRep} $0 $GameDir "\" "\\"
    ${If} $0 == ""
      StrCpy $0 "."
    ${EndIf}
    ; (no language chosen here: wkbai takes Windows' one or asks at its first start)
    StrCpy $2 "auto"
!ifdef SEVERAL_LANGUAGES
    ${If} $LanguageChosen == 1
      !insertmacro CodeFromLanguage $2
    ${EndIf}
!endif
    StrCpy $1 '    "language": "$2",$\r$\n'
    ClearErrors
    FileOpen $R1 "$INSTDIR\wkconfig.json" w
    ${IfNot} ${Errors}
      StrCpy $R0 '{$\r$\n    "diligentBackend": "d3d12",$\r$\n    "enhancedGraphics": true,$\r$\n    "gamePath": "$0",$\r$\n$1    "musicEnabled": true,$\r$\n    "renderer": "diligent",$\r$\n    "vsync": true$\r$\n}'
      Call WriteUtf8
      FileClose $R1
    ${EndIf}
  ${EndIf}

  ; the source, at this release's commit
  WriteINIStr "$INSTDIR\Source code (GitHub).url" "InternetShortcut" "URL" "${REPO}/tree/${REF}"

  WriteUninstaller "$INSTDIR\uninstall.exe"
  WriteRegStr HKCU "${UNINSTKEY}" "DisplayName" "${APPNAME} ${VERSION_TEXT}"
  WriteRegStr HKCU "${UNINSTKEY}" "DisplayVersion" "${VERSION_TEXT}"
  WriteRegStr HKCU "${UNINSTKEY}" "DisplayIcon" "$INSTDIR\wkbai.exe"
  WriteRegStr HKCU "${UNINSTKEY}" "Publisher" "TobiWahnKenobi (wkbai, a fork of wkbre2)"
  WriteRegStr HKCU "${UNINSTKEY}" "URLInfoAbout" "${REPO}"
  WriteRegStr HKCU "${UNINSTKEY}" "Comments" "Source: ${REPO}/tree/${REF} (commit ${COMMIT})"
  WriteRegStr HKCU "${UNINSTKEY}" "InstallLocation" "$INSTDIR"
  WriteRegStr HKCU "${UNINSTKEY}" "UninstallString" '"$INSTDIR\uninstall.exe"'
  WriteRegStr HKCU "${UNINSTKEY}" "QuietUninstallString" '"$INSTDIR\uninstall.exe" /S'
!ifdef SEVERAL_LANGUAGES
  WriteRegStr HKCU "${UNINSTKEY}" "InstallerLanguage" $LANGUAGE  ; (a silent install has no pages that do it)
!endif
  WriteRegDWORD HKCU "${UNINSTKEY}" "NoModify" 1
  WriteRegDWORD HKCU "${UNINSTKEY}" "NoRepair" 1
  ${GetSize} "$INSTDIR" "/S=0K" $0 $1 $2
  WriteRegDWORD HKCU "${UNINSTKEY}" "EstimatedSize" $0
SectionEnd

Section "$(I_start_menu)" SecStartMenu
  ; the shortcut's working folder is $INSTDIR (SetOutPath), where wkbai finds wkconfig.json
  SetOutPath "$INSTDIR"
  CreateDirectory "$SMPROGRAMS\${APPNAME}"
  CreateShortcut "$SMPROGRAMS\${APPNAME}\${APPNAME}.lnk" "$INSTDIR\wkbai.exe"
  ; (the shortcuts' names are the same in every language: updates and the uninstaller find them)
  StrCpy $0 "en"
!ifdef SEVERAL_LANGUAGES
  !insertmacro CodeFromLanguage $0
  ${IfNot} ${FileExists} "$INSTDIR\manual\$0\index.html"
    StrCpy $0 "en"
  ${EndIf}
!endif
  CreateShortcut "$SMPROGRAMS\${APPNAME}\${APPNAME} help.lnk" "$INSTDIR\manual\$0\index.html"
  CreateShortcut "$SMPROGRAMS\${APPNAME}\Uninstall ${APPNAME}.lnk" "$INSTDIR\uninstall.exe"
  CreateShortcut "$SMPROGRAMS\${APPNAME}\Source code (GitHub).lnk" "$INSTDIR\Source code (GitHub).url"
SectionEnd

Section /o "$(I_desktop)" SecDesktop
  SetOutPath "$INSTDIR"
  CreateShortcut "$DESKTOP\${APPNAME}.lnk" "$INSTDIR\wkbai.exe"
SectionEnd

!insertmacro MUI_FUNCTION_DESCRIPTION_BEGIN
  !insertmacro MUI_DESCRIPTION_TEXT ${SecMain} "$(I_about_program)"
  !insertmacro MUI_DESCRIPTION_TEXT ${SecStartMenu} "$(I_about_start_menu)"
  !insertmacro MUI_DESCRIPTION_TEXT ${SecDesktop} "$(I_about_desktop)"
!insertmacro MUI_FUNCTION_DESCRIPTION_END

; ---- uninstall ----

Section "un.wkbai" UnSecMain
  SectionIn RO
  ; exactly the files the installer put there (make_installer.py's list), then the folders it made
  ; when they are empty
  !include "${STAGE}\..\uninstall-files.nsh"
  Delete "$INSTDIR\Source code (GitHub).url"
  Delete "$INSTDIR\uninstall.exe"
  Delete "$SMPROGRAMS\${APPNAME}\${APPNAME}.lnk"
  Delete "$SMPROGRAMS\${APPNAME}\${APPNAME} help.lnk"
  Delete "$SMPROGRAMS\${APPNAME}\Uninstall ${APPNAME}.lnk"
  Delete "$SMPROGRAMS\${APPNAME}\Source code (GitHub).lnk"
  RMDir "$SMPROGRAMS\${APPNAME}"
  Delete "$DESKTOP\${APPNAME}.lnk"
  DeleteRegKey HKCU "${UNINSTKEY}"
SectionEnd

Section /o "un.$(I_remove_data)" UnSecUserData
  ; wkconfig.json and a mods folder beside wkbai, and the user folder %APPDATA%\wkbai (saves, mods,
  ; caches, crash reports). %APPDATA%\wkbre2 (wkbre2's own) is never touched.
  Delete "$INSTDIR\wkconfig.json"
  RMDir /r "$INSTDIR\mods"
  RMDir /r "$APPDATA\wkbai"
SectionEnd

Section "-un.folder"
  ; only if nothing else is left in it
  RMDir "$INSTDIR"
SectionEnd

!insertmacro MUI_UNFUNCTION_DESCRIPTION_BEGIN
  !insertmacro MUI_DESCRIPTION_TEXT ${UnSecMain} "$(I_about_uninstall)"
  !insertmacro MUI_DESCRIPTION_TEXT ${UnSecUserData} "$(I_about_remove_data)"
!insertmacro MUI_UNFUNCTION_DESCRIPTION_END

Function un.onInit
  ReadRegStr $0 HKCU "${UNINSTKEY}" "InstallerLanguage"
  ${If} $0 != ""
    StrCpy $LANGUAGE $0
  ${EndIf}
  ; silent uninstalls (tests): /REMOVEUSERDATA ticks the user data
  ${GetParameters} $0
  ${UnStrStr} $1 $0 "/REMOVEUSERDATA"
  ${If} $1 != ""
    SectionSetFlags ${UnSecUserData} ${SF_SELECTED}
  ${EndIf}
FunctionEnd
