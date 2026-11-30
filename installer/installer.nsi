; ============================================
; CaptureStream2 Installer
; ============================================

!ifndef VERSION
    !define VERSION "dev"
!endif

!ifndef INPUT_DIR
    !define INPUT_DIR "dist"
!endif

!ifndef OUTPUT_DIR
    !define OUTPUT_DIR "."
!endif

OutFile "${OUTPUT_DIR}/CaptureStream2-${ARCH}-Setup.exe"

; アーキテクチャ
!ifdef X64
    !define ARCH "x64"
    !define REGVIEW 64
    !define INSTALL_DIR "$PROGRAMFILES64\CaptureStream2"
!else
    !define ARCH "x86"
    !define REGVIEW 32
    !define INSTALL_DIR "$PROGRAMFILES32\CaptureStream2"
!endif

Name "CaptureStream2 ${VERSION}"

OutFile "CaptureStream2-${ARCH}-Setup.exe"

InstallDir "${INSTALL_DIR}"

RequestExecutionLevel admin

SetCompressor /SOLID lzma

; ============================================
; Installer
; ============================================

Section "Install"

    SetRegView ${REGVIEW}
    SetShellVarContext all

    SetOutPath "$INSTDIR"

    ; アプリケーションファイル
    File "${INPUT_DIR}\CaptureStream2.exe"
    File "${INPUT_DIR}\ffmpeg.exe"
    File "${INPUT_DIR}\stylesheet-win.qss"

    SetOutPath "$INSTDIR\License"
    File /r "${INPUT_DIR}\License\*.*"
    
    ; アンインストーラー
    WriteUninstaller "$INSTDIR\Uninstall.exe"

    ; スタートメニュー
    CreateDirectory "$SMPROGRAMS\CaptureStream2"

    CreateShortcut \
        "$SMPROGRAMS\CaptureStream2\CaptureStream2.lnk" \
        "$INSTDIR\CaptureStream2.exe"

    CreateShortcut \
        "$SMPROGRAMS\CaptureStream2\Uninstall.lnk" \
        "$INSTDIR\Uninstall.exe"

    ; アンインストール情報
    WriteRegStr HKLM \
        "Software\Microsoft\Windows\CurrentVersion\Uninstall\CaptureStream2" \
        "DisplayName" "CaptureStream2"

    WriteRegStr HKLM \
        "Software\Microsoft\Windows\CurrentVersion\Uninstall\CaptureStream2" \
        "DisplayVersion" "${VERSION}"

    WriteRegStr HKLM \
        "Software\Microsoft\Windows\CurrentVersion\Uninstall\CaptureStream2" \
        "InstallLocation" "$INSTDIR"

    WriteRegStr HKLM \
        "Software\Microsoft\Windows\CurrentVersion\Uninstall\CaptureStream2" \
        "UninstallString" '"$INSTDIR\Uninstall.exe"'

SectionEnd

; ============================================
; Uninstaller
; ============================================

Section "Uninstall"

    SetRegView ${REGVIEW}
    SetShellVarContext all

    Delete "$SMPROGRAMS\CaptureStream2\CaptureStream2.lnk"
    Delete "$SMPROGRAMS\CaptureStream2\Uninstall.lnk"

    RMDir "$SMPROGRAMS\CaptureStream2"

    DeleteRegKey HKLM \
        "Software\Microsoft\Windows\CurrentVersion\Uninstall\CaptureStream2"

    Delete "$INSTDIR\Uninstall.exe"

    RMDir /r "$INSTDIR"

SectionEnd
