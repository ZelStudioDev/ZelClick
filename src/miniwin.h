// Win64 declarations for the freestanding Linux cross-build only.
// With a Windows compiler zelclick.c uses the standard Windows SDK.
typedef unsigned short WCHAR,WORD;
typedef const WCHAR *LPCWSTR;
typedef unsigned int UINT,DWORD,COLORREF;
typedef int BOOL,LONG;
typedef long long LRESULT,LPARAM;
typedef unsigned long long WPARAM,UINT_PTR;
typedef void *HANDLE,*HWND,*HGDIOBJ,*HBRUSH,*HICON,*HINSTANCE,*HCURSOR,*HDC,*HFONT,*HBITMAP,*HMENU;
typedef struct {int x,y;} POINT;
typedef struct {int left,top,right,bottom;} RECT;
typedef union {long long QuadPart;} LARGE_INTEGER;
typedef struct {DWORD type; struct {LONG dx,dy;DWORD mouseData,dwFlags,time;UINT_PTR dwExtraInfo;} mi;} INPUT;
typedef struct {HWND hwnd;UINT message;WPARAM wParam;LPARAM lParam;DWORD time;POINT pt;DWORD privateData;} MSG;
typedef struct {HDC hdc;BOOL fErase;RECT rcPaint;BOOL fRestore,fIncUpdate;unsigned char rgbReserved[32];} PAINTSTRUCT;
typedef struct {UINT style; LRESULT(*lpfnWndProc)(HWND,UINT,WPARAM,LPARAM);int cbClsExtra,cbWndExtra;HINSTANCE hInstance;HICON hIcon;HCURSOR hCursor;HBRUSH hbrBackground;LPCWSTR lpszMenuName,lpszClassName;} WNDCLASSW;
_Static_assert(sizeof(INPUT)==40 && sizeof(MSG)==48 && sizeof(PAINTSTRUCT)==72 && sizeof(WNDCLASSW)==72,"x64");
#define WINAPI
#define CALLBACK
#define MAKEINTRESOURCEW(i) ((WCHAR*)(UINT_PTR)(i))
#define IDC_ARROW MAKEINTRESOURCEW(32512)
#define IDC_HAND MAKEINTRESOURCEW(32649)
#define WM_DESTROY 2
#define WM_PAINT 15
#define WM_CLOSE 16
#define WM_ERASEBKGND 20
#define WM_SETCURSOR 32
#define WM_SETFONT 48
#define WM_COMMAND 273
#define WM_TIMER 275
#define WM_CTLCOLOREDIT 307
#define WM_CTLCOLORSTATIC 312
#define WM_MOUSEMOVE 512
#define WM_LBUTTONDOWN 513
#define WM_LBUTTONUP 514
#define WM_HOTKEY 786
#define WM_KEYDOWN 256
#define WS_CAPTION 0xc00000
#define WS_SYSMENU 0x80000
#define WS_MINIMIZEBOX 0x20000
#define WS_CHILD 0x40000000
#define WS_VISIBLE 0x10000000
#define WS_CLIPCHILDREN 0x2000000
#define ES_CENTER 1
#define ES_NUMBER 0x2000
#define EM_SETLIMITTEXT 0xc5
#define EM_SETSEL 0xb1
#define EN_CHANGE 0x300
#define DT_SINGLELINE 32
#define DT_VCENTER 4
#define DT_NOPREFIX 2048
#define DT_CENTER 1
#define DT_RIGHT 2
#define SRCCOPY 0xcc0020
#define MOD_NOREPEAT 0x4000
#define VK_ESCAPE 27
#define VK_F1 112
#define GA_ROOT 2
#define NULL ((void*)0)
// KERNEL32
extern HINSTANCE GetModuleHandleW(LPCWSTR);
extern void ExitProcess(UINT);
extern BOOL QueryPerformanceFrequency(LARGE_INTEGER*);
extern BOOL QueryPerformanceCounter(LARGE_INTEGER*);
extern DWORD GetEnvironmentVariableW(LPCWSTR,WCHAR*,DWORD);
extern UINT GetPrivateProfileIntW(LPCWSTR,LPCWSTR,int,LPCWSTR);
extern BOOL WritePrivateProfileStringW(LPCWSTR,LPCWSTR,LPCWSTR,LPCWSTR);
// USER32
extern HWND FindWindowW(LPCWSTR,LPCWSTR);
extern BOOL SetForegroundWindow(HWND);
extern BOOL SetProcessDPIAware(void);
extern UINT GetDpiForSystem(void);
extern WORD RegisterClassW(const WNDCLASSW*);
extern HWND CreateWindowExW(DWORD,LPCWSTR,LPCWSTR,DWORD,int,int,int,int,HWND,HMENU,HINSTANCE,void*);
extern BOOL AdjustWindowRect(RECT*,DWORD,BOOL);
extern BOOL SystemParametersInfoW(UINT,UINT,void*,UINT);
extern LRESULT DefWindowProcW(HWND,UINT,WPARAM,LPARAM);
extern HICON LoadIconW(HINSTANCE,LPCWSTR);
extern HCURSOR LoadCursorW(HINSTANCE,LPCWSTR);
extern HCURSOR SetCursor(HCURSOR);
extern HDC BeginPaint(HWND,PAINTSTRUCT*);
extern BOOL EndPaint(HWND,const PAINTSTRUCT*);
extern BOOL InvalidateRect(HWND,const RECT*,BOOL);
extern int DrawTextW(HDC,LPCWSTR,int,RECT*,UINT);
extern int FillRect(HDC,const RECT*,HBRUSH);
extern BOOL ShowWindow(HWND,int);
extern BOOL DestroyWindow(HWND);
extern int GetMessageW(MSG*,HWND,UINT,UINT);
extern BOOL TranslateMessage(const MSG*);
extern LRESULT DispatchMessageW(const MSG*);
extern void PostQuitMessage(int);
extern LRESULT SendMessageW(HWND,UINT,WPARAM,LPARAM);
extern BOOL SetWindowTextW(HWND,LPCWSTR);
extern int GetWindowTextW(HWND,WCHAR*,int);
extern BOOL EnableWindow(HWND,BOOL);
extern HWND SetFocus(HWND);
extern HWND GetFocus(void);
extern BOOL RegisterHotKey(HWND,int,UINT,UINT);
extern BOOL UnregisterHotKey(HWND,int);
extern UINT_PTR SetTimer(HWND,UINT_PTR,UINT,void*);
extern BOOL KillTimer(HWND,UINT_PTR);
extern short GetAsyncKeyState(int);
extern BOOL GetCursorPos(POINT*);
extern BOOL SetCursorPos(int,int);
extern HWND WindowFromPoint(POINT);
extern HWND GetAncestor(HWND,UINT);
extern UINT SendInput(UINT,INPUT*,int);
extern int MessageBoxW(HWND,LPCWSTR,LPCWSTR,UINT);
extern BOOL ScreenToClient(HWND,POINT*);
extern HWND SetCapture(HWND);
extern BOOL ReleaseCapture(void);
// GDI32
extern HBRUSH CreateSolidBrush(COLORREF);
extern HFONT CreateFontW(int,int,int,int,int,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,LPCWSTR);
extern HDC CreateCompatibleDC(HDC);
extern HBITMAP CreateCompatibleBitmap(HDC,int,int);
extern HGDIOBJ SelectObject(HDC,HGDIOBJ);
extern BOOL DeleteObject(HGDIOBJ);
extern BOOL DeleteDC(HDC);
extern HGDIOBJ GetStockObject(int);
extern BOOL RoundRect(HDC,int,int,int,int,int,int);
extern BOOL Polygon(HDC,const POINT*,int);
extern BOOL BitBlt(HDC,int,int,int,int,HDC,int,int,DWORD);
extern int SetBkMode(HDC,int);
extern COLORREF SetBkColor(HDC,COLORREF);
extern COLORREF SetTextColor(HDC,COLORREF);
// DWMAPI
extern LONG DwmSetWindowAttribute(HWND,DWORD,const void*,DWORD);
