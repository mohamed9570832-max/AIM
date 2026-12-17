#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>
#include <windowsx.h>
#include <math.h>
#include <stdio.h>

#pragma comment(lib, "comctl32.lib")
#define ID_SHAPE 101
#define ID_SIZE 102
#define ID_THICK 103
#define ID_OPACITY 104
#define ID_TOGGLE 105
#define ID_COLOR1 110
#define ID_COLOR2 111
#define ID_COLOR3 112
#define ID_COLOR4 113
#define ID_COLOR5 114
#define ID_COLOR6 115
#define ID_HIDE 120

typedef enum { SH_CROSS, SH_DOT, SH_CIRCLE, SH_T, SH_DIAMOND } Shape;
static Shape g_shape=SH_CROSS;
static COLORREF g_color=RGB(91,190,255);
static int g_size=22, g_thick=3, g_opacity=235;
static BOOL g_enabled=TRUE;
static HWND g_overlay=NULL, g_main=NULL;
static HFONT g_font=NULL, g_bold=NULL;

static void UpdateOverlay(void);
static void SetColor(COLORREF c){g_color=c; UpdateOverlay(); InvalidateRect(g_main,NULL,TRUE);}
static void DrawLine(HDC dc,int x1,int y1,int x2,int y2,HPEN p){HPEN old=(HPEN)SelectObject(dc,p); MoveToEx(dc,x1,y1,NULL);LineTo(dc,x2,y2);SelectObject(dc,old);}
static LRESULT CALLBACK OverlayProc(HWND h,UINT m,WPARAM w,LPARAM l){
 if(m==WM_PAINT){PAINTSTRUCT ps;HDC dc=BeginPaint(h,&ps);RECT r;GetClientRect(h,&r);int cx=(r.right-r.left)/2,cy=(r.bottom-r.top)/2;
 HBRUSH bg=CreateSolidBrush(RGB(0,0,0));FillRect(dc,&r,bg);DeleteObject(bg);
 if(g_enabled){HPEN p=CreatePen(PS_SOLID,g_thick,g_color);HBRUSH hollow=(HBRUSH)GetStockObject(HOLLOW_BRUSH);HPEN old=(HPEN)SelectObject(dc,p);HBRUSH ob=(HBRUSH)SelectObject(dc,hollow);
 int s=g_size;
 switch(g_shape){
 case SH_CROSS: DrawLine(dc,cx-s,cy,cx-5,cy,p);DrawLine(dc,cx+5,cy,cx+s,cy,p);DrawLine(dc,cx,cy-s,cx,cy-5,p);DrawLine(dc,cx,cy+5,cx,cy+s,p);break;
 case SH_DOT: SelectObject(dc,GetStockObject(NULL_PEN));SelectObject(dc,CreateSolidBrush(g_color));Ellipse(dc,cx-3,cy-3,cx+4,cy+4);break;
 case SH_CIRCLE: Ellipse(dc,cx-s,cy-s,cx+s,cy+s);break;
 case SH_T: DrawLine(dc,cx-s,cy-s/2,cx+s,cy-s/2,p);DrawLine(dc,cx,cy-s/2,cx,cy+s,p);break;
 case SH_DIAMOND: MoveToEx(dc,cx,cy-s,NULL);LineTo(dc,cx+s,cy);LineTo(dc,cx,cy+s);LineTo(dc,cx-s,cy);LineTo(dc,cx,cy-s);break;
 }
 SelectObject(dc,ob);SelectObject(dc,old);DeleteObject(p);
 }EndPaint(h,&ps);return 0;}
 if(m==WM_ERASEBKGND)return 1;
 return DefWindowProc(h,m,w,l);
}
static void UpdateOverlay(void){
 if(!g_overlay)return;
 int sw=GetSystemMetrics(SM_CXSCREEN),sh=GetSystemMetrics(SM_CYSCREEN);
 SetWindowPos(g_overlay,HWND_TOPMOST,0,0,sw,sh,SWP_NOACTIVATE|SWP_SHOWWINDOW);
 SetLayeredWindowAttributes(g_overlay,RGB(0,0,0),(BYTE)g_opacity,LWA_COLORKEY|LWA_ALPHA);
 ShowWindow(g_overlay,g_enabled?SW_SHOW:SW_HIDE);InvalidateRect(g_overlay,NULL,TRUE);
}
static void AddLabel(HWND h,const wchar_t*t,int x,int y){CreateWindowW(L"STATIC",t,WS_CHILD|WS_VISIBLE,x,y,220,22,h,NULL,NULL,NULL);}
static HWND AddButton(HWND h,const wchar_t*t,int id,int x,int y,int w){return CreateWindowW(L"BUTTON",t,WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON,x,y,w,30,h,(HMENU)(INT_PTR)id,NULL,NULL);}
static void CreateControls(HWND h){
 AddLabel(h,L"AIMMARK  /  CROSSHAIR STUDIO",26,20);
 AddLabel(h,L"Choose your reticle",28,72);
 HWND cb=CreateWindowW(WC_COMBOBOXW,L"",WS_CHILD|WS_VISIBLE|CBS_DROPDOWNLIST|WS_VSCROLL,28,98,240,160,h,(HMENU)ID_SHAPE,NULL,NULL);
 const wchar_t* names[]={L"Classic Cross",L"Center Dot",L"Circle",L"T Shape",L"Diamond"};
 for(int i=0;i<5;i++)SendMessageW(cb,CB_ADDSTRING,0,(LPARAM)names[i]);SendMessageW(cb,CB_SETCURSEL,0,0);
 AddLabel(h,L"Size",28,148);HWND sz=CreateWindowW(TRACKBAR_CLASSW, L"",WS_CHILD|WS_VISIBLE|TBS_AUTOTICKS,28,171,240,34,h,(HMENU)ID_SIZE,NULL,NULL);SendMessage(sz,TBM_SETRANGE,TRUE,MAKELONG(8,60));SendMessage(sz,TBM_SETPOS,TRUE,g_size);
 AddLabel(h,L"Line thickness",28,218);HWND th=CreateWindowW(TRACKBAR_CLASSW,L"",WS_CHILD|WS_VISIBLE|TBS_AUTOTICKS,28,241,240,34,h,(HMENU)ID_THICK,NULL,NULL);SendMessage(th,TBM_SETRANGE,TRUE,MAKELONG(1,8));SendMessage(th,TBM_SETPOS,TRUE,g_thick);
 AddLabel(h,L"Opacity",28,288);HWND op=CreateWindowW(TRACKBAR_CLASSW,L"",WS_CHILD|WS_VISIBLE|TBS_AUTOTICKS,28,311,240,34,h,(HMENU)ID_OPACITY,NULL,NULL);SendMessage(op,TBM_SETRANGE,TRUE,MAKELONG(40,255));SendMessage(op,TBM_SETPOS,TRUE,g_opacity);
 AddLabel(h,L"Accent color",310,72);
 COLORREF colors[]={RGB(91,190,255),RGB(255,255,255),RGB(255,70,95),RGB(80,255,160),RGB(255,210,70),RGB(190,120,255)};
 const wchar_t* cn[]={L"Sky",L"White",L"Red",L"Mint",L"Gold",L"Violet"};
 for(int i=0;i<6;i++){HWND b=AddButton(h,cn[i],ID_COLOR1+i,310+(i%2)*105,105+(i/2)*48,94);SendMessage(b,WM_SETFONT,(WPARAM)g_font,TRUE);}
 AddButton(h,L"Hide / Show  (F8)",ID_TOGGLE,310,270,200);
 AddButton(h,L"Exit",ID_HIDE,310,313,200);
 AddLabel(h,L"Always-on-top overlay  •  Click-through  •  Lightweight",28,380);
 AddLabel(h,L"Tip: Press F8 to toggle the crosshair.",28,408);
}
static LRESULT CALLBACK MainProc(HWND h,UINT m,WPARAM w,LPARAM l){
 switch(m){
 case WM_CREATE:CreateControls(h);return 0;
 case WM_HSCROLL:{HWND c=(HWND)l;int id=GetDlgCtrlID(c),v=(int)SendMessage(c,TBM_GETPOS,0,0);if(id==ID_SIZE)g_size=v;if(id==ID_THICK)g_thick=v;if(id==ID_OPACITY)g_opacity=v;UpdateOverlay();return 0;}
 case WM_COMMAND:
  switch(LOWORD(w)){
  case ID_SHAPE:g_shape=(Shape)SendDlgItemMessage(h,ID_SHAPE,CB_GETCURSEL,0,0);UpdateOverlay();break;
  case ID_COLOR1:SetColor(RGB(91,190,255));break;case ID_COLOR2:SetColor(RGB(255,255,255));break;
  case ID_COLOR3:SetColor(RGB(255,70,95));break;case ID_COLOR4:SetColor(RGB(80,255,160));break;
  case ID_COLOR5:SetColor(RGB(255,210,70));break;case ID_COLOR6:SetColor(RGB(190,120,255));break;
  case ID_TOGGLE:g_enabled=!g_enabled;UpdateOverlay();break;
  case ID_HIDE:DestroyWindow(h);break;
  }return 0;
 case WM_HOTKEY:g_enabled=!g_enabled;UpdateOverlay();return 0;
 case WM_CTLCOLORSTATIC:{HDC dc=(HDC)w;SetTextColor(dc,RGB(205,222,239));SetBkColor(dc,RGB(15,23,37));return (LRESULT)GetStockObject(NULL_BRUSH);}
 case WM_DESTROY:PostQuitMessage(0);return 0;
 }
 return DefWindowProc(h,m,w,l);
}
int WINAPI wWinMain(HINSTANCE inst,HINSTANCE prev,PWSTR cmd,int show){
 INITCOMMONCONTROLSEX ic={sizeof(ic),ICC_BAR_CLASSES};InitCommonControlsEx(&ic);
 g_font=CreateFontW(16,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Segoe UI");
 g_bold=CreateFontW(20,0,0,0,FW_BOLD,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Segoe UI");
 WNDCLASSW wc={0};wc.lpfnWndProc=OverlayProc;wc.hInstance=inst;wc.lpszClassName=L"AimMarkOverlay";wc.hCursor=LoadCursor(NULL,IDC_ARROW);RegisterClassW(&wc);
 g_overlay=CreateWindowExW(WS_EX_TOPMOST|WS_EX_LAYERED|WS_EX_TRANSPARENT|WS_EX_TOOLWINDOW,L"AimMarkOverlay",L"AimMark Overlay",WS_POPUP,0,0,GetSystemMetrics(SM_CXSCREEN),GetSystemMetrics(SM_CYSCREEN),NULL,NULL,inst,NULL);
 WNDCLASSW mc={0};mc.lpfnWndProc=MainProc;mc.hInstance=inst;mc.lpszClassName=L"AimMarkMain";mc.hCursor=LoadCursor(NULL,IDC_ARROW);mc.hbrBackground=CreateSolidBrush(RGB(15,23,37));mc.hIcon=LoadIcon(inst,MAKEINTRESOURCE(1));RegisterClassW(&mc);
 g_main=CreateWindowExW(0,L"AimMarkMain",L"AimMark — Crosshair Studio",WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX, CW_USEDEFAULT,CW_USEDEFAULT,560,490,NULL,NULL,inst,NULL);
 SendMessage(g_main,WM_SETFONT,(WPARAM)g_font,TRUE);RegisterHotKey(g_main,1,0,VK_F8);UpdateOverlay();ShowWindow(g_main,show);
 MSG msg;while(GetMessage(&msg,NULL,0,0)>0){TranslateMessage(&msg);DispatchMessage(&msg);}UnregisterHotKey(g_main,1);return 0;
}
