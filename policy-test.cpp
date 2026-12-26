
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <atomic>
#include <cstdint>
using HMONITOR=int;using HWND=int;using HDC=int;using BOOL=int;using LPARAM=intptr_t;
struct RECT {int left,top,right,bottom;};using LPRECT=RECT*;
struct MONITORINFO{unsigned cbSize;RECT rcMonitor;RECT rcWork;unsigned dwFlags;};
constexpr int TRUE=1,FALSE=0,SM_CMONITORS=80,MONITORINFOF_PRIMARY=1;
struct Mon {HMONITOR h;RECT r;bool p;};std::vector<Mon> monitors;
struct {int emptyDesktopMode=4;} g_settings;
std::atomic<bool> g_clickDesktopEnabled{false};
int clicked=0;bool cleared=false;bool app=false;int g_multitaskingViewHwnd=0;
bool HasVisibleDesktopApp(HWND){return app;}
void ClearClickHidden(){clicked=0;cleared=true;}
bool IsClickHidden(HMONITOR m){return clicked!=0&&clicked==m;}
int GetSystemMetrics(int){return (int)monitors.size();}
BOOL GetMonitorInfoW(HMONITOR m,MONITORINFO* info){for(auto& x:monitors)if(x.h==m){info->rcMonitor=x.r;info->dwFlags=x.p?1:0;return TRUE;}return FALSE;}
BOOL EnumDisplayMonitors(std::nullptr_t,std::nullptr_t,BOOL(*cb)(HMONITOR,HDC,LPRECT,LPARAM),LPARAM arg){for(auto& x:monitors)if(!cb(x.h,0,&x.r,arg))return TRUE;return TRUE;}
static int EmptyDesktopDecision(HWND taskbar, HMONITOR monitor) {
    int mode = g_settings.emptyDesktopMode;
    bool clickEnabled = g_clickDesktopEnabled.load();
    if (mode == 4 && !clickEnabled) return -1;
    if (GetSystemMetrics(SM_CMONITORS) != 2 ||
        g_multitaskingViewHwnd || HasVisibleDesktopApp(taskbar)) {
        if (clickEnabled) ClearClickHidden();
        return -1;
    }
    if (clickEnabled && IsClickHidden(monitor)) return 0;
    if (mode == 4) return -1;
    if (mode == 3) return 0;
    MONITORINFO info{sizeof(info)};
    if (!monitor || !GetMonitorInfoW(monitor, &info)) return -1;
    if (mode == 0) return (info.dwFlags & MONITORINFOF_PRIMARY) ? 1 : 0;

    struct Other { HMONITOR current; RECT rect; bool found; } other{monitor, {}, false};
    EnumDisplayMonitors(nullptr, nullptr, [](HMONITOR m, HDC, LPRECT rect, LPARAM p) -> BOOL {
        auto& other = *reinterpret_cast<Other*>(p);
        if (m != other.current) {
            other.rect = *rect;
            other.found = true;
            return FALSE;
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&other));
    if (!other.found || other.rect.left == info.rcMonitor.left)
        return (info.dwFlags & MONITORINFOF_PRIMARY) ? 1 : 0;
    bool thisIsLeft = info.rcMonitor.left < other.rect.left;
    return ((mode == 1) == thisIsLeft) ? 1 : 0;
}


int main(){
  int n=0;
  auto expect=[&](const char* name,int m,int wanted){++n;int got=EmptyDesktopDecision(99,m);if(got!=wanted){std::printf("FAIL %s: expected %d got %d\n",name,wanted,got);std::exit(1);}std::printf("PASS %s\n",name);};
  monitors={{1,{-2560,0,0,1440},false},{2,{0,0,2560,1440},true}};
  g_settings.emptyDesktopMode=0;expect("right primary kept",2,1);expect("left secondary hides",1,0);
  g_settings.emptyDesktopMode=1;expect("left kept",1,1);expect("right hides",2,0);
  g_settings.emptyDesktopMode=2;expect("left hides",1,0);expect("right kept",2,1);
  g_settings.emptyDesktopMode=3;expect("both hide left",1,0);expect("both hide right",2,0);
  g_settings.emptyDesktopMode=4;expect("normal left",1,-1);expect("normal right",2,-1);
  g_clickDesktopEnabled=true;clicked=1;expect("clicked left hides in normal mode",1,0);expect("unclicked right normal",2,-1);
  app=true;expect("app clears override",1,-1);if(clicked||!cleared)return 2;app=false;
  g_settings.emptyDesktopMode=3;g_multitaskingViewHwnd=1;expect("task view bypass",2,-1);g_multitaskingViewHwnd=0;
  monitors={{1,{0,0,1920,1080},true},{2,{1920,0,4480,1440},false}};
  g_settings.emptyDesktopMode=0;expect("left primary kept",1,1);expect("right secondary hides",2,0);
  g_settings.emptyDesktopMode=2;expect("mixed resolution right mode",2,1);expect("mixed resolution left hides",1,0);
  monitors={{1,{0,-1080,1920,0},false},{2,{0,0,2560,1440},true}};
  g_settings.emptyDesktopMode=1;expect("vertical falls back to primary",2,1);expect("vertical secondary hides",1,0);
  monitors.resize(1);expect("single monitor no override",1,-1);
  monitors={{1,{-1920,0,0,1080},false},{2,{0,0,2560,1440},true},{3,{2560,0,4480,1080},false}};expect("three monitor no override",2,-1);
  std::printf("%d policy assertions passed\n",n);
}
