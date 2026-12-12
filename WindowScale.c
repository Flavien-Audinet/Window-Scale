/*
 * WindowScale.c — portage en C / Win32 du script AHK « Window Scale »
 *
 * Différence principale avec le script AHK : aucune dimension n'est codée
 * en dur. Tout est calculé à partir de l'écran sur lequel se trouve la
 * fenêtre verrouillée (résolution, zone de travail, barre des tâches).
 *
 * Raccourcis (identiques au script AHK) :
 *   Ctrl+Alt+P  Activer / désactiver le maintien du ratio
 *   Ctrl+Alt+R  Changer de ratio (16:9 -> 21:9 -> 32:9)
 *   Ctrl+Alt+L  Verrouiller / déverrouiller la fenêtre au premier plan
 *   Ctrl+Alt+F  Forcer une fois le mode sans bordure au ratio courant
 *   Ctrl+Alt+B  Empêcher la souris d'aller sur la barre des tâches
 *   Ctrl+Alt+C  Confiner la souris à la fenêtre verrouillée
 *   Ctrl+Alt+Q  Quitter (restaure la fenêtre et libère la souris)
 *
 * Compilation (le fichier est en UTF-8) :
 *   MSVC  : cl /O2 /W4 /utf-8 WindowScale.c /link /SUBSYSTEM:WINDOWS
 *   MinGW : gcc -O2 -Wall -municode -mwindows WindowScale.c -o WindowScale.exe
 *           -luser32 -lgdi32 -lshell32 -ladvapi32
 */

#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#define WIN32_LEAN_AND_MEAN
#define _CRT_SECURE_NO_WARNINGS
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif

#include <windows.h>
#include <shellapi.h>
#include <stdarg.h>
#include <stdio.h>
#include <wchar.h>

#ifdef _MSC_VER
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "advapi32.lib")
#endif

/* ===================================================================== */
/*  Configuration                                                         */
/* ===================================================================== */

typedef struct {
    int num;
    int den;
    const wchar_t *label;
} Ratio;

/* Ajoute ou retire des ratios ici, le reste du code s'adapte.
 * « 21:9 » est en réalité 64:27 : c'est le ratio des écrans vendus comme
 * 21:9 (5120x2160, 2560x1080). Un vrai 21:9 donnerait 5040x2160. C'est
 * aussi la largeur 5120 qu'utilisait la version AutoHotkey. */
static const Ratio RATIOS[] = {
    { 16,  9, L"16:9" },
    { 64, 27, L"21:9" },
    { 32,  9, L"32:9" },
};
#define RATIO_COUNT ((int)(sizeof(RATIOS) / sizeof(RATIOS[0])))

/* Styles retirés pour obtenir une fenêtre sans bordure.
 * Le script AHK ne retirait que WS_CAPTION (0x00C00000). Retirer aussi
 * WS_THICKFRAME supprime le cadre de redimensionnement invisible de
 * Windows 10/11, ce qui donne un vrai « borderless ». */
#define BORDER_STYLES        (WS_CAPTION | WS_THICKFRAME)

#define CLIP_PERIOD_MS       10    /* minimum réel de SetTimer (USER_TIMER_MINIMUM) */
#define ENFORCE_PERIOD_MS    250   /* filet de sécurité en plus du hook d'événements */
#define TASKBAR_FALLBACK_PX  2     /* marge si la barre des tâches est en masquage auto */
#define OSD_DURATION_MS      2000

enum {
    HK_TOGGLE = 1,
    HK_RATIO,
    HK_LOCK,
    HK_FORCE,
    HK_QUIT,
    HK_BORDER,
    HK_CONFINE
};

static const struct {
    int id;
    UINT vk;
    const wchar_t *name;
} HOTKEYS[] = {
    { HK_TOGGLE,  'P', L"Ctrl+Alt+P" },
    { HK_RATIO,   'R', L"Ctrl+Alt+R" },
    { HK_LOCK,    'L', L"Ctrl+Alt+L" },
    { HK_FORCE,   'F', L"Ctrl+Alt+F" },
    { HK_QUIT,    'Q', L"Ctrl+Alt+Q" },
    { HK_BORDER,  'B', L"Ctrl+Alt+B" },
    { HK_CONFINE, 'C', L"Ctrl+Alt+C" },
};
#define HOTKEY_COUNT ((int)(sizeof(HOTKEYS) / sizeof(HOTKEYS[0])))

