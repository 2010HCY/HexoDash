#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#define WIN32_LEAN_AND_MEAN
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif
#ifndef WINVER
#define WINVER _WIN32_WINNT
#endif
#ifndef _WIN32_IE
#define _WIN32_IE 0x0600
#endif

#include <windows.h>
#include <commctrl.h>
#include <richedit.h>
#include <wchar.h>
#include <wctype.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>
#include <string.h>
#include "resource.h"

#define IDC_POST             1001
#define IDC_DRAFT            1002
#define IDC_PAGE             1003
#define IDC_GENERATE         1004
#define IDC_DEPLOY           1005
#define IDC_SERVER           1006
#define IDC_CLEAN            1007
#define IDC_TAIL             1008
#define IDC_INFO             1009
#define IDC_RUN              1010
#define IDC_GENERATE_LABEL   1104
#define IDC_DEPLOY_LABEL     1105
#define IDC_SERVER_LABEL     1106
#define IDC_CLEAN_LABEL      1107
#define IDC_SEPARATOR        1205

#define WM_APP_APPEND        (WM_APP + 10)
#define WM_APP_PROCESS_DONE (WM_APP + 11)
#define WM_APP_EDIT_ENTER   (WM_APP + 12)

#define MAIN_CLIENT_W        220
#define MAIN_CLIENT_H        230
#define FONT_MAIN_PT         11
#define ENTRY_W              92
#define ENTRY_H              22
#define ENTRY_LEFT_MARGIN    3
#define ENTRY_RIGHT_MARGIN   3
#define LABEL_X              16
#define ENTRY_X              100
#define ROW_Y0               10
#define ROW_STEP             28
#define SEP_Y                (ROW_Y0 + ROW_STEP * 3 + 6)
#define CHECK_Y1             (SEP_Y + 16)
#define CHECK_Y2             (SEP_Y + 40)
#define CHECK_LABEL_L_X      16
#define CHECK_BOX_L_X        96
#define CHECK_LABEL_R_X      118
#define CHECK_BOX_R_X        188
#define TAIL_LABEL_X         14
#define TAIL_Y               (CHECK_Y2 + 24)
#define TAIL_ENTRY_X         86
#define TAIL_ENTRY_W         96
#define TAIL_ENTRY_H         22
#define INFO_SIZE            22
#define RUN_BUTTON_W         78
#define RUN_BUTTON_H         26
#define RUN_BUTTON_Y         (MAIN_CLIENT_H - 36)
#define TERMINAL_CLIENT_W    400
#define TERMINAL_CLIENT_H    250
#define POPUP_CLIENT_W       330
#define POPUP_CLIENT_H       430

#define COLOR_TERM_BG        RGB(0, 0, 0)
#define COLOR_TERM_FG        RGB(230, 230, 230)
#define COLOR_INFO           RGB(107, 114, 128)
#define COLOR_DISABLED       RGB(158, 158, 158)
#define COLOR_TOOLTIP_BG     RGB(17, 17, 17)
#define COLOR_TOOLTIP_FG     RGB(255, 255, 255)

typedef struct WBUF {
    WCHAR *data;
    size_t len;
    size_t cap;
} WBUF;

typedef struct BYTEBUF {
    char *data;
    size_t len;
    size_t cap;
} BYTEBUF;

static void WBufInit(WBUF *b)
{
    if (b == NULL) return;
    b->data = NULL;
    b->len = 0;
    b->cap = 0;
}

static void WBufFree(WBUF *b)
{
    if (b == NULL) return;
    free(b->data);
    b->data = NULL;
    b->len = 0;
    b->cap = 0;
}

static bool WBufReserve(WBUF *b, size_t extra)
{
    size_t need;
    size_t next;
    WCHAR *p;
    if (b == NULL || extra > (SIZE_MAX / sizeof(WCHAR)) - b->len - 1) return false;
    need = b->len + extra + 1;
    if (need <= b->cap) return true;
    next = (b->cap == 0) ? 256 : b->cap;
    while (next < need) {
        if (next > SIZE_MAX / 2) {
            next = need;
            break;
        }
        next *= 2;
    }
    p = (WCHAR *)realloc(b->data, next * sizeof(WCHAR));
    if (p == NULL) return false;
    b->data = p;
    b->cap = next;
    if (b->len == 0) b->data[0] = L'\0';
    return true;
}

static bool WBufAppendN(WBUF *b, const WCHAR *s, size_t n)
{
    if (s == NULL || n == 0) return true;
    if (!WBufReserve(b, n)) return false;
    memcpy(b->data + b->len, s, n * sizeof(WCHAR));
    b->len += n;
    b->data[b->len] = L'\0';
    return true;
}

static bool WBufAppend(WBUF *b, const WCHAR *s)
{
    return (s == NULL) ? true : WBufAppendN(b, s, wcslen(s));
}

static bool WBufAppendChar(WBUF *b, WCHAR c)
{
    return WBufAppendN(b, &c, 1);
}

static WCHAR *WBufDetach(WBUF *b)
{
    WCHAR *p;
    if (b == NULL) return NULL;
    if (b->data == NULL) {
        p = (WCHAR *)calloc(1, sizeof(WCHAR));
        return p;
    }
    p = b->data;
    b->data = NULL;
    b->len = 0;
    b->cap = 0;
    return p;
}

static void ByteBufInit(BYTEBUF *b)
{
    b->data = NULL;
    b->len = 0;
    b->cap = 0;
}

static void ByteBufReset(BYTEBUF *b)
{
    if (b == NULL) return;
    b->len = 0;
}

static void ByteBufFree(BYTEBUF *b)
{
    if (b == NULL) return;
    free(b->data);
    b->data = NULL;
    b->len = 0;
    b->cap = 0;
}

static bool ByteBufAppend(BYTEBUF *b, const char *s, size_t n)
{
    size_t need;
    size_t next;
    char *p;
    if (n == 0) return true;
    if (n > SIZE_MAX - b->len) return false;
    need = b->len + n;
    if (need > b->cap) {
        next = (b->cap == 0) ? 4096 : b->cap;
        while (next < need) {
            if (next > SIZE_MAX / 2) {
                next = need;
                break;
            }
            next *= 2;
        }
        p = (char *)realloc(b->data, next);
        if (p == NULL) return false;
        b->data = p;
        b->cap = next;
    }
    memcpy(b->data + b->len, s, n);
    b->len += n;
    return true;
}

static WCHAR *DuplicateWide(const WCHAR *s)
{
    size_t n;
    WCHAR *p;
    if (s == NULL) s = L"";
    n = wcslen(s);
    p = (WCHAR *)malloc((n + 1) * sizeof(WCHAR));
    if (p != NULL) memcpy(p, s, (n + 1) * sizeof(WCHAR));
    return p;
}

static WCHAR *TrimCopy(const WCHAR *s)
{
    const WCHAR *first;
    const WCHAR *last;
    size_t n;
    WCHAR *out;
    if (s == NULL) return DuplicateWide(L"");
    first = s;
    while (*first != L'\0' && iswspace((wint_t)*first)) ++first;
    last = first + wcslen(first);
    while (last > first && iswspace((wint_t)last[-1])) --last;
    n = (size_t)(last - first);
    out = (WCHAR *)malloc((n + 1) * sizeof(WCHAR));
    if (out == NULL) return NULL;
    if (n != 0) memcpy(out, first, n * sizeof(WCHAR));
    out[n] = L'\0';
    return out;
}

static WCHAR *GetWindowTextAlloc(HWND hwnd)
{
    int n = GetWindowTextLengthW(hwnd);
    WCHAR *s;
    if (n < 0) n = 0;
    s = (WCHAR *)calloc((size_t)n + 1, sizeof(WCHAR));
    if (s == NULL) return NULL;
    if (n > 0) GetWindowTextW(hwnd, s, n + 1);
    return s;
}

typedef struct ANSI_STATE {
    COLORREF fg;
    COLORREF bg;
    BOOL bold;
    BOOL underline;
} ANSI_STATE;

typedef struct APP_STATE APP_STATE;
typedef struct RUN_CONTEXT RUN_CONTEXT;

typedef struct POPUP_CONTEXT {
    HWND hwnd;
    HWND owner;
    HWND text;
    HFONT font;
    WCHAR *content;
    BOOL terminal;
    ANSI_STATE ansi;
} POPUP_CONTEXT;

struct RUN_CONTEXT {
    HWND hwnd;
    HWND edit;
    HWND stopButton;
    HWND copyButton;
    HANDLE process;
    HANDLE processThread;
    HANDLE readPipe;
    HANDLE job;
    HANDLE readerThread;
    WCHAR *command;
    WCHAR *title;
    WBUF output;
    ANSI_STATE ansi;
    volatile LONG stopRequested;
    BOOL finished;
    RUN_CONTEXT *next;
};

