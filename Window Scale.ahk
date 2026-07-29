#NoEnv
#Persistent
#SingleInstance Force
SendMode Input
SetWorkingDir %A_ScriptDir%

; --- VERIFICATION ADMIN (OBLIGATOIRE) ---
if (!A_IsAdmin) {
    MsgBox, 4, ERREUR, Lance ce script en ADMINISTRATEUR.
    ExitApp
}

; --- CONFIGURATION ---
intervalle := 10
raccourciActivation := "^!p"
raccourciChangerRatio := "^!r"
raccourciVerrouiller := "^!l"
raccourciForcerFenetre := "^!f"
raccourciQuitter := "^!q"
raccourciBasculerBarre := "^!b"
raccourciBasculerConfinement := "^!c"

; --- Ratios disponibles ---
ratios := ["16:9", "21:9", "32:9"]
ratioActuel := 1
fenetreVerrouillee := 0
estActif := false
modeBlocageSouris := false
modeConfinementSouris := false
limiteBasse := 40

; --- Variables pour ClipCursor ---
VarSetCapacity(RECT_Combined, 16, 0)
VarSetCapacity(RECT_FullScreen, 16, 0)

; Initialise RECT_FullScreen (tout l'écran)
NumPut(0, RECT_FullScreen, 0, "Int")
NumPut(0, RECT_FullScreen, 4, "Int")
NumPut(A_ScreenWidth, RECT_FullScreen, 8, "Int")
NumPut(A_ScreenHeight, RECT_FullScreen, 12, "Int")
DllCall("ClipCursor", "Ptr", &RECT_FullScreen)

; --- Variables pour restaurer l'état original de la fenêtre ---
originalStyle := 0
originalX := 0
originalY := 0
originalWidth := 0
originalHeight := 0

; --- Timer permanent pour réappliquer ClipCursor toutes les 1ms ---
SetTimer, appliquerClipCursor, 1

; --- Raccourcis ---
Hotkey, %raccourciActivation%, basculerActivation
Hotkey, %raccourciChangerRatio%, changerRatio
Hotkey, %raccourciVerrouiller%, toggleVerrouillage
Hotkey, %raccourciForcerFenetre%, forcerModeFenetre
Hotkey, %raccourciQuitter%, quitterScript
Hotkey, %raccourciBasculerBarre%, basculerModeBlocageSouris
Hotkey, %raccourciBasculerConfinement%, basculerConfinementSouris
return

; --- Applique ClipCursor toutes les 1ms ---
appliquerClipCursor:
    global modeBlocageSouris, modeConfinementSouris, RECT_Combined, RECT_FullScreen, limiteBasse, fenetreVerrouillee
    if (fenetreVerrouillee == 0) {
        DllCall("ClipCursor", "Ptr", &RECT_FullScreen)
    } else {
        if (modeBlocageSouris && modeConfinementSouris) {
            WinGetPos, winX, winY, winW, winH, ahk_id %fenetreVerrouillee%
            left := winX < 0 ? 0 : winX
            top := winY < 0 ? 0 : winY
            right := winX + winW > A_ScreenWidth ? A_ScreenWidth : winX + winW
            bottom := winY + winH > A_ScreenHeight - limiteBasse ? A_ScreenHeight - limiteBasse : winY + winH
        } else if (modeConfinementSouris) {
            WinGetPos, winX, winY, winW, winH, ahk_id %fenetreVerrouillee%
            left := winX
            top := winY
            right := winX + winW
            bottom := winY + winH
        } else if (modeBlocageSouris) {
            left := 0
            top := 0
            right := A_ScreenWidth
            bottom := A_ScreenHeight - limiteBasse
        } else {
            left := 0
            top := 0
            right := A_ScreenWidth
            bottom := A_ScreenHeight
        }
        NumPut(left, RECT_Combined, 0, "Int")
        NumPut(top, RECT_Combined, 4, "Int")
        NumPut(right, RECT_Combined, 8, "Int")
        NumPut(bottom, RECT_Combined, 12, "Int")
        DllCall("ClipCursor", "Ptr", &RECT_Combined)
    }
return

; --- Basculer le confinement de la souris (CORRIGÉ) ---
basculerConfinementSouris:
    global modeConfinementSouris, RECT_FullScreen
    ; NOUVEAU: Réinitialise ClipCursor à tout l'écran avant de changer de mode
    DllCall("ClipCursor", "Ptr", &RECT_FullScreen)
    Sleep, 10  ; Délai pour que le jeu relâche la souris
    modeConfinementSouris := !modeConfinementSouris
    confinementText := modeConfinementSouris ? "ON" : "OFF"
    ToolTip, Confinement souris: %confinementText%
    SetTimer, RemoveToolTip, 2000
return

; --- Basculer la bordure de 40px (CORRIGÉ) ---
basculerModeBlocageSouris:
    global modeBlocageSouris, RECT_FullScreen
    ; NOUVEAU: Réinitialise ClipCursor à tout l'écran avant de changer de mode
    DllCall("ClipCursor", "Ptr", &RECT_FullScreen)
    Sleep, 10
    modeBlocageSouris := !modeBlocageSouris
    bordureText := modeBlocageSouris ? "ON (40px)" : "OFF"
    ToolTip, Bordure: %bordureText%
    SetTimer, RemoveToolTip, 2000
return

RemoveToolTip:
    ToolTip
return

; --- TIMER: Gestion des ratios ---
corrigerFenetreActive:
    if (fenetreVerrouillee = 0 || !estActif)
        return

    hauteurCible := 2160
    if (ratioActuel = 1) {
        largeurCible := 3840
    } else if (ratioActuel = 2) {
        largeurCible := 5120
    } else {
        largeurCible := 7680
    }
    positionX := (A_ScreenWidth - largeurCible) // 2
    positionY := 0

    WinGetPos, actX, actY, actL, actH, ahk_id %fenetreVerrouillee%
    if (actL != largeurCible || actH != hauteurCible || actX != positionX || actY != positionY) {
        WinSet, Style, -0xC00000, ahk_id %fenetreVerrouillee%
        WinMove, ahk_id %fenetreVerrouillee%,, positionX, positionY, largeurCible, hauteurCible
    }
return

; --- Fonctions ---
basculerActivation:
    global estActif, intervalle
    estActif := !estActif
    if (estActif) {
        ToolTip, Mode ACTIF
        SetTimer, corrigerFenetreActive, %intervalle%
    } else {
        ToolTip, Mode INACTIF
        SetTimer, corrigerFenetreActive, Off
    }
    SetTimer, RemoveToolTip, 3000
return

toggleVerrouillage:
    global fenetreVerrouillee, originalStyle, originalX, originalY, originalWidth, originalHeight
    if (fenetreVerrouillee = 0) {
        fenetreVerrouillee := WinExist("A")
        if (fenetreVerrouillee = 0) {
            ToolTip, Aucune fenetre
            SetTimer, RemoveToolTip, 2000
            return
        }
        WinGet, originalStyle, Style, ahk_id %fenetreVerrouillee%
        WinGetPos, originalX, originalY, originalWidth, originalHeight, ahk_id %fenetreVerrouillee%
        WinGetTitle, titre, ahk_id %fenetreVerrouillee%
        ToolTip, Fenetre verrouillee: %titre%
    } else {
        restaurerFenetre()
        ToolTip, Fenetre devrouillee
        fenetreVerrouillee := 0
    }
    SetTimer, RemoveToolTip, 2000
return

restaurerFenetre() {
    global fenetreVerrouillee, originalStyle, originalX, originalY, originalWidth, originalHeight
    if (fenetreVerrouillee != 0) {
        WinSet, Style, %originalStyle%, ahk_id %fenetreVerrouillee%
        WinMove, ahk_id %fenetreVerrouillee%,, originalX, originalY, originalWidth, originalHeight
        WinShow, ahk_id %fenetreVerrouillee%
    }
}

forcerModeFenetre:
    global fenetreVerrouillee, ratioActuel
    if (fenetreVerrouillee = 0) {
        ToolTip, Aucune fenetre verrouillee
        SetTimer, RemoveToolTip, 2000
        return
    }
    WinSet, Style, -0xC00000, ahk_id %fenetreVerrouillee%
    hauteurCible := 2160
    if (ratioActuel = 1) {
        largeurCible := 3840
    } else if (ratioActuel = 2) {
        largeurCible := 5120
    } else {
        largeurCible := 7680
    }
    positionX := (A_ScreenWidth - largeurCible) // 2
    positionY := 0
    WinMove, ahk_id %fenetreVerrouillee%,, positionX, positionY, largeurCible, hauteurCible
    ToolTip, Mode fenetre force
    SetTimer, RemoveToolTip, 2000
return

changerRatio:
    global ratioActuel, ratios, fenetreVerrouillee
    ratioActuel := (ratioActuel < ratios.Length()) ? ratioActuel + 1 : 1
    ratioText := ratios[ratioActuel]
    ToolTip, Ratio: %ratioText%
    SetTimer, RemoveToolTip, 2000
return

; --- Quitter le script ---
quitterScript:
    global RECT_FullScreen
    DllCall("ClipCursor", "Ptr", &RECT_FullScreen)
    SetTimer, appliquerClipCursor, Off
    if (fenetreVerrouillee != 0) {
        WinSet, Style, %originalStyle%, ahk_id %fenetreVerrouillee%
        WinMove, ahk_id %fenetreVerrouillee%,, originalX, originalY, originalWidth, originalHeight
        WinShow, ahk_id %fenetreVerrouillee%
    }
    ToolTip, Fermeture...
    Sleep, 500
    ExitApp
return