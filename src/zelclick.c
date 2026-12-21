// ZelClick 1.0 | Zel Studio | Windows 10/11 x64
#ifdef _WIN32
#define UNICODE
#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <dwmapi.h>
#else
#include "miniwin.h"
#endif
typedef unsigned long long U64;
typedef struct { int x,y,w,h; } Box;
enum { WIDTH=464, HEIGHT=556, PLAY=12, TIMER_ID=41 };
enum { READY, DONE, STOPPED, OWN, FAILED, NEEDPOINT, BADPOINT, BADTIMER, MOUSEDOWN };
static HWND win,edit[2];
static HFONT font[6];
static HBRUSH field;
static HCURSOR arrow,hand;
static HINSTANCE app;
static int dpi,button,fixed,hasPoint,active,reason,escBound,hover,pressed;
static int hot,mark,interval=100,limit;
static POINT pos;
static U64 clicks;
static long long freq,deadline,lastDraw;
static WCHAR path[512];
static LPCWSTR const title=L"ZelClick";
static const Box zones[]={
 {0,0,0,0},
 {36,174,59,30},{101,174,59,30},{166,174,59,30},
 {240,174,59,30},{305,174,59,30},{370,174,59,30},
 {36,264,126,40},{169,264,126,40},{302,264,126,40},
 {36,347,192,40},{236,347,192,40},{20,462,424,52}
};
static const int presets[]={0,20,100,1000,10,100,0};
static LPCWSTR const labels[]={L"",L"20",L"100",L"1000",L"10",L"100",L"∞",L"Левая",L"Правая",L"Средняя",L"За курсором",L"Точка"};
static WCHAR *append(WCHAR *s,LPCWSTR t){while(*t)*s++=*t++;*s=0;return s;}
static WCHAR *num(WCHAR *s,U64 v){
 WCHAR tmp[24]; int n=0;
 do{tmp[n++]=(WCHAR)('0'+v%10);v/=10;}while(v);
 while(n)*s++=tmp[--n];
 *s=0;return s;
}
static WCHAR *coord(WCHAR *s,int v){if(v<0){*s++='-';return num(s,-(long long)v);}return num(s,v);}
static WCHAR *keyName(WCHAR *s,int key){*s++='F';return num(s,key-VK_F1+1);}
static int px(int v){return (v*dpi+48)/96;}
static int valid(int i,int v){return v>=(i?0:20) && v<=(i?999999:60000);}
static int number(int i){
 WCHAR s[16];int n=GetWindowTextW(edit[i],s,16),v=0;
 if(n<1||n>6)return -1;
 for(int k=0;k<n;k++){if(s[k]<'0'||s[k]>'9')return -1;v=v*10+s[k]-'0';}
 return v;
}
static void setNum(int i,int v){WCHAR s[24];num(s,v);SetWindowTextW(edit[i],s);}
static void load(void){
 DWORD n=GetEnvironmentVariableW(L"LOCALAPPDATA",path,480);
 if(!n||n>=480){path[0]=0;return;}
 append(path+n,L"\\ZelClick.ini");
 int a=GetPrivateProfileIntW(title,L"Interval",100,path);
 int b=GetPrivateProfileIntW(title,L"Limit",0,path);
 int c=GetPrivateProfileIntW(title,L"Button",0,path);
 if(valid(0,a))interval=a;
 if(valid(1,b))limit=b;
 if(c>=0&&c<=2)button=c;
}
static void save(void){
 if(!path[0])return;
 LPCWSTR names[]={L"Interval",L"Limit",L"Button"}; WCHAR s[24];
 for(int i=0;i<3;i++){int v=i==2?button:number(i);if(i==2||valid(i,v)){num(s,v);WritePrivateProfileStringW(title,names[i],s,path);}}
}
static void redraw(void){InvalidateRect(win,NULL,0);}
static long long now(void){LARGE_INTEGER t;QueryPerformanceCounter(&t);return t.QuadPart;}
static int hit(int x,int y){
 for(int i=active?PLAY:1;i<=PLAY;i++){Box b=zones[i];
 if(x>=px(b.x)&&x<px(b.x+b.w)&&y>=px(b.y)&&y<px(b.y+b.h))return i;}
 return 0;
}
static int own(POINT p){HWND w=WindowFromPoint(p);return w==win||GetAncestor(w,GA_ROOT)==win;}
static void stop(int why){
 if(active){KillTimer(win,TIMER_ID);if(escBound)UnregisterHotKey(win,3);}
 active=0;reason=why;escBound=0;
 for(int i=0;i<2;i++)EnableWindow(edit[i],1);
 redraw();
}
static void capturePoint(void){
 POINT p;
 if(active)return;
 if(!GetCursorPos(&p)||own(p)){reason=BADPOINT;redraw();return;}
 pos=p;hasPoint=fixed=1;reason=READY;redraw();
}
static void tick(void){
 if(!active)return;
 if(GetAsyncKeyState(VK_ESCAPE)&0x8000){stop(STOPPED);return;}
 long long t=now();
 if(t>=deadline){
  POINT p;
  if((GetAsyncKeyState(1)|GetAsyncKeyState(2)|GetAsyncKeyState(4))&0x8000){stop(MOUSEDOWN);return;}
  if(fixed){
   if(own(pos)){stop(OWN);return;}
   if(!SetCursorPos(pos.x,pos.y)){stop(FAILED);return;}
  }
  if(!GetCursorPos(&p)||(fixed&&(p.x!=pos.x||p.y!=pos.y))){stop(FAILED);return;}
  if(own(p)){stop(OWN);return;}
  INPUT pair[2]={0};
  pair[0].mi.dwFlags=2u<<(button*2);
  pair[1].mi.dwFlags=4u<<(button*2);
  UINT sent=SendInput(2,pair,sizeof(INPUT));
  if(sent!=2){
   if(sent==1)SendInput(1,pair+1,sizeof(INPUT));
   stop(FAILED);return;
  }
  clicks++;
  if(limit&&clicks>=(U64)limit){stop(DONE);return;}
  long long step=freq*interval/1000;
  deadline+=step;
  if(deadline<=t)deadline=t+step;
 }
 if(t-lastDraw>=freq/15){lastDraw=t;redraw();}
}
static void toggle(int delay){
 if(active){stop(STOPPED);return;}
 int a=number(0),b=number(1);
 if(!valid(0,a)||!valid(1,b)){redraw();return;}
 if(fixed&&!hasPoint){reason=NEEDPOINT;redraw();return;}
 if(!SetTimer(win,TIMER_ID,10,NULL)){reason=BADTIMER;redraw();return;}
 interval=a;limit=b;clicks=0;reason=READY;active=1;
 escBound=RegisterHotKey(win,3,MOD_NOREPEAT,VK_ESCAPE);
 EnableWindow(edit[0],0);EnableWindow(edit[1],0);
 lastDraw=now();deadline=lastDraw+freq*delay;
 redraw();
 if(!delay)tick();
}
static void action(int id){
 if(id==PLAY){toggle(3);return;}
 if(active||!id)return;
 reason=READY;
 if(id<=6)setNum(id>3,presets[id]);
 else if(id<=9)button=id-7;
 else {fixed=id==11;if(fixed&&!hasPoint)reason=NEEDPOINT;}
 redraw();
}
#define BG 0x10131B
#define CARD 0x1B202C
#define FIELD 0x111621
#define CHIP 0x282F3E
#define WHITE 0xF5F7FF
#define GRAY 0xA9B4C9
#define MINT 0x65E5C2
#define DEEP 0x102723
#define RED 0xFF8891
static COLORREF rgb(UINT c){return (c>>16)|((c&255)<<16)|(c&0xff00);}
static void box(HDC d,int x,int y,int w,int h,int radius,UINT c){
 HBRUSH b=CreateSolidBrush(rgb(c)); HGDIOBJ old=SelectObject(d,b);
 RoundRect(d,px(x),px(y),px(x+w)+1,px(y+h)+1,px(radius*2),px(radius*2));
 SelectObject(d,old);DeleteObject(b);
}
static void txt(HDC d,int x,int y,int w,int h,LPCWSTR s,int face,UINT c,UINT align){
 RECT r={px(x),px(y),px(x+w),px(y+h)};
 SelectObject(d,font[face]);SetTextColor(d,rgb(c));
 DrawTextW(d,s,-1,&r,DT_SINGLELINE|DT_NOPREFIX|DT_VCENTER|align);
}
static void poly(HDC d,int xy[][2],int n,UINT c){
 POINT p[12];for(int i=0;i<n;i++){p[i].x=px(xy[i][0]);p[i].y=px(xy[i][1]);}
 HBRUSH b=CreateSolidBrush(rgb(c));HGDIOBJ o=SelectObject(d,b);Polygon(d,p,n);SelectObject(d,o);DeleteObject(b);
}
static void draw(HDC d){
 WCHAR s[140],*q;
 int a=number(0),b=number(1);
 int wait=0;
 if(active&&!clicks){long long rem=deadline-now();if(rem>0)wait=(int)((rem+freq-1)/freq);}
 RECT all={0,0,px(WIDTH),px(HEIGHT)};
 HBRUSH base=CreateSolidBrush(rgb(BG));FillRect(d,&all,base);DeleteObject(base);
 SelectObject(d,GetStockObject(8));SetBkMode(d,1);
 box(d,20,17,44,44,12,MINT);
 int logo[][2]={{31,26},{55,38},{45,41},{52,50},{47,53},{40,43},{34,51}};
 poly(d,logo,7,DEEP);
 txt(d,76,13,170,32,L"ZelClick",4,WHITE,0);
 txt(d,77,41,180,21,L"ZEL STUDIO   /   1.0",0,GRAY,0);
 box(d,304,23,140,32,16,active?0x183932:CARD);
 box(d,318,35,8,8,4,active?MINT:GRAY);
 txt(d,331,23,105,32,wait?L"Отсчёт":active?L"Работает":reason==DONE?L"Готово":L"Ожидание",1,active?MINT:GRAY,DT_CENTER);
 box(d,20,78,424,142,16,CARD);
 txt(d,36,87,192,28,L"Интервал, мс",2,WHITE,0);
 txt(d,240,87,188,28,L"Лимит кликов",2,WHITE,0);
 for(int i=0;i<2;i++){
  int x=36+i*204;
  box(d,x,119,189,47,9,!valid(i,i?b:a)?RED:GetFocus()==edit[i]?MINT:0x343D50);
  box(d,x+1,120,187,45,8,FIELD);
 }
 box(d,20,232,424,171,16,CARD);
 txt(d,36,235,220,28,L"Кнопка мыши",2,WHITE,0);
 txt(d,36,313,135,30,L"Позиция",2,WHITE,0);
 q=keyName(s,mark);append(q,L"  •  Запомнить точку");
 txt(d,165,313,263,30,s,1,GRAY,DT_RIGHT);
 for(int i=1;i<PLAY;i++){
  Box r=zones[i];int sel=i<=6?(i>3?b:a)==presets[i]:i<=9?button==i-7:fixed==i-10;
  int over=hover==i&&!active;
  UINT fill=sel?(over?0x25564E:0x1D423E):over?0x394358:CHIP;
  box(d,r.x,r.y,r.w,r.h,8,fill);
  LPCWSTR label=labels[i];
  if(i==11){
   if(hasPoint){q=coord(s,pos.x);q=append(q,L"  ×  ");coord(q,pos.y);}
   else {q=append(s,L"Точка  ·  ");keyName(q,mark);}
   label=s;
  }
  txt(d,r.x,r.y,r.w,r.h,label,i<=6?1:2,sel?MINT:WHITE,DT_CENTER);
 }
 LPCWSTR msg=NULL;
 if(!valid(0,a))msg=L"Укажи интервал от 20 до 60 000 мс";
 else if(!valid(1,b))msg=L"Укажи лимит от 0 до 999 999";
 else if(reason==OWN)msg=L"Стоп — курсор над окном ZelClick";
 else if(reason==FAILED)msg=L"Не удалось отправить клик или переместить курсор";
 else if(reason==BADPOINT)msg=L"Выбери точку за пределами окна";
 else if(reason==BADTIMER)msg=L"Не удалось запустить таймер";
 else if(reason==MOUSEDOWN)msg=L"Стоп — зажата кнопка мыши";
 else if(fixed&&!hasPoint){q=append(s,L"Наведи курсор на цель и нажми ");keyName(q,mark);msg=s;}
 if(msg)txt(d,20,409,424,46,msg,1,reason==NEEDPOINT?MINT:RED,DT_CENTER);
 else {
  q=append(s,L"Кликов   ");q=num(q,clicks);
  if(b){q=append(q,L"  /  ");num(q,b);}else append(q,L"  /  ∞");
  txt(d,22,409,265,46,s,2,WHITE,0);
  int rate=(10000+a/2)/a;
  if(rate<1)append(s,L"< 0,1 клика/с");
  else {q=num(s,rate/10);if(rate%10){q=append(q,L",");q=num(q,rate%10);}append(q,L" кл/с");}
  txt(d,292,409,150,46,s,2,MINT,DT_RIGHT);
 }
 UINT c=active?RED:MINT;
 box(d,20,462,424,52,13,hover==PLAY?(active?0xFF9BA5:0x84F1D4):c);
 if(wait){q=append(s,L"Отмена  ·  старт через ");q=num(q,wait);append(q,L" с");}
 else append(s,active?L"Остановить":L"Запустить через 3 с");
 txt(d,20,462,424,52,s,3,active?0x42131B:DEEP,DT_CENTER);
 q=keyName(s,hot);append(q,L"   Старт / стоп");
 txt(d,22,516,208,37,s,1,GRAY,0);
 txt(d,208,516,234,37,L"Esc   Остановить",1,GRAY,DT_RIGHT);
}
static LRESULT CALLBACK events(HWND w,UINT m,WPARAM wp,LPARAM lp){
 switch(m){
 case WM_ERASEBKGND:return 1;
 case WM_PAINT:{
  PAINTSTRUCT ps;HDC dc=BeginPaint(w,&ps);
  HDC d=CreateCompatibleDC(dc);int width=px(WIDTH),height=px(HEIGHT);
  HBITMAP buffer=CreateCompatibleBitmap(dc,width,height);
  HGDIOBJ old=SelectObject(d,buffer);
  draw(d);BitBlt(dc,0,0,width,height,d,0,0,SRCCOPY);
  SelectObject(d,old);DeleteObject(buffer);DeleteDC(d);EndPaint(w,&ps);return 0;
 }
 case WM_CTLCOLOREDIT:case WM_CTLCOLORSTATIC:
  SetTextColor((HDC)wp,rgb(active?GRAY:WHITE));SetBkColor((HDC)wp,rgb(FIELD));return (LRESULT)field;
 case WM_COMMAND:
  if((wp>>16)==EN_CHANGE)reason=READY;
  if(win)redraw();
  return 0;
 case WM_HOTKEY:
  if(wp==1)toggle(0);
  else if(wp==2)capturePoint();
  else if(wp==3&&active)stop(STOPPED);
  return 0;
 case WM_TIMER:if(wp==TIMER_ID)tick();return 0;
 case WM_SETCURSOR:
  if((HWND)wp==w&&(lp&65535)==1){
   POINT p;if(GetCursorPos(&p)&&ScreenToClient(w,&p)){
    int id=hit(p.x,p.y);SetCursor(id?hand:arrow);return 1;
   }
  }break;
 case WM_MOUSEMOVE:{
  int id=hit((short)lp,(short)(lp>>16));
  if(id!=hover){hover=id;redraw();}return 0;
 }
 case WM_LBUTTONDOWN:
  SetFocus(w);pressed=hit((short)lp,(short)(lp>>16));
  if(pressed)SetCapture(w);
  return 0;
 case WM_LBUTTONUP:{
  int id=pressed;pressed=0;
  if(id){ReleaseCapture();if(id==hit((short)lp,(short)(lp>>16)))action(id);}
  return 0;
 }
 case WM_CLOSE:
  if(active)stop(STOPPED);
  save();DestroyWindow(w);return 0;
 case WM_DESTROY:
  UnregisterHotKey(w,1);UnregisterHotKey(w,2);
  if(escBound)UnregisterHotKey(w,3);
  PostQuitMessage(0);return 0;
 }
 return DefWindowProcW(w,m,wp,lp);
}
static int bindKey(int id){
 for(int i=5;i<=10;i++)if(RegisterHotKey(win,id,MOD_NOREPEAT,VK_F1+i))return VK_F1+i;
 return 0;
}
static void fail(LPCWSTR msg){MessageBoxW(NULL,msg,title,0x10);ExitProcess(1);}
static int runApp(void){
 app=GetModuleHandleW(NULL);SetProcessDPIAware();
 RECT work={0,0,1024,768};SystemParametersInfoW(48,0,&work,0);
 dpi=GetDpiForSystem();
 if(dpi<72)dpi=96;
 while(dpi>72&&(px(HEIGHT+48)>work.bottom-work.top||px(WIDTH+32)>work.right-work.left))dpi-=2;
 LARGE_INTEGER f;QueryPerformanceFrequency(&f);freq=f.QuadPart;
 load();
 arrow=LoadCursorW(NULL,IDC_ARROW);hand=LoadCursorW(NULL,IDC_HAND);
 WNDCLASSW wc={0};wc.lpfnWndProc=events;wc.hInstance=app;wc.hCursor=arrow;
 wc.hIcon=LoadIconW(app,MAKEINTRESOURCEW(1));wc.lpszClassName=L"ZelClick.Native.1";
 HWND previous=FindWindowW(wc.lpszClassName,NULL);
 if(previous){ShowWindow(previous,9);SetForegroundWindow(previous);return 0;}
 if(!RegisterClassW(&wc))fail(L"Не удалось создать класс окна.");
 DWORD style=WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX|WS_CLIPCHILDREN;
 RECT r={0,0,px(WIDTH),px(HEIGHT)};AdjustWindowRect(&r,style,0);
 int width=r.right-r.left,height=r.bottom-r.top;
 win=CreateWindowExW(0,wc.lpszClassName,title,style,(work.left+work.right-width)/2,(work.top+work.bottom-height)/2,width,height,NULL,NULL,app,NULL);
 if(!win)fail(L"Не удалось открыть окно.");
 int dark=1;DwmSetWindowAttribute(win,20,&dark,sizeof(dark));COLORREF color=rgb(BG);DwmSetWindowAttribute(win,35,&color,sizeof(color));
 int sizes[]={11,14,16,18,24,22};
 for(int i=0;i<6;i++)font[i]=CreateFontW(-px(sizes[i]),0,0,0,i==1?500:600,0,0,0,1,0,0,5,0,L"Segoe UI");
 field=CreateSolidBrush(rgb(FIELD));
 hot=bindKey(1);mark=bindKey(2);
 if(!hot||!mark)fail(L"Не хватает свободных клавиш F6–F11. Закрой второй экземпляр или освободи две клавиши.");
 for(int i=0;i<2;i++){
  edit[i]=CreateWindowExW(0,L"EDIT",L"",WS_CHILD|WS_VISIBLE|ES_CENTER|ES_NUMBER,px(44+i*204),px(129),px(173),px(29),win,(HMENU)(UINT_PTR)(100+i),app,NULL);
  if(!edit[i])fail(L"Не удалось создать поле ввода.");
  SendMessageW(edit[i],WM_SETFONT,(WPARAM)font[5],1);SendMessageW(edit[i],EM_SETLIMITTEXT,i?6:5,0);
  setNum(i,i?limit:interval);
 }
 ShowWindow(win,1);
 MSG m;
 while(GetMessageW(&m,NULL,0,0)>0){
  if(m.message==WM_KEYDOWN){
   if(m.wParam==9&&!active){
    HWND next=edit[GetFocus()==edit[0]];SetFocus(next);SendMessageW(next,EM_SETSEL,0,-1);continue;
   }
   if(m.wParam==13&&!(m.lParam&(1LL<<30))){toggle(3);continue;}
   if(m.wParam==VK_ESCAPE){if(active)stop(STOPPED);else SetFocus(win);continue;}
  }
  TranslateMessage(&m);DispatchMessageW(&m);
 }
 for(int i=0;i<6;i++)DeleteObject(font[i]);
 DeleteObject(field);return 0;
}
#ifdef _WIN32
int WINAPI WinMain(HINSTANCE instance,HINSTANCE previous,char *line,int show){return runApp();}
#else
void entry(void){ExitProcess(runApp());}
#endif