struct APP_STATE {
    HINSTANCE instance;
    HWND hwnd;
    HWND postEdit;
    HWND draftEdit;
    HWND pageEdit;
    HWND tailEdit;
    HWND generateCheck;
    HWND deployCheck;
    HWND serverCheck;
    HWND cleanCheck;
    HWND generateLabel;
    HWND deployLabel;
    HWND serverLabel;
    HWND cleanLabel;
    HWND infoLabel;
    HWND runButton;
    HWND tooltip;
    HFONT mainFont;
    HFONT infoFont;
    HFONT tooltipFont;
    RUN_CONTEXT *runs;
    BOOL closeWhenRunEnds;
    unsigned int modalCount;
};

static APP_STATE g_app;

static void RemoveSystemMenuCommand(HWND hwnd, UINT command)
{
    HMENU systemMenu = GetSystemMenu(hwnd, FALSE);
    if (systemMenu != NULL) {
        DeleteMenu(systemMenu, command, MF_BYCOMMAND);
    }
}

static void HideMaximizeButton(HWND hwnd)
{
    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);

    SetWindowLongPtrW(hwnd, GWL_STYLE, style & ~((LONG_PTR)WS_MAXIMIZEBOX));
    RemoveSystemMenuCommand(hwnd, SC_MAXIMIZE);
    SetWindowPos(hwnd, NULL, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
}

static void CenterOverOwner(HWND hwnd, HWND owner, int clientW, int clientH)
{
    RECT wr = { 0, 0, clientW, clientH };
    DWORD style = (DWORD)GetWindowLongPtrW(hwnd, GWL_STYLE);
    DWORD exStyle = (DWORD)GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    int x;
    int y;
    RECT ownerRect;
    AdjustWindowRectEx(&wr, style, FALSE, exStyle);
    if (owner != NULL && IsWindow(owner) && GetWindowRect(owner, &ownerRect)) {
        x = ownerRect.left + ((ownerRect.right - ownerRect.left) - (wr.right - wr.left)) / 2;
        y = ownerRect.top + ((ownerRect.bottom - ownerRect.top) - (wr.bottom - wr.top)) / 2;
    } else {
        x = (GetSystemMetrics(SM_CXSCREEN) - (wr.right - wr.left)) / 2;
        y = (GetSystemMetrics(SM_CYSCREEN) - (wr.bottom - wr.top)) / 2;
    }
    SetWindowPos(hwnd, NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

static HFONT CreatePointFont(int points, const WCHAR *face)
{
    HDC hdc = GetDC(NULL);
    int dpi = 96;
    HFONT font;
    if (hdc != NULL) {
        dpi = GetDeviceCaps(hdc, LOGPIXELSY);
        ReleaseDC(NULL, hdc);
    }
    font = CreateFontW(-MulDiv(points, dpi, 72), 0, 0, 0, FW_NORMAL,
        FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE, face);
    return font;
}

static void SetControlFont(HWND control, HFONT font)
{
    if (control != NULL && font != NULL) SendMessageW(control, WM_SETFONT, (WPARAM)font, TRUE);
}

static void SetMainIcon(HWND hwnd)
{
    HICON iconBig = (HICON)LoadImageW(g_app.instance, MAKEINTRESOURCEW(IDI_APP_ICON), IMAGE_ICON,
                                     GetSystemMetrics(SM_CXICON), GetSystemMetrics(SM_CYICON), LR_SHARED);
    HICON iconSmall = (HICON)LoadImageW(g_app.instance, MAKEINTRESOURCEW(IDI_APP_ICON), IMAGE_ICON,
                                       GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), LR_SHARED);
    if (iconBig != NULL) SendMessageW(hwnd, WM_SETICON, ICON_BIG, (LPARAM)iconBig);
    if (iconSmall != NULL) SendMessageW(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)iconSmall);
}

static WCHAR *GetApplicationDirectory(void)
{
    DWORD cap = 512;
    WCHAR *path = NULL;
    DWORD n;
    for (;;) {
        WCHAR *next = (WCHAR *)realloc(path, (size_t)cap * sizeof(WCHAR));
        if (next == NULL) {
            free(path);
            return DuplicateWide(L".");
        }
        path = next;
        n = GetModuleFileNameW(NULL, path, cap);
        if (n == 0) {
            free(path);
            return DuplicateWide(L".");
        }
        if (n < cap - 1) break;
        if (cap > 32768) {
            free(path);
            return DuplicateWide(L".");
        }
        cap *= 2;
    }
    while (n > 0 && path[n - 1] != L'\\' && path[n - 1] != L'/') --n;
    if (n == 0) {
        free(path);
        return DuplicateWide(L".");
    }
    path[n] = L'\0';
    return path;
}

static void ShowLastError(HWND owner, const WCHAR *title, DWORD errorCode)
{
    WCHAR *message = NULL;
    DWORD n = FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM |
                              FORMAT_MESSAGE_IGNORE_INSERTS,
                              NULL, errorCode, 0, (LPWSTR)&message, 0, NULL);
    if (n == 0 || message == NULL) {
        MessageBoxW(owner, L"发生未知 Windows 错误。", title, MB_OK | MB_ICONERROR);
    } else {
        MessageBoxW(owner, message, title, MB_OK | MB_ICONERROR);
        LocalFree(message);
    }
}

static const COLORREF kAnsiColors[16] = {
    RGB(0, 0, 0),       RGB(205, 49, 49),   RGB(13, 188, 121),  RGB(229, 229, 16),
    RGB(36, 114, 200),  RGB(188, 63, 188),  RGB(17, 168, 205),  RGB(229, 229, 229),
    RGB(102, 102, 102), RGB(241, 76, 76),   RGB(35, 209, 139),   RGB(245, 245, 67),
    RGB(59, 142, 234),  RGB(214, 112, 214), RGB(41, 184, 219),   RGB(255, 255, 255)
};

static void ResetAnsi(ANSI_STATE *state)
{
    state->fg = COLOR_TERM_FG;
    state->bg = COLOR_TERM_BG;
    state->bold = FALSE;
    state->underline = FALSE;
}

static void SetRichEditFormat(HWND edit, const ANSI_STATE *state)
{
    CHARFORMAT2W cf;
    ZeroMemory(&cf, sizeof(cf));
    cf.cbSize = sizeof(cf);
    cf.dwMask = CFM_COLOR | CFM_BACKCOLOR | CFM_BOLD | CFM_UNDERLINE;
    cf.dwEffects = 0;
    cf.crTextColor = state->fg;
    cf.crBackColor = state->bg;
    if (state->bold) cf.dwEffects |= CFE_BOLD;
    if (state->underline) cf.dwEffects |= CFE_UNDERLINE;
    SendMessageW(edit, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);
}

static void RichEditAppendRun(HWND edit, const WCHAR *text, size_t length, const ANSI_STATE *state)
{
    WCHAR *tmp;
    if (length == 0 || edit == NULL) return;
    tmp = (WCHAR *)malloc((length + 1) * sizeof(WCHAR));
    if (tmp == NULL) return;
    memcpy(tmp, text, length * sizeof(WCHAR));
    tmp[length] = L'\0';
    SendMessageW(edit, EM_SETSEL, (WPARAM)-1, (LPARAM)-1);
    SetRichEditFormat(edit, state);
    SendMessageW(edit, EM_REPLACESEL, FALSE, (LPARAM)tmp);
    free(tmp);
}

static int ParseAnsiNumber(const WCHAR *s, size_t n)
{
    int value = 0;
    size_t i;
    if (n == 0) return 0;
    for (i = 0; i < n; ++i) {
        if (s[i] < L'0' || s[i] > L'9') return -1;
        if (value > 100000) return -1;
        value = value * 10 + (int)(s[i] - L'0');
    }
    return value;
}

static void ApplySgr(ANSI_STATE *state, const WCHAR *params, size_t length)
{
    size_t start = 0;
    size_t i;
    if (length == 0) {
        ResetAnsi(state);
        return;
    }
    for (i = 0; i <= length; ++i) {
        if (i == length || params[i] == L';') {
            int p = ParseAnsiNumber(params + start, i - start);
            if (p == 0) ResetAnsi(state);
            else if (p == 1) state->bold = TRUE;
            else if (p == 22) state->bold = FALSE;
            else if (p == 4) state->underline = TRUE;
            else if (p == 24) state->underline = FALSE;
            else if (p >= 30 && p <= 37) state->fg = kAnsiColors[p - 30];
            else if (p >= 90 && p <= 97) state->fg = kAnsiColors[p - 90 + 8];
            else if (p >= 40 && p <= 47) state->bg = kAnsiColors[p - 40];
            else if (p >= 100 && p <= 107) state->bg = kAnsiColors[p - 100 + 8];
            else if (p == 39) state->fg = COLOR_TERM_FG;
            else if (p == 49) state->bg = COLOR_TERM_BG;
            start = i + 1;
        }
    }
}