enum { TIMER_CLIP = 1, TIMER_ENFORCE = 2, TIMER_OSD = 3 };

#define WM_APP_TARGET_GONE (WM_APP + 1)

static const wchar_t CLS_MAIN[] = L"WindowScale.Main";
static const wchar_t CLS_OSD[]  = L"WindowScale.Osd";

/* ===================================================================== */
/*  État global                                                           */
/* ===================================================================== */

static struct {
    HWND            main;           /* fenêtre cachée : raccourcis, timers */
    HWND            osd;            /* petite bulle d'info (équivalent ToolTip) */
    HFONT           osdFont;
    wchar_t         osdText[160];

    HWND            target;         /* fenêtre verrouillée */
    HMONITOR        monitor;        /* écran de la fenêtre verrouillée */
    LONG_PTR        origStyle;
    WINDOWPLACEMENT origPlacement;
    HWINEVENTHOOK   hook;

    BOOL            active;         /* maintien du ratio */
    BOOL            border;         /* blocage barre des tâches */
    BOOL            confine;        /* confinement à la fenêtre */
    int             ratio;
    BOOL            weClipped;      /* le curseur est-il bridé par nous ? */
} g;

/* ===================================================================== */
/*  Utilitaires système                                                   */
/* ===================================================================== */

/* Coordonnées en pixels physiques, indispensable avec la mise à l'échelle
 * Windows (sinon les dimensions seraient fausses sur un écran 7680x2160). */
static void EnableDpiAwareness(void)
{
    typedef BOOL (WINAPI *SetCtxFn)(HANDLE);
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    SetCtxFn setCtx = user32
        ? (SetCtxFn)(void *)GetProcAddress(user32, "SetProcessDpiAwarenessContext")
        : NULL;

    /* (HANDLE)-4 == DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2 */
    if (setCtx && setCtx((HANDLE)(LONG_PTR)-4))
        return;
    SetProcessDPIAware();
}

static BOOL IsElevated(void)
{
    HANDLE token;
    TOKEN_ELEVATION elevation;
    DWORD size;
    BOOL result = FALSE;

    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        if (GetTokenInformation(token, TokenElevation, &elevation,
                                sizeof(elevation), &size))
            result = elevation.TokenIsElevated != 0;
        CloseHandle(token);
    }
    return result;
}

/* Relance le programme en administrateur (fenêtre UAC). */
static BOOL RelaunchElevated(void)
{
    wchar_t path[MAX_PATH];
    SHELLEXECUTEINFOW sei;

    if (!GetModuleFileNameW(NULL, path, MAX_PATH))
        return FALSE;

    ZeroMemory(&sei, sizeof(sei));
    sei.cbSize = sizeof(sei);
    sei.lpVerb = L"runas";
    sei.lpFile = path;
    sei.nShow  = SW_SHOWNORMAL;
    return ShellExecuteExW(&sei);
}

/* ===================================================================== */
/*  Bulle d'information (remplace les ToolTip AHK)                        */
/* ===================================================================== */