static void AppendAnsi(HWND edit, const WCHAR *text, ANSI_STATE *state)
{
    size_t i = 0;
    size_t segment = 0;
    size_t n;
    if (text == NULL || state == NULL) return;
    n = wcslen(text);
    while (i < n) {
        if (text[i] == 0x1B && i + 1 < n && text[i + 1] == L'[') {
            size_t j = i + 2;
            while (j < n && text[j] != L'm' && text[j] != L'\n' && text[j] != L'\r') ++j;
            if (j < n && text[j] == L'm') {
                RichEditAppendRun(edit, text + segment, i - segment, state);
                ApplySgr(state, text + i + 2, j - (i + 2));
                i = j + 1;
                segment = i;
                continue;
            }
        }
        ++i;
    }
    RichEditAppendRun(edit, text + segment, n - segment, state);
    SendMessageW(edit, EM_SCROLLCARET, 0, 0);
}

static WCHAR *DecodeWithCodePage(UINT codePage, const char *bytes, int length, DWORD flags)
{
    int count;
    int written;
    WCHAR *result;
    if (length <= 0) return DuplicateWide(L"");
    count = MultiByteToWideChar(codePage, flags, bytes, length, NULL, 0);
    if (count <= 0) return NULL;
    result = (WCHAR *)malloc(((size_t)count + 1) * sizeof(WCHAR));
    if (result == NULL) return NULL;
    written = MultiByteToWideChar(codePage, flags, bytes, length, result, count);
    if (written <= 0) {
        free(result);
        return NULL;
    }
    result[written] = L'\0';
    return result;
}

static WCHAR *DecodeBest(const char *bytes, size_t length)
{
    WCHAR *result = NULL;
    int n;
    if (bytes == NULL) return DuplicateWide(L"");
    if (length > (size_t)INT_MAX) length = (size_t)INT_MAX;
    n = (int)length;
    result = DecodeWithCodePage(CP_UTF8, bytes, n, MB_ERR_INVALID_CHARS);
    if (result != NULL) return result;
    result = DecodeWithCodePage(54936, bytes, n, MB_ERR_INVALID_CHARS);
    if (result != NULL) return result;
    result = DecodeWithCodePage(936, bytes, n, MB_ERR_INVALID_CHARS);
    if (result != NULL) return result;
    result = DecodeWithCodePage(CP_ACP, bytes, n, 0);
    if (result != NULL) return result;
    return DecodeWithCodePage(CP_UTF8, bytes, n, 0);
}

static HWND CreateLabel(HWND parent, int id, const WCHAR *text, int x, int y, int w, int h,
                        BOOL clickable)
{
    HWND control = CreateWindowExW(0, L"STATIC", text,
        WS_CHILD | WS_VISIBLE | SS_LEFT | (clickable ? SS_NOTIFY : 0),
        x, y, w, h, parent, (HMENU)(INT_PTR)id, g_app.instance, NULL);
    SetControlFont(control, g_app.mainFont);
    return control;
}

static HWND CreateEdit(HWND parent, int id, int x, int y, int w, int h)
{
    HWND control = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
        x, y, w, h, parent, (HMENU)(INT_PTR)id, g_app.instance, NULL);
    SetControlFont(control, g_app.mainFont);
    SendMessageW(control, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN,
                 MAKELONG(ENTRY_LEFT_MARGIN, ENTRY_RIGHT_MARGIN));
    return control;
}

static HWND CreateCheck(HWND parent, int id, int x, int y)
{
    return CreateWindowExW(0, L"BUTTON", L"",
        WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX,
        x, y, 16, 18, parent, (HMENU)(INT_PTR)id, g_app.instance, NULL);
}

static void BuildMainControls(HWND hwnd)
{
    int buttonX = (MAIN_CLIENT_W - RUN_BUTTON_W) / 2;
    HWND separator;
    g_app.postEdit = CreateEdit(hwnd, IDC_POST, ENTRY_X, ROW_Y0, ENTRY_W, ENTRY_H);
    g_app.draftEdit = CreateEdit(hwnd, IDC_DRAFT, ENTRY_X, ROW_Y0 + ROW_STEP, ENTRY_W, ENTRY_H);
    g_app.pageEdit = CreateEdit(hwnd, IDC_PAGE, ENTRY_X, ROW_Y0 + ROW_STEP * 2, ENTRY_W, ENTRY_H);

    CreateLabel(hwnd, 1201, L"新建文章", LABEL_X, ROW_Y0, 80, 22, FALSE);
    CreateLabel(hwnd, 1202, L"新建草稿", LABEL_X, ROW_Y0 + ROW_STEP, 80, 22, FALSE);
    CreateLabel(hwnd, 1203, L"新建页面", LABEL_X, ROW_Y0 + ROW_STEP * 2, 80, 22, FALSE);

    separator = CreateWindowExW(0, L"STATIC", L"", WS_CHILD | WS_VISIBLE | SS_OWNERDRAW,
        8, SEP_Y, MAIN_CLIENT_W - 16, 2, hwnd, (HMENU)(INT_PTR)IDC_SEPARATOR,
        g_app.instance, NULL);
    (void)separator;

    g_app.generateLabel = CreateLabel(hwnd, IDC_GENERATE_LABEL, L"生成页面",
        CHECK_LABEL_L_X, CHECK_Y1, 78, 22, TRUE);
    g_app.generateCheck = CreateCheck(hwnd, IDC_GENERATE, CHECK_BOX_L_X, CHECK_Y1 + 1);
    g_app.deployLabel = CreateLabel(hwnd, IDC_DEPLOY_LABEL, L"上传仓库",
        CHECK_LABEL_R_X, CHECK_Y1, 68, 22, TRUE);
    g_app.deployCheck = CreateCheck(hwnd, IDC_DEPLOY, CHECK_BOX_R_X, CHECK_Y1 + 1);

    g_app.serverLabel = CreateLabel(hwnd, IDC_SERVER_LABEL, L"本地预览",
        CHECK_LABEL_L_X, CHECK_Y2, 78, 22, TRUE);
    g_app.serverCheck = CreateCheck(hwnd, IDC_SERVER, CHECK_BOX_L_X, CHECK_Y2 + 1);
    g_app.cleanLabel = CreateLabel(hwnd, IDC_CLEAN_LABEL, L"清理缓存",
        CHECK_LABEL_R_X, CHECK_Y2, 68, 22, TRUE);
    g_app.cleanCheck = CreateCheck(hwnd, IDC_CLEAN, CHECK_BOX_R_X, CHECK_Y2 + 1);

    CreateLabel(hwnd, 1204, L"尾部参数", TAIL_LABEL_X, TAIL_Y + 4, 72, 22, FALSE);
    g_app.tailEdit = CreateEdit(hwnd, IDC_TAIL, TAIL_ENTRY_X, TAIL_Y + 2,
                                TAIL_ENTRY_W, TAIL_ENTRY_H);

    g_app.infoLabel = CreateWindowExW(0, L"STATIC", L"ⓘ",
        WS_CHILD | WS_VISIBLE | SS_CENTER | SS_NOTIFY,
        TAIL_ENTRY_X + TAIL_ENTRY_W + 6, TAIL_Y - 1, INFO_SIZE, TAIL_ENTRY_H,
        hwnd, (HMENU)(INT_PTR)IDC_INFO, g_app.instance, NULL);
    SetControlFont(g_app.infoLabel, g_app.infoFont);

    g_app.runButton = CreateWindowExW(0, L"BUTTON", L"运行",
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
        buttonX, RUN_BUTTON_Y, RUN_BUTTON_W, RUN_BUTTON_H,
        hwnd, (HMENU)(INT_PTR)IDC_RUN, g_app.instance, NULL);
    SetControlFont(g_app.runButton, g_app.mainFont);
}

static void UpdateMutualExclusion(void)
{
    BOOL server = (SendMessageW(g_app.serverCheck, BM_GETCHECK, 0, 0) == BST_CHECKED);
    BOOL deploy = (SendMessageW(g_app.deployCheck, BM_GETCHECK, 0, 0) == BST_CHECKED);
    if (server && deploy) {
        deploy = FALSE;
        SendMessageW(g_app.deployCheck, BM_SETCHECK, BST_UNCHECKED, 0);
    }
    EnableWindow(g_app.deployCheck, !server);
    EnableWindow(g_app.deployLabel, !server);
    EnableWindow(g_app.serverCheck, !deploy);
    EnableWindow(g_app.serverLabel, !deploy);
    InvalidateRect(g_app.hwnd, NULL, TRUE);
}

static void ToggleCheckFromLabel(HWND check)
{
    LRESULT state = SendMessageW(check, BM_GETCHECK, 0, 0);
    SendMessageW(check, BM_SETCHECK, state == BST_CHECKED ? BST_UNCHECKED : BST_CHECKED, 0);
    if (check == g_app.serverCheck && SendMessageW(check, BM_GETCHECK, 0, 0) == BST_CHECKED)
        SendMessageW(g_app.deployCheck, BM_SETCHECK, BST_UNCHECKED, 0);
    else if (check == g_app.deployCheck && SendMessageW(check, BM_GETCHECK, 0, 0) == BST_CHECKED)
        SendMessageW(g_app.serverCheck, BM_SETCHECK, BST_UNCHECKED, 0);
    UpdateMutualExclusion();
}

static void HandleCheckClick(HWND check)
{
    if (check == g_app.serverCheck && SendMessageW(check, BM_GETCHECK, 0, 0) == BST_CHECKED)
        SendMessageW(g_app.deployCheck, BM_SETCHECK, BST_UNCHECKED, 0);
    else if (check == g_app.deployCheck && SendMessageW(check, BM_GETCHECK, 0, 0) == BST_CHECKED)
        SendMessageW(g_app.serverCheck, BM_SETCHECK, BST_UNCHECKED, 0);
    UpdateMutualExclusion();
}

static LRESULT CALLBACK EntrySubclassProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam,
                                          UINT_PTR subclassId, DWORD_PTR refData)
{
    (void)subclassId;
    (void)refData;
    (void)lParam;
    if (msg == WM_KEYDOWN && wParam == VK_RETURN) {
        PostMessageW(GetParent(hwnd), WM_APP_EDIT_ENTER, 0, 0);
        return 0;
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

static LRESULT CALLBACK InfoSubclassProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam,
                                         UINT_PTR subclassId, DWORD_PTR refData)
{
    (void)wParam;
    (void)lParam;
    (void)subclassId;
    (void)refData;
    if (msg == WM_SETCURSOR) {
        SetCursor(LoadCursorW(NULL, IDC_HAND));
        return TRUE;
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

#define HandCursorSubclassProc InfoSubclassProc

static const WCHAR kTailHelp[] =
    L"Hexo 全局参数\r\n"
    L"--config   自定义配置文件的路径\r\n"
    L"--cwd      指定 Hexo 网站的根目录\r\n"
    L"--debug    启用调试模式输出日志\r\n"
    L"--draft    包含草稿文件生成页面\r\n"
    L"--safe     安全模式不加载插件脚本\r\n"
    L"--silent   静默运行隐藏输出信息\r\n\r\n"
    L"New (新建)\r\n"
    L"--path      自定义新建内容文件路径\r\n"
    L"--replace   强制替换现有文件\r\n"
    L"--slug      自定义文章 URL 部分\r\n\r\n"
    L"Generate (生成)\r\n"
    L"--deploy    生成完成后执行部署\r\n"
    L"--watch     监听并自动重新生成\r\n"
    L"--force     忽略文件缓存重新生成页面\r\n"
    L"--bail      遇到未处理异常中止\r\n\r\n"
    L"Deploy (部署)\r\n"
    L"--generate  部署前先生成静态文件\r\n\r\n"
    L"Server (服务器)\r\n"
    L"--port      指定运行端口\r\n"
    L"--host      指定运行IP\r\n"
    L"--static    禁用监听文件变化\r\n"
    L"--log       启用日志，输出事件信息";

static void ShowTailInfo(void);

static void BuildTooltip(HWND hwnd)
{
    TOOLINFOW tool;
    g_app.tooltip = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        TOOLTIPS_CLASSW, NULL, WS_POPUP | TTS_ALWAYSTIP | TTS_NOPREFIX,
        CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        hwnd, NULL, g_app.instance, NULL);
    if (g_app.tooltip == NULL) return;
    g_app.tooltipFont = CreatePointFont(9, L"Adobe Song Std L");
    SetControlFont(g_app.tooltip, g_app.tooltipFont);
    SendMessageW(g_app.tooltip, TTM_SETMAXTIPWIDTH, 0, 260);
    SendMessageW(g_app.tooltip, TTM_SETTIPBKCOLOR, COLOR_TOOLTIP_BG, 0);
    SendMessageW(g_app.tooltip, TTM_SETTIPTEXTCOLOR, COLOR_TOOLTIP_FG, 0);
    SendMessageW(g_app.tooltip, TTM_SETDELAYTIME, TTDT_INITIAL, 150);
    ZeroMemory(&tool, sizeof(tool));
    tool.cbSize = sizeof(tool);
    tool.uFlags = TTF_IDISHWND | TTF_SUBCLASS;
    tool.hwnd = hwnd;
    tool.uId = (UINT_PTR)g_app.infoLabel;
    tool.lpszText = (LPWSTR)L"尾部参数大全";
    SendMessageW(g_app.tooltip, TTM_ADDTOOLW, 0, (LPARAM)&tool);
}

static LRESULT CALLBACK PopupProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    POPUP_CONTEXT *ctx = (POPUP_CONTEXT *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    if (msg == WM_NCCREATE) {
        CREATESTRUCTW *cs = (CREATESTRUCTW *)lParam;
        ctx = (POPUP_CONTEXT *)cs->lpCreateParams;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)ctx);
        ctx->hwnd = hwnd;
    }
    switch (msg) {
    case WM_CREATE: {
        RECT rc;
        GetClientRect(hwnd, &rc);
        if (ctx->terminal) {
            ctx->text = CreateWindowExW(WS_EX_CLIENTEDGE, L"RICHEDIT50W", L"",
                WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL |
                ES_READONLY | ES_NOHIDESEL,
                10, 10, (rc.right - rc.left) - 20, (rc.bottom - rc.top) - 20,
                hwnd, NULL, g_app.instance, NULL);
            if (ctx->text != NULL) {
                CHARFORMAT2W cf;
                SendMessageW(ctx->text, EM_SETBKGNDCOLOR, 0, COLOR_TERM_BG);
                ZeroMemory(&cf, sizeof(cf));
                cf.cbSize = sizeof(cf);
                cf.dwMask = CFM_FACE | CFM_SIZE | CFM_COLOR | CFM_BACKCOLOR;
                cf.yHeight = 180;
                cf.crTextColor = COLOR_TERM_FG;
                cf.crBackColor = COLOR_TERM_BG;
                wcscpy(cf.szFaceName, L"Lucida Console");
                SendMessageW(ctx->text, EM_SETCHARFORMAT, SCF_ALL, (LPARAM)&cf);
                ResetAnsi(&ctx->ansi);
                AppendAnsi(ctx->text, ctx->content != NULL ? ctx->content : L"", &ctx->ansi);
                SendMessageW(ctx->text, EM_SETSEL, 0, 0);
            }
        } else {
            ctx->text = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
                WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL |
                ES_READONLY,
                10, 10, (rc.right - rc.left) - 20, (rc.bottom - rc.top) - 20,
                hwnd, NULL, g_app.instance, NULL);
            if (ctx->text != NULL) {
                SetControlFont(ctx->text, ctx->font);
                SendMessageW(ctx->text, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN,
                             MAKELONG(4, 4));
                SetWindowTextW(ctx->text, ctx->content != NULL ? ctx->content : L"");
                SendMessageW(ctx->text, EM_SETSEL, 0, 0);
            }
        }
        return 0;
    }
    case WM_SIZE:
        if (ctx != NULL && ctx->text != NULL) {
            MoveWindow(ctx->text, 10, 10, LOWORD(lParam) - 20, HIWORD(lParam) - 20, TRUE);
        }
        return 0;
    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        if (ctx != NULL && ctx->owner != NULL && IsWindow(ctx->owner)) {
            if (g_app.modalCount > 0) --g_app.modalCount;
            EnableWindow(ctx->owner, g_app.modalCount == 0);
            if (g_app.modalCount == 0) {
                SetActiveWindow(ctx->owner);
                SetFocus(ctx->owner);
            }
        }
        return 0;
    case WM_NCDESTROY:
        if (ctx != NULL) {
            if (ctx->font != NULL) DeleteObject(ctx->font);
            free(ctx->content);
            free(ctx);
        }
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static BOOL RegisterPopupClass(void)
{
    WNDCLASSEXW wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = PopupProc;
    wc.hInstance = g_app.instance;
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hIcon = LoadIconW(g_app.instance, MAKEINTRESOURCEW(IDI_APP_ICON));
    wc.hIconSm = wc.hIcon;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = L"HexoDashTextPopup";
    return RegisterClassExW(&wc) != 0 || GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
}

static void ShowPopup(BOOL terminal, const WCHAR *title, const WCHAR *content,
                      int clientW, int clientH)
{
    POPUP_CONTEXT *ctx;
    HWND hwnd;
    RECT wr = { 0, 0, clientW, clientH };
    DWORD style = (WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX) | WS_CLIPCHILDREN;
    DWORD exStyle = WS_EX_APPWINDOW;
    if (!RegisterPopupClass()) return;
    ctx = (POPUP_CONTEXT *)calloc(1, sizeof(*ctx));
    if (ctx == NULL) return;
    ctx->owner = g_app.hwnd;
    ctx->terminal = terminal;
    ctx->content = DuplicateWide(content != NULL ? content : L"");
    if (!terminal) ctx->font = CreatePointFont(12, L"Microsoft YaHei UI");
    if (ctx->content == NULL) {
        free(ctx);
        return;
    }
    AdjustWindowRectEx(&wr, style, FALSE, exStyle);
    EnableWindow(g_app.hwnd, FALSE);
    ++g_app.modalCount;
    hwnd = CreateWindowExW(exStyle, L"HexoDashTextPopup", title, style,
        CW_USEDEFAULT, CW_USEDEFAULT, wr.right - wr.left, wr.bottom - wr.top,
        g_app.hwnd, NULL, g_app.instance, ctx);
    if (hwnd == NULL) {
        if (g_app.modalCount > 0) --g_app.modalCount;
        EnableWindow(g_app.hwnd, g_app.modalCount == 0);
        if (ctx->font != NULL) DeleteObject(ctx->font);
        free(ctx->content);
        free(ctx);
        return;
    }
    HideMaximizeButton(hwnd);
    CenterOverOwner(hwnd, g_app.hwnd, clientW, clientH);
    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);
    if (ctx->text != NULL) SetFocus(ctx->text);
}