static LRESULT CALLBACK OsdProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_ERASEBKGND:
        return 1;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        RECT rc;
        HDC dc = BeginPaint(hwnd, &ps);
        HBRUSH bg = CreateSolidBrush(RGB(28, 28, 28));
        HGDIOBJ oldFont;

        GetClientRect(hwnd, &rc);
        FillRect(dc, &rc, bg);
        DeleteObject(bg);

        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(240, 240, 240));
        oldFont = SelectObject(dc, g.osdFont);
        DrawTextW(dc, g.osdText, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        SelectObject(dc, oldFont);

        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_TIMER:
        if (wp == TIMER_OSD) {
            KillTimer(hwnd, TIMER_OSD);
            ShowWindow(hwnd, SW_HIDE);
        }
        return 0;

    case WM_NCHITTEST:
        return HTTRANSPARENT;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static void Osd(const wchar_t *fmt, ...)
{
    va_list ap;
    RECT text = { 0, 0, 0, 0 };
    POINT cursor;
    HDC dc;
    HGDIOBJ oldFont;
    int padX, padY;

    if (!g.osd)
        return;

    va_start(ap, fmt);
    _vsnwprintf(g.osdText, 159, fmt, ap);
    va_end(ap);
    g.osdText[159] = L'\0';

    /* Taille du texte pour dimensionner la bulle. */
    dc = GetDC(g.osd);
    oldFont = SelectObject(dc, g.osdFont);
    DrawTextW(dc, g.osdText, -1, &text, DT_CALCRECT | DT_SINGLELINE);
    SelectObject(dc, oldFont);
    ReleaseDC(g.osd, dc);

    padX = text.bottom;             /* marges proportionnelles à la police */
    padY = text.bottom / 2;

    GetCursorPos(&cursor);
    SetWindowPos(g.osd, HWND_TOPMOST,
                 cursor.x + 20, cursor.y + 20,
                 text.right + 2 * padX, text.bottom + 2 * padY,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(g.osd, NULL, TRUE);
    SetTimer(g.osd, TIMER_OSD, OSD_DURATION_MS, NULL);
}

/* ===================================================================== */
/*  Géométrie                                                             */
/* ===================================================================== */

/* Infos de l'écran de la fenêtre verrouillée. Si le handle d'écran est
 * devenu invalide (changement de configuration), on le recalcule. */
static BOOL TargetMonitorInfo(MONITORINFO *mi)
{
    mi->cbSize = sizeof(*mi);
    if (g.monitor && GetMonitorInfoW(g.monitor, mi))
        return TRUE;
    if (!g.target)
        return FALSE;
    g.monitor = MonitorFromWindow(g.target, MONITOR_DEFAULTTONEAREST);
    return GetMonitorInfoW(g.monitor, mi);
}

/* Rectangle cible : hauteur de l'écran, largeur selon le ratio, centré.
 * Si le ratio est plus large que l'écran, on prend toute la largeur et on
 * réduit la hauteur (bandes en haut et en bas). */
static BOOL ComputeTargetRect(RECT *out)
{
    MONITORINFO mi;
    const Ratio *r = &RATIOS[g.ratio];
    LONG monW, monH, w, h;

    if (!TargetMonitorInfo(&mi))
        return FALSE;

    monW = mi.rcMonitor.right - mi.rcMonitor.left;
    monH = mi.rcMonitor.bottom - mi.rcMonitor.top;

    h = monH;
    w = MulDiv(monH, r->num, r->den);
    if (w > monW) {
        w = monW;
        h = MulDiv(monW, r->den, r->num);
    }

    out->left   = mi.rcMonitor.left + (monW - w) / 2;
    out->top    = mi.rcMonitor.top  + (monH - h) / 2;
    out->right  = out->left + w;
    out->bottom = out->top + h;
    return TRUE;
}

/* Applique style sans bordure + taille + position, uniquement si
 * nécessaire (évite de boucler avec le hook d'événements). */
static void ApplyGeometry(void)
{
    RECT target, current;
    LONG_PTR style;
    BOOL styleOk;

    if (!g.target || !IsWindow(g.target))
        return;
    if (!ComputeTargetRect(&target))
        return;

    style = GetWindowLongPtrW(g.target, GWL_STYLE);
    styleOk = (style & BORDER_STYLES) == 0;
    GetWindowRect(g.target, &current);

    if (styleOk && EqualRect(&current, &target) && !IsZoomed(g.target))
        return;

    if (IsZoomed(g.target))
        ShowWindow(g.target, SW_RESTORE);
    if (!styleOk)
        SetWindowLongPtrW(g.target, GWL_STYLE, style & ~(LONG_PTR)BORDER_STYLES);

    SetWindowPos(g.target, NULL,
                 target.left, target.top,
                 target.right - target.left, target.bottom - target.top,
                 SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
}

/* ===================================================================== */
/*  Curseur                                                               */
/* ===================================================================== */

static void SetClip(const RECT *zone)
{
    if (zone) {
        RECT current;
        GetClipCursor(&current);
        if (!EqualRect(&current, zone))
            ClipCursor(zone);
        g.weClipped = TRUE;
    } else if (g.weClipped) {
        ClipCursor(NULL);
        g.weClipped = FALSE;
    }
}

/* Réappliquée toutes les 10 ms, car les jeux redéfinissent souvent leur
 * propre zone avec ClipCursor. On ne bride la souris que si la fenêtre
 * verrouillée est au premier plan : sinon on ne pourrait plus utiliser
 * les autres fenêtres après un Alt+Tab. */
static void UpdateClip(void)
{
    MONITORINFO mi;
    RECT zone;

    if (!g.target || GetForegroundWindow() != g.target
        || (!g.border && !g.confine)) {
        SetClip(NULL);
        return;
    }
    if (!TargetMonitorInfo(&mi))
        return;

    zone = mi.rcMonitor;

    if (g.border) {
        /* La zone de travail exclut la barre des tâches, quelle que soit
         * sa taille et son bord. En masquage automatique, la zone de
         * travail égale l'écran : on garde alors une petite marge en bas. */
        zone = mi.rcWork;
        if (EqualRect(&mi.rcWork, &mi.rcMonitor))
            zone.bottom -= TASKBAR_FALLBACK_PX;
    }

    if (g.confine) {
        /* Zone cliente (le contenu du jeu), convertie en coordonnées écran. */
        RECT client, win;
        POINT tl, br;

        GetClientRect(g.target, &client);
        tl.x = client.left;  tl.y = client.top;
        br.x = client.right; br.y = client.bottom;
        ClientToScreen(g.target, &tl);
        ClientToScreen(g.target, &br);
        SetRect(&win, tl.x, tl.y, br.x, br.y);

        if (!IntersectRect(&zone, &zone, &win))
            zone = win;
    }

    SetClip(&zone);
}

/* ===================================================================== */
/*  Verrouillage de la fenêtre                                            */
/* ===================================================================== */

static void CALLBACK OnWinEvent(HWINEVENTHOOK hook, DWORD event, HWND hwnd,
                                LONG idObject, LONG idChild,
                                DWORD thread, DWORD time)
{
    (void)hook; (void)thread; (void)time;

    if (hwnd != g.target || idObject != OBJID_WINDOW || idChild != CHILDID_SELF)
        return;

    if (event == EVENT_OBJECT_DESTROY) {
        /* On ne se désabonne pas depuis le callback : on délègue. */
        PostMessageW(g.main, WM_APP_TARGET_GONE, 0, 0);
        return;
    }

    if (event == EVENT_OBJECT_LOCATIONCHANGE) {
        if (g.active)
            ApplyGeometry();
        UpdateClip();
    }
}

static void UnlockTarget(BOOL restore)
{
    if (!g.target)
        return;

    if (g.hook) {
        UnhookWinEvent(g.hook);
        g.hook = NULL;
    }

    if (restore && IsWindow(g.target)) {
        SetWindowLongPtrW(g.target, GWL_STYLE, g.origStyle);
        SetWindowPos(g.target, NULL, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER |
                     SWP_NOACTIVATE | SWP_FRAMECHANGED);
        SetWindowPlacement(g.target, &g.origPlacement);
    }

    g.target  = NULL;
    g.monitor = NULL;
    SetClip(NULL);
}

static void LockForeground(void)
{
    HWND hwnd = GetForegroundWindow();
    DWORD pid = 0, tid;
    wchar_t title[96];

    if (!hwnd || hwnd == GetShellWindow() || hwnd == GetDesktopWindow()
        || hwnd == g.osd || hwnd == g.main) {
        Osd(L"Aucune fenêtre");
        return;
    }

    g.target    = hwnd;
    g.origStyle = GetWindowLongPtrW(hwnd, GWL_STYLE);
    g.origPlacement.length = sizeof(g.origPlacement);
    GetWindowPlacement(hwnd, &g.origPlacement);
    g.monitor   = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);

    /* Abonnement aux événements de cette fenêtre : on réagit dès qu'elle
     * bouge ou change de taille, au lieu de vérifier en boucle. */
    tid = GetWindowThreadProcessId(hwnd, &pid);
    g.hook = SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_LOCATIONCHANGE,
                             NULL, OnWinEvent, pid, tid, WINEVENT_OUTOFCONTEXT);

    if (!GetWindowTextW(hwnd, title, (int)(sizeof(title) / sizeof(title[0]))))
        wcscpy(title, L"(sans titre)");
    Osd(L"Fenêtre verrouillée : %ls", title);

    if (g.active)
        ApplyGeometry();
}

/* ===================================================================== */
/*  Raccourcis                                                            */
/* ===================================================================== */

static void OnHotkey(int id)
{
    switch (id) {
    case HK_TOGGLE:
        g.active = !g.active;
        if (g.active) {
            SetTimer(g.main, TIMER_ENFORCE, ENFORCE_PERIOD_MS, NULL);
            ApplyGeometry();
        } else {
            KillTimer(g.main, TIMER_ENFORCE);
        }
        Osd(g.active ? L"Mode ACTIF" : L"Mode INACTIF");
        break;

    case HK_RATIO:
        g.ratio = (g.ratio + 1) % RATIO_COUNT;
        Osd(L"Ratio : %ls", RATIOS[g.ratio].label);
        if (g.active)
            ApplyGeometry();
        break;

    case HK_LOCK:
        if (g.target) {
            UnlockTarget(TRUE);
            Osd(L"Fenêtre déverrouillée");
        } else {
            LockForeground();
        }
        break;

    case HK_FORCE:
        if (!g.target) {
            Osd(L"Aucune fenêtre verrouillée");
        } else {
            ApplyGeometry();
            Osd(L"Mode fenêtre forcé (%ls)", RATIOS[g.ratio].label);
        }
        break;

    case HK_BORDER:
        SetClip(NULL);  /* libère d'abord, comme dans le script AHK */
        g.border = !g.border;
        Osd(L"Bordure barre des tâches : %ls", g.border ? L"ON" : L"OFF");
        UpdateClip();
        break;

    case HK_CONFINE:
        SetClip(NULL);
        g.confine = !g.confine;
        Osd(L"Confinement souris : %ls", g.confine ? L"ON" : L"OFF");
        UpdateClip();
        break;

    case HK_QUIT:
        PostMessageW(g.main, WM_CLOSE, 0, 0);
        break;
    }
}

/* ===================================================================== */
/*  Fenêtre principale (cachée)                                           */
/* ===================================================================== */

static void Cleanup(void)
{
    int i;

    KillTimer(g.main, TIMER_CLIP);
    KillTimer(g.main, TIMER_ENFORCE);
    for (i = 0; i < HOTKEY_COUNT; i++)
        UnregisterHotKey(g.main, HOTKEYS[i].id);

    UnlockTarget(TRUE);
    ClipCursor(NULL);
}

static LRESULT CALLBACK MainProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_HOTKEY:
        OnHotkey((int)wp);
        return 0;

    case WM_TIMER:
        if (wp == TIMER_CLIP) {
            if (g.target && !IsWindow(g.target))
                UnlockTarget(FALSE);
            UpdateClip();
        } else if (wp == TIMER_ENFORCE) {
            ApplyGeometry();
        }
        return 0;

    case WM_APP_TARGET_GONE:
        UnlockTarget(FALSE);
        Osd(L"Fenêtre fermée, verrou retiré");
        return 0;

    case WM_DISPLAYCHANGE:
        /* Résolution ou configuration d'écrans modifiée : on recalcule. */
        if (g.target) {
            g.monitor = MonitorFromWindow(g.target, MONITOR_DEFAULTTONEAREST);
            if (g.active)
                ApplyGeometry();
        }
        return 0;

    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;

    case WM_DESTROY:
        Cleanup();
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

/* ===================================================================== */
/*  Point d'entrée                                                        */
/* ===================================================================== */

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE prev, PWSTR cmdLine, int show)
{
    WNDCLASSW wc;
    HWND previous;
    HDC screen;
    int dpi, i;
    wchar_t failed[256] = L"";
    MSG msg;

    (void)prev; (void)cmdLine; (void)show;

    EnableDpiAwareness();

    /* Droits admin requis : sans eux, Windows (UIPI) interdit de déplacer
     * ou redimensionner les fenêtres des jeux lancés en administrateur. */
    if (!IsElevated()) {
        if (RelaunchElevated())
            return 0;
        MessageBoxW(NULL, L"Lance ce programme en ADMINISTRATEUR.",
                    L"Window Scale", MB_ICONERROR);
        return 1;
    }

    /* Équivalent de #SingleInstance Force : on ferme l'ancienne instance. */
    previous = FindWindowW(CLS_MAIN, NULL);
    if (previous) {
        DWORD_PTR unused;
        SendMessageTimeoutW(previous, WM_CLOSE, 0, 0, SMTO_ABORTIFHUNG, 2000, &unused);
    }

    ZeroMemory(&wc, sizeof(wc));
    wc.lpfnWndProc   = MainProc;
    wc.hInstance     = inst;
    wc.lpszClassName = CLS_MAIN;
    RegisterClassW(&wc);

    ZeroMemory(&wc, sizeof(wc));
    wc.lpfnWndProc   = OsdProc;
    wc.hInstance     = inst;
    wc.hCursor       = LoadCursorW(NULL, IDC_ARROW);
    wc.lpszClassName = CLS_OSD;
    RegisterClassW(&wc);

    /* Fenêtre principale cachée (pas HWND_MESSAGE : elle doit recevoir
     * WM_DISPLAYCHANGE, qui n'est envoyé qu'aux fenêtres de premier niveau). */
    g.main = CreateWindowExW(WS_EX_TOOLWINDOW, CLS_MAIN, L"Window Scale",
                             WS_POPUP, 0, 0, 0, 0, NULL, NULL, inst, NULL);

    g.osd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE |
                            WS_EX_LAYERED | WS_EX_TRANSPARENT,
                            CLS_OSD, L"", WS_POPUP, 0, 0, 10, 10,
                            NULL, NULL, inst, NULL);
    if (!g.main || !g.osd) {
        MessageBoxW(NULL, L"Impossible de créer les fenêtres.", L"Window Scale",
                    MB_ICONERROR);
        return 1;
    }
    SetLayeredWindowAttributes(g.osd, 0, 230, LWA_ALPHA);

    screen = GetDC(NULL);
    dpi = GetDeviceCaps(screen, LOGPIXELSY);
    ReleaseDC(NULL, screen);
    g.osdFont = CreateFontW(-MulDiv(12, dpi, 72), 0, 0, 0, FW_SEMIBOLD,
                            FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                            CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");

    for (i = 0; i < HOTKEY_COUNT; i++) {
        if (!RegisterHotKey(g.main, HOTKEYS[i].id,
                            MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, HOTKEYS[i].vk)) {
            wcscat(failed, L"\n  ");
            wcscat(failed, HOTKEYS[i].name);
        }
    }
    if (failed[0]) {
        wchar_t text[400];
        _snwprintf(text, 399,
                   L"Ces raccourcis sont déjà utilisés par un autre programme :%ls",
                   failed);
        text[399] = L'\0';
        MessageBoxW(NULL, text, L"Window Scale", MB_ICONWARNING);
    }

    SetTimer(g.main, TIMER_CLIP, CLIP_PERIOD_MS, NULL);
    Osd(L"Window Scale lancé");

    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g.osdFont)
        DeleteObject(g.osdFont);
    return (int)msg.wParam;
}