static void ShowTailInfo(void)
{
    ShowPopup(FALSE, L"尾部参数大全", kTailHelp, POPUP_CLIENT_W, POPUP_CLIENT_H);
}

static BOOL CreateCommandProcess(RUN_CONTEXT *ctx, const WCHAR *workingDirectory)
{
    WCHAR *comspec = NULL;
    DWORD n = GetEnvironmentVariableW(L"COMSPEC", NULL, 0);
    WBUF commandLine;
    STARTUPINFOW si;
    PROCESS_INFORMATION pi;
    SECURITY_ATTRIBUTES sa;
    HANDLE writePipe = NULL;
    HANDLE nullInput = INVALID_HANDLE_VALUE;
    BOOL created;
    DWORD flags = CREATE_NO_WINDOW | CREATE_NEW_PROCESS_GROUP | CREATE_UNICODE_ENVIRONMENT |
                  CREATE_SUSPENDED;

    if (n > 0) {
        comspec = (WCHAR *)calloc((size_t)n + 1, sizeof(WCHAR));
        if (comspec != NULL) GetEnvironmentVariableW(L"COMSPEC", comspec, n + 1);
    }
    if (comspec == NULL || comspec[0] == L'\0') {
        WCHAR sysDir[MAX_PATH + 1];
        UINT got = GetSystemDirectoryW(sysDir, MAX_PATH);
        if (got == 0 || got >= MAX_PATH) {
            free(comspec);
            return FALSE;
        }
        wcscat(sysDir, L"\\cmd.exe");
        free(comspec);
        comspec = DuplicateWide(sysDir);
        if (comspec == NULL) return FALSE;
    }

    WBufInit(&commandLine);
    WBufAppendChar(&commandLine, L'"');
    WBufAppend(&commandLine, comspec);
    WBufAppend(&commandLine, L"\" /S /C ");
    WBufAppend(&commandLine, ctx->command != NULL ? ctx->command : L"");

    ZeroMemory(&sa, sizeof(sa));
    sa.nLength = sizeof(sa);
    sa.bInheritHandle = TRUE;
    if (!CreatePipe(&ctx->readPipe, &writePipe, &sa, 0)) {
        DWORD errorCode = GetLastError();
        WBufFree(&commandLine);
        free(comspec);
        SetLastError(errorCode);
        return FALSE;
    }
    SetHandleInformation(ctx->readPipe, HANDLE_FLAG_INHERIT, 0);
    nullInput = CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                           &sa, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (nullInput == INVALID_HANDLE_VALUE) nullInput = GetStdHandle(STD_INPUT_HANDLE);

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW | STARTF_USESTDHANDLES;
    si.wShowWindow = SW_HIDE;
    si.hStdInput = nullInput;
    si.hStdOutput = writePipe;
    si.hStdError = writePipe;
    ZeroMemory(&pi, sizeof(pi));

    created = CreateProcessW(comspec, commandLine.data, NULL, NULL, TRUE, flags,
                             NULL, workingDirectory, &si, &pi);
    if (nullInput != INVALID_HANDLE_VALUE && nullInput != GetStdHandle(STD_INPUT_HANDLE))
        CloseHandle(nullInput);
    CloseHandle(writePipe);
    WBufFree(&commandLine);
    free(comspec);
    if (!created) {
        DWORD errorCode = GetLastError();
        CloseHandle(ctx->readPipe);
        ctx->readPipe = NULL;
        SetLastError(errorCode);
        return FALSE;
    }

    ctx->process = pi.hProcess;
    ctx->processThread = pi.hThread;
    ctx->job = CreateJobObjectW(NULL, NULL);
    if (ctx->job != NULL) {
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits;
        ZeroMemory(&limits, sizeof(limits));
        limits.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        SetInformationJobObject(ctx->job, JobObjectExtendedLimitInformation,
                                &limits, sizeof(limits));
        if (!AssignProcessToJobObject(ctx->job, ctx->process)) {
            CloseHandle(ctx->job);
            ctx->job = NULL;
        }
    }
    if (ResumeThread(ctx->processThread) == (DWORD)-1) {
        DWORD errorCode = GetLastError();
        if (ctx->job != NULL) TerminateJobObject(ctx->job, 1);
        else TerminateProcess(ctx->process, 1);
        WaitForSingleObject(ctx->process, 3000);
        if (ctx->readPipe != NULL) {
            CloseHandle(ctx->readPipe);
            ctx->readPipe = NULL;
        }
        SetLastError(errorCode);
        return FALSE;
    }
    return TRUE;
}

static WCHAR *DecodeAndResetLine(BYTEBUF *line)
{
    WCHAR *result = DecodeBest(line->data, line->len);
    ByteBufReset(line);
    return result;
}

static DWORD WINAPI ReaderThreadProc(LPVOID parameter)
{
    RUN_CONTEXT *ctx = (RUN_CONTEXT *)parameter;
    BYTEBUF line;
    char block[4096];
    DWORD readCount = 0;
    BOOL ok;
    DWORD exitCode = 1;
    ByteBufInit(&line);

    for (;;) {
        DWORD i;
        ok = ReadFile(ctx->readPipe, block, (DWORD)sizeof(block), &readCount, NULL);
        if (!ok || readCount == 0) break;
        for (i = 0; i < readCount; ++i) {
            if (!ByteBufAppend(&line, &block[i], 1)) continue;
            if (block[i] == '\n') {
                WCHAR *decoded = DecodeAndResetLine(&line);
                if (decoded != NULL) {
                    if (!PostMessageW(ctx->hwnd, WM_APP_APPEND, 0, (LPARAM)decoded)) free(decoded);
                }
            }
        }
    }
    if (line.len > 0) {
        WCHAR *decoded = DecodeAndResetLine(&line);
        if (decoded != NULL) {
            if (!PostMessageW(ctx->hwnd, WM_APP_APPEND, 0, (LPARAM)decoded)) free(decoded);
        }
    }
    ByteBufFree(&line);
    if (ctx->readPipe != NULL) {
        CloseHandle(ctx->readPipe);
        ctx->readPipe = NULL;
    }
    if (ctx->process != NULL) {
        WaitForSingleObject(ctx->process, INFINITE);
        if (!GetExitCodeProcess(ctx->process, &exitCode)) exitCode = 1;
    }
    PostMessageW(ctx->hwnd, WM_APP_PROCESS_DONE, (WPARAM)exitCode, (LPARAM)ctx);
    return 0;
}

static void RequestStop(RUN_CONTEXT *ctx)
{
    if (ctx == NULL || ctx->finished) return;
    InterlockedExchange(&ctx->stopRequested, 1);
    if (ctx->job != NULL) {
        TerminateJobObject(ctx->job, 1);
    } else if (ctx->process != NULL) {
        WCHAR pidText[32];
        WBUF taskkill;
        WBufInit(&taskkill);
        swprintf(pidText, 32, L"%lu", (unsigned long)GetProcessId(ctx->process));
        pidText[31] = L'\0';
        WBufAppend(&taskkill, L"taskkill.exe /PID ");
        WBufAppend(&taskkill, pidText);
        WBufAppend(&taskkill, L" /T /F");
        if (taskkill.data != NULL) {
            STARTUPINFOW si;
            PROCESS_INFORMATION pi;
            ZeroMemory(&si, sizeof(si));
            si.cb = sizeof(si);
            si.dwFlags = STARTF_USESHOWWINDOW;
            si.wShowWindow = SW_HIDE;
            ZeroMemory(&pi, sizeof(pi));
            if (CreateProcessW(NULL, taskkill.data, NULL, NULL, FALSE, CREATE_NO_WINDOW,
                               NULL, NULL, &si, &pi)) {
                WaitForSingleObject(pi.hProcess, 3000);
                CloseHandle(pi.hThread);
                CloseHandle(pi.hProcess);
            }
        }
        WBufFree(&taskkill);
        if (WaitForSingleObject(ctx->process, 0) == WAIT_TIMEOUT)
            TerminateProcess(ctx->process, 1);
    }
}

static void AppendRunOutput(RUN_CONTEXT *ctx, const WCHAR *text)
{
    size_t n;
    if (ctx == NULL || text == NULL) return;
    n = wcslen(text);
    WBufAppendN(&ctx->output, text, n);
    if (ctx->edit != NULL && IsWindow(ctx->edit))
        AppendAnsi(ctx->edit, text, &ctx->ansi);
}

static void DestroyRunContext(RUN_CONTEXT *ctx)
{
    if (ctx == NULL) return;
    if (ctx->processThread != NULL) CloseHandle(ctx->processThread);
    if (ctx->process != NULL) CloseHandle(ctx->process);
    if (ctx->job != NULL) CloseHandle(ctx->job);
    if (ctx->readerThread != NULL) CloseHandle(ctx->readerThread);
    WBufFree(&ctx->output);
    free(ctx->command);
    free(ctx->title);
    free(ctx);
}

static void AddRunContext(RUN_CONTEXT *ctx)
{
    if (ctx == NULL) return;
    ctx->next = g_app.runs;
    g_app.runs = ctx;
}

static void RemoveRunContext(RUN_CONTEXT *ctx)
{
    RUN_CONTEXT **link = &g_app.runs;
    while (*link != NULL) {
        if (*link == ctx) {
            *link = ctx->next;
            ctx->next = NULL;
            return;
        }
        link = &(*link)->next;
    }
}

static void InitTerminalEdit(HWND edit)
{
    CHARFORMAT2W cf;
    SendMessageW(edit, EM_SETBKGNDCOLOR, 0, COLOR_TERM_BG);
    ZeroMemory(&cf, sizeof(cf));
    cf.cbSize = sizeof(cf);
    cf.dwMask = CFM_FACE | CFM_SIZE | CFM_COLOR | CFM_BACKCOLOR;
    cf.yHeight = 180;
    cf.crTextColor = COLOR_TERM_FG;
    cf.crBackColor = COLOR_TERM_BG;
    wcscpy(cf.szFaceName, L"Lucida Console");
    SendMessageW(edit, EM_SETCHARFORMAT, SCF_ALL, (LPARAM)&cf);
    SendMessageW(edit, EM_SETSEL, 0, 0);
}

static void CopyRunOutput(RUN_CONTEXT *ctx)
{
    size_t bytes;
    HGLOBAL memory;
    WCHAR *target;
    if (ctx == NULL) return;
    bytes = (ctx->output.len + 1) * sizeof(WCHAR);
    memory = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (memory == NULL) {
        MessageBoxW(ctx->hwnd, L"无法分配剪贴板内存。", L"复制失败", MB_OK | MB_ICONERROR);
        return;
    }
    target = (WCHAR *)GlobalLock(memory);
    if (target == NULL) {
        GlobalFree(memory);
        return;
    }
    if (ctx->output.data != NULL && ctx->output.len > 0)
        memcpy(target, ctx->output.data, ctx->output.len * sizeof(WCHAR));
    target[ctx->output.len] = L'\0';
    GlobalUnlock(memory);
    if (!OpenClipboard(ctx->hwnd)) {
        GlobalFree(memory);
        MessageBoxW(ctx->hwnd, L"无法打开剪贴板。", L"复制失败", MB_OK | MB_ICONERROR);
        return;
    }
    EmptyClipboard();
    if (SetClipboardData(CF_UNICODETEXT, memory) == NULL) GlobalFree(memory);
    CloseClipboard();
    MessageBoxW(ctx->hwnd, L"已复制全部运行输出。", L"已复制", MB_OK | MB_ICONINFORMATION);
}

static LRESULT CALLBACK TerminalEditSubclassProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam,
                                                  UINT_PTR subclassId, DWORD_PTR refData)
{
    RUN_CONTEXT *ctx = (RUN_CONTEXT *)refData;
    (void)subclassId;
    (void)lParam;
    if (msg == WM_KEYDOWN && wParam == 'C' && (GetKeyState(VK_CONTROL) & 0x8000) != 0) {
        RequestStop(ctx);
        return 0;
    }
    return DefSubclassProc(hwnd, msg, wParam, lParam);
}

static void ShowCompletedOutput(RUN_CONTEXT *ctx, DWORD exitCode)
{
    const WCHAR *title = (exitCode == 0) ? L"完成" : L"错误";
    ShowPopup(TRUE, title, ctx->output.data != NULL ? ctx->output.data : L"",
              TERMINAL_CLIENT_W, TERMINAL_CLIENT_H);
}

static LRESULT CALLBACK TerminalProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    RUN_CONTEXT *ctx = (RUN_CONTEXT *)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    if (msg == WM_NCCREATE) {
        CREATESTRUCTW *cs = (CREATESTRUCTW *)lParam;
        ctx = (RUN_CONTEXT *)cs->lpCreateParams;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)ctx);
        ctx->hwnd = hwnd;
    }
    switch (msg) {
    case WM_CREATE: {
        RECT rc;
        GetClientRect(hwnd, &rc);
        ctx->edit = CreateWindowExW(WS_EX_CLIENTEDGE, L"RICHEDIT50W", L"",
            WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL |
            ES_READONLY | ES_NOHIDESEL,
            10, 10, rc.right - 20, rc.bottom - 58,
            hwnd, NULL, g_app.instance, NULL);
        if (ctx->edit != NULL) {
            InitTerminalEdit(ctx->edit);
            SetWindowSubclass(ctx->edit, TerminalEditSubclassProc, 1, (DWORD_PTR)ctx);
        }
        ctx->stopButton = CreateWindowExW(0, L"BUTTON", L"停止（Ctrl+C）",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            10, rc.bottom - 40, 112, 27, hwnd, (HMENU)(INT_PTR)1, g_app.instance, NULL);
        ctx->copyButton = CreateWindowExW(0, L"BUTTON", L"复制全部",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
            130, rc.bottom - 40, 78, 27, hwnd, (HMENU)(INT_PTR)2, g_app.instance, NULL);
        SetControlFont(ctx->stopButton, g_app.mainFont);
        SetControlFont(ctx->copyButton, g_app.mainFont);
        return 0;
    }
    case WM_SIZE:
        if (ctx != NULL) {
            if (ctx->edit != NULL) MoveWindow(ctx->edit, 10, 10, LOWORD(lParam) - 20,
                                               HIWORD(lParam) - 58, TRUE);
            if (ctx->stopButton != NULL) MoveWindow(ctx->stopButton, 10, HIWORD(lParam) - 40,
                                                    112, 27, TRUE);
            if (ctx->copyButton != NULL) MoveWindow(ctx->copyButton, 130, HIWORD(lParam) - 40,
                                                    78, 27, TRUE);
        }
        return 0;
    case WM_COMMAND:
        if (ctx != NULL && HIWORD(wParam) == BN_CLICKED) {
            if (LOWORD(wParam) == 1) RequestStop(ctx);
            else if (LOWORD(wParam) == 2) CopyRunOutput(ctx);
        }
        return 0;
    case WM_KEYDOWN:
        if (wParam == 'C' && (GetKeyState(VK_CONTROL) & 0x8000) != 0) {
            RequestStop(ctx);
            return 0;
        }
        return 0;
    case WM_APP_APPEND: {
        WCHAR *text = (WCHAR *)lParam;
        if (ctx != NULL && text != NULL) AppendRunOutput(ctx, text);
        free(text);
        return 0;
    }
    case WM_APP_PROCESS_DONE: {
        DWORD exitCode = (DWORD)wParam;
        BOOL aborted;
        HWND owner = GetWindow(hwnd, GW_OWNER);
        if (ctx == NULL) return 0;
        ctx->finished = TRUE;
        aborted = (InterlockedCompareExchange(&ctx->stopRequested, 0, 0) != 0);
        RemoveRunContext(ctx);
        DestroyWindow(hwnd);
        if (!aborted) ShowCompletedOutput(ctx, exitCode);
        DestroyRunContext(ctx);
        if (g_app.closeWhenRunEnds && g_app.runs == NULL && IsWindow(owner)) {
            g_app.closeWhenRunEnds = FALSE;
            DestroyWindow(owner);
        }
        return 0;
    }
    case WM_CLOSE:
        if (ctx != NULL && !ctx->finished) {
            RequestStop(ctx);
            return 0;
        }
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        return 0;
    case WM_NCDESTROY:
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static BOOL RegisterTerminalClass(void)
{
    WNDCLASSEXW wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = TerminalProc;
    wc.hInstance = g_app.instance;
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hIcon = LoadIconW(g_app.instance, MAKEINTRESOURCEW(IDI_APP_ICON));
    wc.hIconSm = wc.hIcon;
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = L"HexoDashLiveTerminal";
    return RegisterClassExW(&wc) != 0 || GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
}

static void CreateLiveTerminal(const WCHAR *command, const WCHAR *title)
{
    RUN_CONTEXT *ctx;
    WCHAR *baseDir;
    RECT wr = { 0, 0, TERMINAL_CLIENT_W, TERMINAL_CLIENT_H };
    DWORD style = (WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX) | WS_CLIPCHILDREN;
    DWORD exStyle = WS_EX_APPWINDOW;
    HWND hwnd;
    if (!RegisterTerminalClass()) {
        MessageBoxW(g_app.hwnd, L"无法注册实时终端窗口类。", L"HexoDash", MB_OK | MB_ICONERROR);
        return;
    }
    ctx = (RUN_CONTEXT *)calloc(1, sizeof(*ctx));
    if (ctx == NULL) return;
    ctx->command = DuplicateWide(command);
    ctx->title = DuplicateWide(title);
    WBufInit(&ctx->output);
    ResetAnsi(&ctx->ansi);
    if (ctx->command == NULL || ctx->title == NULL) {
        DestroyRunContext(ctx);
        return;
    }
    AdjustWindowRectEx(&wr, style, FALSE, exStyle);
    hwnd = CreateWindowExW(exStyle, L"HexoDashLiveTerminal", title, style,
        CW_USEDEFAULT, CW_USEDEFAULT, wr.right - wr.left, wr.bottom - wr.top,
        g_app.hwnd, NULL, g_app.instance, ctx);
    if (hwnd == NULL) {
        DestroyRunContext(ctx);
        return;
    }
    HideMaximizeButton(hwnd);
    CenterOverOwner(hwnd, g_app.hwnd, TERMINAL_CLIENT_W, TERMINAL_CLIENT_H);
    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);
    AddRunContext(ctx);

    {
        WBUF prefix;
        WBufInit(&prefix);
        WBufAppend(&prefix, L"\x1b[90m$ ");
        WBufAppend(&prefix, command);
        WBufAppend(&prefix, L"\x1b[0m\n");
        if (prefix.data != NULL) {
            AppendRunOutput(ctx, prefix.data);
            WBufFree(&prefix);
        }
    }

    baseDir = GetApplicationDirectory();
    if (!CreateCommandProcess(ctx, baseDir != NULL ? baseDir : L".")) {
        DWORD errorCode = GetLastError();
        DestroyWindow(hwnd);
        RemoveRunContext(ctx);
        ShowLastError(g_app.hwnd, L"无法启动 Hexo 命令", errorCode);
        DestroyRunContext(ctx);
        free(baseDir);
        return;
    }
    free(baseDir);
    ctx->readerThread = CreateThread(NULL, 0, ReaderThreadProc, ctx, 0, NULL);
    if (ctx->readerThread == NULL) {
        DWORD errorCode = GetLastError();
        RequestStop(ctx);
        WaitForSingleObject(ctx->process, 3000);
        if (ctx->readPipe != NULL) CloseHandle(ctx->readPipe);
        DestroyWindow(hwnd);
        RemoveRunContext(ctx);
        ShowLastError(g_app.hwnd, L"无法创建输出读取线程", errorCode);
        DestroyRunContext(ctx);
    }
}

static BOOL IsChecked(HWND check)
{
    return SendMessageW(check, BM_GETCHECK, 0, 0) == BST_CHECKED;
}

static bool AppendCommand(WBUF *commands, const WCHAR *command, BOOL addTail, const WCHAR *tail)
{
    if (commands->len > 0 && !WBufAppend(commands, L" && ")) return false;
    if (!WBufAppend(commands, command)) return false;
    if (addTail && tail != NULL && tail[0] != L'\0') {
        if (!WBufAppendChar(commands, L' ') || !WBufAppend(commands, tail)) return false;
    }
    return true;
}

static WCHAR *BuildNewCommand(const WCHAR *kind, const WCHAR *name)
{
    WBUF command;
    WBufInit(&command);
    WBufAppend(&command, L"hexo new ");
    if (kind != NULL && kind[0] != L'\0') {
        WBufAppend(&command, kind);
        WBufAppendChar(&command, L' ');
    }
    WBufAppendChar(&command, L'\"');
    WBufAppend(&command, name);
    WBufAppendChar(&command, L'\"');
    return WBufDetach(&command);
}

static WCHAR *BuildNewOnlyTitle(int newCount, const WCHAR *kind, const WCHAR *name)
{
    WBUF title;
    const WCHAR *base;
    if (newCount != 1) return DuplicateWide(L"新建（多项）");
    if (kind == NULL || kind[0] == L'\0') base = L"新建文章：";
    else if (wcscmp(kind, L"draft") == 0) base = L"新建草稿：";
    else base = L"新建页面：";
    WBufInit(&title);
    WBufAppend(&title, base);
    WBufAppend(&title, name);
    return WBufDetach(&title);
}

static void RunAll(void)
{
    WCHAR *postRaw = GetWindowTextAlloc(g_app.postEdit);
    WCHAR *draftRaw = GetWindowTextAlloc(g_app.draftEdit);
    WCHAR *pageRaw = GetWindowTextAlloc(g_app.pageEdit);
    WCHAR *tailRaw = GetWindowTextAlloc(g_app.tailEdit);
    WCHAR *post = TrimCopy(postRaw);
    WCHAR *draft = TrimCopy(draftRaw);
    WCHAR *page = TrimCopy(pageRaw);
    WCHAR *tail = TrimCopy(tailRaw);
    WCHAR *newCommands[3] = { NULL, NULL, NULL };
    WCHAR *newNames[3] = { NULL, NULL, NULL };
    const WCHAR *newKinds[3] = { NULL, NULL, NULL };
    WBUF commands;
    WCHAR *title = NULL;
    BOOL clean = IsChecked(g_app.cleanCheck);
    BOOL generate = IsChecked(g_app.generateCheck);
    BOOL deploy = IsChecked(g_app.deployCheck);
    BOOL server = IsChecked(g_app.serverCheck);
    BOOL hasCombo = clean || generate || deploy || server;
    int newCount = 0;
    int i;
    int lastCommandKind = -1;

    WBufInit(&commands);
    if (post != NULL && post[0] != L'\0') {
        newNames[newCount] = post; newKinds[newCount] = L"";
        newCommands[newCount] = BuildNewCommand(L"", post); ++newCount; post = NULL;
    }
    if (draft != NULL && draft[0] != L'\0') {
        newNames[newCount] = draft; newKinds[newCount] = L"draft";
        newCommands[newCount] = BuildNewCommand(L"draft", draft); ++newCount; draft = NULL;
    }
    if (page != NULL && page[0] != L'\0') {
        newNames[newCount] = page; newKinds[newCount] = L"page";
        newCommands[newCount] = BuildNewCommand(L"page", page); ++newCount; page = NULL;
    }

    if (newCount > 0) {
        SetWindowTextW(g_app.postEdit, L"");
        SetWindowTextW(g_app.draftEdit, L"");
        SetWindowTextW(g_app.pageEdit, L"");
    }

    if (newCount == 0 && !hasCombo) {
        MessageBoxW(g_app.hwnd, L"请先输入要新建的名称或勾选组合操作。",
                    L"提示", MB_OK | MB_ICONWARNING);
        goto cleanup;
    }

    if (!hasCombo) {
        for (i = 0; i < newCount; ++i)
            AppendCommand(&commands, newCommands[i], TRUE, tail);
        title = BuildNewOnlyTitle(newCount,
            newCount == 1 ? newKinds[0] : L"",
            newCount == 1 ? newNames[0] : L"");
    } else {
        for (i = 0; i < newCount; ++i) {
            AppendCommand(&commands, newCommands[i], FALSE, NULL);
            lastCommandKind = -1;
        }
        if (clean) {
            AppendCommand(&commands, L"hexo clean", FALSE, NULL);
            lastCommandKind = 0;
        }
        if (generate) {
            AppendCommand(&commands, L"hexo generate", FALSE, NULL);
            lastCommandKind = 1;
        }
        if (deploy) {
            AppendCommand(&commands, L"hexo deploy", FALSE, NULL);
            lastCommandKind = 2;
        }
        if (server) {
            AppendCommand(&commands, L"hexo server", FALSE, NULL);
            lastCommandKind = 3;
        }
        if (tail != NULL && tail[0] != L'\0') {
            WBufAppendChar(&commands, L' ');
            WBufAppend(&commands, tail);
        }
        if (lastCommandKind == 3) title = DuplicateWide(L"日志输出");
        else if (lastCommandKind == 0) title = DuplicateWide(L"清理缓存");
        else if (lastCommandKind == 1) title = DuplicateWide(L"生成页面");
        else if (lastCommandKind == 2) title = DuplicateWide(L"上传仓库");
        else if (newCount > 0) title = DuplicateWide(L"组合命令");
        else title = DuplicateWide(L"组合命令");
    }

    if (commands.data != NULL && commands.data[0] != L'\0') {
        CreateLiveTerminal(commands.data, title != NULL ? title : L"组合命令");
    }

cleanup:
    for (i = 0; i < 3; ++i) {
        free(newCommands[i]);
        free(newNames[i]);
    }
    free(postRaw);
    free(draftRaw);
    free(pageRaw);
    free(tailRaw);
    free(post);
    free(draft);
    free(page);
    free(tail);
    free(title);
    WBufFree(&commands);
}

static LRESULT CALLBACK MainProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
    case WM_CREATE:
        g_app.hwnd = hwnd;
        SetMainIcon(hwnd);
        return 0;
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        int code = HIWORD(wParam);
        HWND control = (HWND)lParam;
        if (id == IDC_RUN && code == BN_CLICKED) {
            RunAll();
            return 0;
        }
        if (id == IDC_INFO && code == STN_CLICKED) {
            ShowTailInfo();
            return 0;
        }
        if (id == IDC_GENERATE_LABEL && code == STN_CLICKED) ToggleCheckFromLabel(g_app.generateCheck);
        else if (id == IDC_DEPLOY_LABEL && code == STN_CLICKED) ToggleCheckFromLabel(g_app.deployCheck);
        else if (id == IDC_SERVER_LABEL && code == STN_CLICKED) ToggleCheckFromLabel(g_app.serverCheck);
        else if (id == IDC_CLEAN_LABEL && code == STN_CLICKED) ToggleCheckFromLabel(g_app.cleanCheck);
        else if ((id == IDC_SERVER || id == IDC_DEPLOY) && code == BN_CLICKED) HandleCheckClick(control);
        return 0;
    }
    case WM_APP_EDIT_ENTER:
        RunAll();
        return 0;
    case WM_DRAWITEM: {
        DRAWITEMSTRUCT *draw = (DRAWITEMSTRUCT *)lParam;
        if (draw != NULL && draw->CtlID == IDC_SEPARATOR) {
            HPEN pen;
            HGDIOBJ oldPen;
            FillRect(draw->hDC, &draw->rcItem, GetSysColorBrush(COLOR_BTNFACE));
            pen = CreatePen(PS_SOLID, 1, RGB(136, 136, 136));
            oldPen = SelectObject(draw->hDC, pen);
            int x;
            for (x = 0; x < draw->rcItem.right - draw->rcItem.left; x += 8) {
                MoveToEx(draw->hDC, draw->rcItem.left + x, draw->rcItem.top, NULL);
                LineTo(draw->hDC, draw->rcItem.left + x + 4, draw->rcItem.top);
            }
            SelectObject(draw->hDC, oldPen);
            DeleteObject(pen);
            return TRUE;
        }
        break;
    }
    case WM_CTLCOLORSTATIC: {
        HDC dc = (HDC)wParam;
        HWND control = (HWND)lParam;
        SetTextColor(dc, RGB(0, 0, 0));
        if (control == g_app.infoLabel) SetTextColor(dc, COLOR_INFO);
        if ((control == g_app.deployLabel && !IsWindowEnabled(g_app.deployLabel)) ||
            (control == g_app.serverLabel && !IsWindowEnabled(g_app.serverLabel)))
            SetTextColor(dc, COLOR_DISABLED);
        SetBkMode(dc, TRANSPARENT);
        return (LRESULT)GetSysColorBrush(COLOR_BTNFACE);
    }
    case WM_CTLCOLOREDIT: {
        HDC dc = (HDC)wParam;
        SetTextColor(dc, GetSysColor(COLOR_WINDOWTEXT));
        SetBkColor(dc, GetSysColor(COLOR_WINDOW));
        return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
    }
    case WM_CLOSE:
        if (g_app.runs != NULL) {
            RUN_CONTEXT *run = g_app.runs;
            g_app.closeWhenRunEnds = TRUE;
            while (run != NULL) {
                RUN_CONTEXT *next = run->next;
                if (IsWindow(run->hwnd)) SendMessageW(run->hwnd, WM_CLOSE, 0, 0);
                run = next;
            }
            return 0;
        }
        if (g_app.modalCount > 0) return 0;
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        if (g_app.tooltip != NULL) {
            DestroyWindow(g_app.tooltip);
            g_app.tooltip = NULL;
        }
        if (g_app.mainFont != NULL) DeleteObject(g_app.mainFont);
        if (g_app.infoFont != NULL) DeleteObject(g_app.infoFont);
        if (g_app.tooltipFont != NULL) DeleteObject(g_app.tooltipFont);
        g_app.mainFont = NULL;
        g_app.infoFont = NULL;
        g_app.tooltipFont = NULL;
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static BOOL RegisterMainClass(void)
{
    WNDCLASSEXW wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = MainProc;
    wc.hInstance = g_app.instance;
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hIcon = LoadIconW(g_app.instance, MAKEINTRESOURCEW(IDI_APP_ICON));
    wc.hIconSm = wc.hIcon;
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = L"HexoDashMainWindow";
    return RegisterClassExW(&wc) != 0 || GetLastError() == ERROR_CLASS_ALREADY_EXISTS;
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE previous, PWSTR commandLine, int showCommand)
{
    HWND hwnd;
    RECT wr = { 0, 0, MAIN_CLIENT_W, MAIN_CLIENT_H };
    DWORD style = (WS_OVERLAPPEDWINDOW & ~(WS_MAXIMIZEBOX | WS_MINIMIZEBOX | WS_THICKFRAME)) |
              WS_CLIPCHILDREN;
    MSG msg;
    INITCOMMONCONTROLSEX controls;
    (void)previous;
    (void)commandLine;

    ZeroMemory(&g_app, sizeof(g_app));
    g_app.instance = instance;
    controls.dwSize = sizeof(controls);
    controls.dwICC = ICC_WIN95_CLASSES;
    InitCommonControlsEx(&controls);
    LoadLibraryW(L"Msftedit.dll");
    if (!RegisterMainClass()) {
        MessageBoxW(NULL, L"无法注册主窗口类。", L"HexoDash", MB_OK | MB_ICONERROR);
        return 1;
    }

    g_app.mainFont = CreatePointFont(FONT_MAIN_PT, L"Adobe Song Std L");
    g_app.infoFont = CreatePointFont(14, L"Segoe UI Symbol");

    AdjustWindowRectEx(&wr, style, FALSE, 0);
    hwnd = CreateWindowExW(0, L"HexoDashMainWindow", L"HexoDash", style,
        CW_USEDEFAULT, CW_USEDEFAULT, wr.right - wr.left, wr.bottom - wr.top,
        NULL, NULL, instance, NULL);
    if (hwnd == NULL) {
        MessageBoxW(NULL, L"无法创建主窗口。", L"HexoDash", MB_OK | MB_ICONERROR);
        return 1;
    }
    BuildMainControls(hwnd);
    BuildTooltip(hwnd);
    SetWindowSubclass(g_app.postEdit, EntrySubclassProc, 1, 0);
    SetWindowSubclass(g_app.draftEdit, EntrySubclassProc, 1, 0);
    SetWindowSubclass(g_app.pageEdit, EntrySubclassProc, 1, 0);
    SetWindowSubclass(g_app.infoLabel, InfoSubclassProc, 1, 0);
    SetWindowSubclass(g_app.generateLabel, HandCursorSubclassProc, 1, 0);
    SetWindowSubclass(g_app.deployLabel, HandCursorSubclassProc, 1, 0);
    SetWindowSubclass(g_app.serverLabel, HandCursorSubclassProc, 1, 0);
    SetWindowSubclass(g_app.cleanLabel, HandCursorSubclassProc, 1, 0);
    UpdateMutualExclusion();
    CenterOverOwner(hwnd, NULL, MAIN_CLIENT_W, MAIN_CLIENT_H);
    ShowWindow(hwnd, showCommand == SW_HIDE ? SW_SHOW : showCommand);
    UpdateWindow(hwnd);
    SetFocus(g_app.postEdit);

    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}
