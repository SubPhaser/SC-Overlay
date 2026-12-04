/*
SC Overlay: the Windows desktop as a SteamVR overlay, clicked where you look (Quest Pro eye tracking through Steam Link),
with its own keyboard panel.

    build.bat                 builds bin\scoverlay.exe (VS 2022 Build Tools, C++)
    bin\scoverlay.exe         run by SteamVR (auto-launch); every start registers scoverlay.vrmanifest again
    bin\scoverlay.exe --register
                              adds SC Overlay to SteamVR's apps with auto-launch on: the installer's step (Velopack
                              --veloapp-install runs it). Works with SteamVR closed.
    bin\scoverlay.exe --restore
                              puts back every SteamVR setting SC Overlay changed (restore.json) and unregisters it from
                              SteamVR: the uninstaller's step (Velopack --veloapp-uninstall runs it, also when SC Overlay
                              is removed in Windows' Apps). Through the OpenVR API while SteamVR runs, otherwise in
                              SteamVR's own files (the config folder named in %LOCALAPPDATA%\openvr\openvrpaths.vrpath).

Files: the program (exe, manifest, input\) sits wherever it is installed; everything of the user's lives in
%APPDATA%\SCOverlay: settings.json (settings, the desktop's position, gaze smoothing, the monitor), eyecal.json
(eye calibration runs), restore.json (the user's own SteamVR values from before SC Overlay changed them) and
scoverlay.log.

Controls (default bindings in input\ for Quest Pro / Touch, Index and Steam Link hands, changeable in SteamVR >
Controller bindings > SC Overlay):
    trigger (either hand)     left click where you look; hold it and turn the head to drag: the eyes aim the press,
                              the head moves the drag (eyes jump, the head glides), like the menu sliders
    stick press (either)      right click where you look
    the eyes/controller switch  by default both triggers together while a panel is looked at, then let go: the
                              controllers point instead of the eyes; the hand whose trigger was pulled last points
                              (and that pull clicks along its own ray); again: the eyes point. Recorded like the
                              show/hide combo (settings: BUTTON COMBOS > Switch eye tracking / controller > Change). While it is both triggers, a
                              trigger press on the desktop waits 120 ms for its partner, so the chord clicks nothing.
    stick                     scroll the window you look at
    grip while looking        held 0.25 s, the desktop locks to the hand with a tick (the short wait feels natural,
                              his choice) and moves with it, smoothed (One Euro); a trigger pulled before or during the grab cancels it and
                              puts the desktop back (that is a chord, not a move)
    stick while grabbing      up/down size (the keyboard's while it is looked at, else the desktop's), left/right opacity
    the show/hide combo       by default both triggers + both grips; pulled together (within 0.25 s) and held 0.4 s it
                              shows or hides the desktop, wherever he looks; the start window and the hold keep a game's
                              two-handed grabs from firing it. Any set of buttons can be recorded in the settings (SHOW
                              AND HIDE > Change: press them one by one, each lights up, and a ring fills over 2 s after
                              the last press; full, the combo is saved). Each button is its own action per hand.
                              A grab its grips started is undone (the desktop goes back where it was), and the
                              both-triggers switch only fires on release when no grip joined in.
    wrist button              (OPEN WITH CONTROLLERS: Look at wrist or Both) turn the back of the left hand toward the face and a glass
                              circle with a monitor icon appears on the wrist; resting the gaze on it for 0.5 s fills
                              its ring and shows or hides the desktop
The lock button left of the gear turns moving on or off (saved at once): an open padlock while the grip can move
the desktop, a closed amber padlock while it is locked in place, where a grip does nothing.
The settings live behind the gear under the desktop's bottom right corner: look at it and pull the trigger, and the
settings panel takes the keyboard's place (the keyboard shrinks a little as it fades out, the panel grows into place,
0.2 s, the same way back); the gear again brings the keyboard back. Every change applies and saves at once, there is no
save button. Three columns:
    DISPLAY   OPACITY, CURVE and KEYBOARD (its width). Look at a slider and hold the trigger, then turn the head: the
              slider follows the head (not the eyes, which are too jumpy for fine steps) until the trigger is let go.
              Curvature bends the desktop around the viewer (OpenVR curvature, the share of a full circle its width
              spans); hit tests, the cursor and the gear follow the arc.
    EYES      the eye calibration (below)
    STATUS    eye data arriving, and the face data forwarded to the user's port (refused: nothing listens there); with
              no eye data it says where eye tracking is turned on in the Quest Pro
    OPEN WITH CONTROLLERS  a segmented switch, Look at wrist / Button combo / Both (default Button combo)
    BUTTON COMBOS  (headed QUEST or INDEX: the controller in use, each with its own pair) "Show / hide desktop" and
              "Switch eye tracking / controller", each its name over its buttons as
              chips, with Change (a combo is only ever changed by recording a new one, never emptied; Change with no
              button for 8 s keeps the old one)
    SCREEN    every monitor as a tile (thumbnail, name, resolution), the shown one ringed amber; a click switches. The
              choice is kept by the monitor's own id, so it survives a reorder; an unplugged monitor falls back to the
              main one until it is back.
    UPDATES   the version and "Check for updates"
    ERROR REPORTS  the switch for the automatic error reports (on by default; see the error reports section)
    ADVANCED  Ports, folded: the port SC Overlay listens on (Steam Link follows it live) and the user's port it
              forwards to, each with - and + (held, they repeat)
Calibration: the first one starts by itself when no eyecal.json exists (once eye data arrives and the desktop
shows); CALIBRATE repeats it any time. It shows
nine dots one after another on the desktop itself (centre, then around from the top left corner); he looks at each
dot's amber centre. First a panel in the middle of the desktop says how (look at the centre, keep the head still and
centred, move only the eyes) while its ring fills for 5 s, then the dots start by themselves. A dot takes itself: its
ring fills while the gaze and the head stay steady (within 1.5° over 0.25 s windows) for 0.8 s, and a blink or a
glance away empties it. The raw gaze of that steady time (median) and the dot's angle in the head's view are added to
eyecal.json as one run, and the correction is fitted from
all kept runs (see the eye calibration section); the row shows the mean error before and after it. More
runs average out the misses. A grip cancels a run. The log lists for every dot how far the raw gaze landed from it on
the desktop in cm, and the fit. Dots fixed in the head's view were tried first: there his eyes were within half a
degree, so the error only shows where the desktop really sits.
The look: the dark iOS kit (glass panels as plain translucent fills, never a live blur; amber for what can be
pressed). Panels are drawn with GDI+ only when something on them changes; opening, closing and opacity are overlay
alpha and width changes, never a redraw, so at rest nothing is drawn. --preview draws every panel once into
%APPDATA%\SCOverlay\preview (sheet.png shows them all) without SteamVR.
The keyboard is fixed under the desktop's bottom edge, tilted toward him like a laptop's, its width
fixed (keyboard_width); it moves and fades with the desktop, and sizing the desktop leaves it as it is. A key press
feels like a laptop key: the cap sinks into its well for 110 ms (or while it repeats), a short synthesized click
plays, and the controller gives one crisp tick. Its keys are the user's own Windows keyboard layout (the layout of the
window in front, read again every second): each key is a physical key position (scan code) and shows what that key
types plain, with Shift and with AltGr (the AltGr character small in the bottom right corner). fn shows the F1-F12 row above the number row
until fn is pressed again (the panel grows by that row). Shift, Ctrl, Alt, AltGr
and Win are one-shot: they hold for the next key. Characters are typed as Unicode, so the program receiving them sees
exactly the character on the cap; Ctrl, Alt and Win combinations send the key itself.
Hand tracking (Steam Link hands, controller type svl_hand_interaction_augmented; Virtual Desktop hands, vd_hand_controller,
with the same inputs; own bindings in input\): a pinch
is the trigger and a thumb-to-middle-finger pinch is the right click. On the desktop a short pinch clicks; a pinch
held still for 0.3 s (shorter turns quick taps into drags) presses the mouse button down (a tick says so) and then the press follows the gaze until the
pinch opens, for dragging windows and selecting text; a pinch that moves the hand up or down by 2.5 cm scrolls like a
touch screen (the page follows the hand) and clicks nothing; let go mid-swipe and the page glides on and slows down
like an iPhone's (momentum decaying with a 0.45 s time constant), until a new pinch catches it. A fist never grabs the desktop. With both hands tracked, the show/hide chord is both middle-finger pinches together
(within 0.25 s, held 0.4 s), and a glass circle with a monitor icon appears on either palm when he opens that hand and looks at
the palm for 0.3 s; resting the gaze on it for 0.5 s fills its thin white ring and shows or hides the desktop (a click
sounds, the ring stays full until the palm is gone for 0.5 s). Measured on Steam Link hands: an open palm looked at points the tip pose's y axis at the eyes
on the left hand (dot with the hand-to-eye direction 0.88-0.92) and away from them on the right (-0.95 to -0.98, its
pose is mirrored); on a racing wheel that dot stays within 0.3 (left) and 0.4 (right) of zero, so the palm rule never
fires while driving. Distance, height and gaze alone could not tell the two apart, and Steam Link's grip does
not see fingers closed on a real wheel. The hand must also be open: the largest curl of index to little finger in
SteamVR's skeleton summary (actions skel_left/skel_right, 0 straight, 1 a fist) under 0.25 to show, 0.35 to stay.
His open hand, held to the eyes and measured with both hands, gave at most 0.10 (left 0.096, right 0.086); the limit is
0.15 looser, one fixed number for everyone.

Every button only reaches SC Overlay while your gaze (or, without eye data, the controller ray) is on one of its panels;
then its action set runs at overlay global priority, which keeps those buttons away from VRChat. Looking elsewhere,
VRChat gets every button as usual.

The real mouse wins: while he moves or clicks the physical mouse (a low-level hook, injected events ignored) and for
1.5 s after, the gaze stops steering the pointer, the trigger stops clicking the desktop, and the real Windows pointer
(its current shape: arrow, text beam, hand) is drawn on the desktop at its true size, since desktop duplication leaves
the pointer out of the image. Then the gaze takes over again.

Eye data, first source: SteamVR's own eye input, the action /actions/main/in/gaze of type eyetracking bound to
/user/head/eyetracking per HMD controller type (input/bindings_rift.json: Virtual Desktop). Its world-space ray is turned
into the head's space and feeds the same path as OSC; while it flows, OSC packets are ignored.
Second source: Steam Link sends OSC (/sl/eyeTrackedGazePoint, three floats, a head-space direction, -Z forward) to its OSC
output port (SteamVR setting driver_vrlink/OSCOutPort; unset means Steam Link's default, 9000, VRChat's own port). That
port belongs to whatever the user already runs (the VRCFaceTracking Steam Link module has 9015 hard-coded and binds it
alone), so at every start SC Overlay reads it: a value it did not write itself is the user's own and is kept in
restore.json (steamlink_port_user, null when unset). SC Overlay then listens on a free port of its own (9025, or the next
free one above it, never the user's port, 9000, 9001 or vrserver's 9016), points Steam Link at it (steamlink_port_ours)
and forwards every packet unchanged to the user's port, so face tracking in VRCFT keeps working while SC Overlay runs.
It also turns on Steam Link's OSC output and eye sharing (useOSC, shareEyeTrackingData) when they are off, keeping the
old values for --restore, and says so in a SteamVR notification. Without eye data the right controller's ray points
instead.

Capture is DXGI desktop duplication of one monitor (settings.json "monitor", the SCREEN row): the monitors of the GPU
SteamVR runs on come first, then those of any other GPU (a laptop's built-in screen often hangs off the integrated
one). A monitor on SteamVR's GPU is copied on the GPU into a shared texture; one on another GPU is duplicated by a device
on that GPU and its frames come over through system memory. An alpha pass forces the image opaque, since duplicated
frames can carry alpha 0. The process is per-monitor DPI aware, so all pixel coordinates are physical.

The desktop always opens where the head looks, up and down included: its pose is kept relative to the head's view
frame without roll (rel_head, taken when a grab ends), and every show (start, watch, four buttons) puts it there
around the current head, at the same distance and angle to the eyes he last set, so looking down opens it low and
facing up at him, looking up opens it high.

settings.json is written on every change. Fatal errors are logged, shown as a SteamVR notification and exit with code 1.
*/
#define WIN32_LEAN_AND_MEAN
#define _WIN32_WINNT 0x0A00
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <d3d11.h>
#include <dxgi1_6.h>
#include <d3dcompiler.h>
#include <cmath>
#include <cstdio>
#include <share.h>
#include <cstdarg>
#include <cstdint>
#include <string>
#include <vector>
#include <algorithm>
#include <thread>
#include <atomic>
#include <mutex>
#include <optional>
#include <fstream>
#include <sstream>
#include <mmsystem.h>
#include <memory>
#include <objidl.h>
#include <gdiplus.h>
#include <winhttp.h>
#include <shlobj.h>
#include <tlhelp32.h>
#include "openvr/openvr.h"
#define PICOJSON_USE_INT64  // SteamVR's files hold integers that a double would round
#include "picojson.h"
#include "velopack/Velopack.hpp"

#ifndef SC_VERSION
#define SC_VERSION "dev"  // build.bat passes the version from VERSION
#endif
static const char* APP_KEY = "sc.overlay";

// ---------------------------------------------------------------- log / fail
static FILE* g_log = nullptr;
static bool g_vrUp = false;
static vr::VROverlayHandle_t g_notifyOv = vr::k_ulOverlayHandleInvalid;

static void logf(const char* fmt, ...) {
    if (!g_log) return;
    SYSTEMTIME st; GetLocalTime(&st);
    fprintf(g_log, "%02d:%02d:%02d.%03d ", st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
    va_list ap; va_start(ap, fmt); vfprintf(g_log, fmt, ap); va_end(ap);
    fputc('\n', g_log); fflush(g_log);
}

// ---------------------------------------------------------------- error reports
// When SC Overlay stops on an error (fail) or crashes, it sends ONE report to the SC Overlay error endpoint, unless the
// user switched "Send error reports" off in the settings. A report holds exactly these four fields and nothing else:
//   app      "SC Overlay"
//   version  this build's version (SC_VERSION)
//   windows  the Windows build number, e.g. 26200
//   error    the error as it is written in this source file: the text handed to fail() BEFORE any value is filled
//            in ("UDP port %d is taken", never the port, a path, a name or a device of the user's PC), or for a crash
//            "crash" and the exception code ("crash c0000005")
// No user name, machine name, path, log line or setting is ever put in it. The endpoint takes no token and keeps no IP.
static const wchar_t* REPORT_HOST = L"scoverlay-reports.subphaser.workers.dev";
static const wchar_t* REPORT_PATH = L"/report";
static std::atomic<bool> g_sendErrors{ true };  // settings.json send_errors, the switch in the settings panel
static std::string jsonQuote(const std::string& v) {
    std::string o = "\"";
    for (unsigned char ch : v) {
        if (ch == '"' || ch == '\\') { o += '\\'; o += (char)ch; }
        else if (ch < 0x20) { char e[8]; snprintf(e, sizeof e, "\\u%04x", ch); o += e; }
        else o += (char)ch;
    }
    return o + "\"";
}
static unsigned windowsBuild() {
    typedef LONG(WINAPI * RtlGetVersionFn)(PRTL_OSVERSIONINFOW);
    auto fn = (RtlGetVersionFn)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion");
    RTL_OSVERSIONINFOW vi{}; vi.dwOSVersionInfoSize = sizeof vi;
    return fn && fn(&vi) == 0 ? (unsigned)vi.dwBuildNumber : 0;
}
static void sendErrorReport(const std::string& error) {
    if (!g_sendErrors) { logf("error report not sent: switched off in the settings"); return; }
    std::string body = "{\"app\":\"SC Overlay\",\"version\":" + jsonQuote(SC_VERSION) + ",\"windows\":" + std::to_string(windowsBuild()) +
                       ",\"error\":" + jsonQuote(error) + "}";
    HINTERNET ses = WinHttpOpen(L"SC Overlay", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    HINTERNET con = ses ? WinHttpConnect(ses, REPORT_HOST, INTERNET_DEFAULT_HTTPS_PORT, 0) : nullptr;
    HINTERNET req = con ? WinHttpOpenRequest(con, L"POST", REPORT_PATH, nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE) : nullptr;
    DWORD code = 0, sz = sizeof code;
    if (req) {
        WinHttpSetTimeouts(req, 3000, 3000, 3000, 3000);
        if (WinHttpSendRequest(req, L"Content-Type: application/json\r\n", (DWORD)-1L, (LPVOID)body.data(), (DWORD)body.size(), (DWORD)body.size(), 0) &&
            WinHttpReceiveResponse(req, nullptr))
            WinHttpQueryHeaders(req, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &code, &sz, WINHTTP_NO_HEADER_INDEX);
    }
    if (code == 200 || code == 204) logf("error report sent");
    else logf("error report not delivered (HTTP %lu, error %lu)", code, GetLastError());
    if (req) WinHttpCloseHandle(req);
    if (con) WinHttpCloseHandle(con);
    if (ses) WinHttpCloseHandle(ses);
}
static LONG WINAPI crashFilter(EXCEPTION_POINTERS* ep) {
    char b[32]; snprintf(b, sizeof b, "crash %08lx", (unsigned long)ep->ExceptionRecord->ExceptionCode);
    logf("%s", b);
    sendErrorReport(b);
    return EXCEPTION_CONTINUE_SEARCH;
}

[[noreturn]] static void fail(const char* fmt, ...) {
    char buf[1024];
    va_list ap; va_start(ap, fmt); vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
    logf("FATAL: %s", buf);
    sendErrorReport(fmt);  // the text as written here, not buf: no value from the user's PC leaves it
    if (g_vrUp && g_notifyOv != vr::k_ulOverlayHandleInvalid && vr::VRNotifications()) {
        vr::VRNotificationId id;
        vr::VRNotifications()->CreateNotification(g_notifyOv, 0, vr::EVRNotificationType_Transient,
            (std::string("SC Overlay stopped: ") + buf).c_str(), vr::EVRNotificationStyle_None, nullptr, &id);
        Sleep(5000);
    }
    if (g_vrUp) vr::VR_Shutdown();
    ExitProcess(1);
}

// the failing call itself is part of the error text, so its report names it
#define HR(x) do { HRESULT _h = (x); if (FAILED(_h)) fail(#x " failed 0x%08lx", (unsigned long)_h); } while (0)

static double nowS() {
    static LARGE_INTEGER f = [] { LARGE_INTEGER q; QueryPerformanceFrequency(&q); return q; }();
    LARGE_INTEGER c; QueryPerformanceCounter(&c);
    return (double)c.QuadPart / (double)f.QuadPart;
}

static std::string utf8(const std::wstring& w) {
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, nullptr, 0, nullptr, nullptr);
    std::string s(n - 1, 0);
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), -1, &s[0], n, nullptr, nullptr);
    return s;
}
static std::wstring wide(const std::string& u) {
    int n = MultiByteToWideChar(CP_UTF8, 0, u.c_str(), -1, nullptr, 0);
    std::wstring w(n - 1, 0); MultiByteToWideChar(CP_UTF8, 0, u.c_str(), -1, &w[0], n);
    return w;
}

// ---------------------------------------------------------------- math
struct V3 { float x = 0, y = 0, z = 0; };
static V3 v3(float x, float y, float z) { V3 v; v.x = x; v.y = y; v.z = z; return v; }
static V3 operator+(V3 a, V3 b) { return v3(a.x + b.x, a.y + b.y, a.z + b.z); }
static V3 operator-(V3 a, V3 b) { return v3(a.x - b.x, a.y - b.y, a.z - b.z); }
static V3 operator*(V3 a, float s) { return v3(a.x * s, a.y * s, a.z * s); }
static float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static V3 cross(V3 a, V3 b) { return v3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }
static float len(V3 a) { return std::sqrt(dot(a, a)); }
static V3 norm(V3 a) { float l = len(a); return l > 1e-6f ? a * (1.0f / l) : a; }
static float clampf(float v, float a, float b) { return v < a ? a : (v > b ? b : v); }

using M34 = vr::HmdMatrix34_t;
static V3 col(const M34& m, int j) { return v3(m.m[0][j], m.m[1][j], m.m[2][j]); }
static void setCol(M34& m, int j, V3 v) { m.m[0][j] = v.x; m.m[1][j] = v.y; m.m[2][j] = v.z; }
static M34 ident() { M34 m{}; m.m[0][0] = m.m[1][1] = m.m[2][2] = 1; return m; }
static M34 mul(const M34& a, const M34& b) {
    M34 r{};
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 4; j++) {
            float s = (j == 3) ? a.m[i][3] : 0.0f;
            for (int k = 0; k < 3; k++) s += a.m[i][k] * b.m[k][j];
            r.m[i][j] = s;
        }
    return r;
}
static M34 rinv(const M34& m) {
    M34 r{};
    for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) r.m[i][j] = m.m[j][i];
    V3 t = col(m, 3);
    for (int i = 0; i < 3; i++) r.m[i][3] = -(r.m[i][0] * t.x + r.m[i][1] * t.y + r.m[i][2] * t.z);
    return r;
}
static V3 xdir(const M34& m, V3 d) {
    return v3(m.m[0][0] * d.x + m.m[0][1] * d.y + m.m[0][2] * d.z,
              m.m[1][0] * d.x + m.m[1][1] * d.y + m.m[1][2] * d.z,
              m.m[2][0] * d.x + m.m[2][1] * d.y + m.m[2][2] * d.z);
}
static M34 fromAxes(V3 x, V3 y, V3 z, V3 p) { M34 m{}; setCol(m, 0, x); setCol(m, 1, y); setCol(m, 2, z); setCol(m, 3, p); return m; }
static M34 translate(float x, float y, float z) { M34 m = ident(); m.m[0][3] = x; m.m[1][3] = y; m.m[2][3] = z; return m; }
static M34 rotX(float a) { M34 m = ident(); m.m[1][1] = std::cos(a); m.m[1][2] = -std::sin(a); m.m[2][1] = std::sin(a); m.m[2][2] = std::cos(a); return m; }
static const float DEG = 3.14159265f / 180.0f;

// keeps the panel's facing, removes roll so its top edge stays level
static M34 upright(const M34& m) {
    V3 z = norm(col(m, 2));
    V3 x = cross(v3(0, 1, 0), z);
    if (len(x) < 0.15f) return m;
    x = norm(x);
    V3 y = norm(cross(z, x));
    return fromAxes(x, y, z, col(m, 3));
}

// a panel `dist` in front of the head (level), `drop` below eye height, its top tilted away by `tiltDeg`
static M34 placeInFront(const M34& hmd, float dist, float drop, float tiltDeg) {
    V3 f = col(hmd, 2) * -1.0f; f.y = 0;
    f = len(f) < 0.1f ? v3(0, 0, -1) : norm(f);
    V3 c = col(hmd, 3) + f * dist + v3(0, drop, 0);
    V3 z = f * -1.0f;
    V3 x = norm(cross(v3(0, 1, 0), z));
    V3 y = cross(z, x);
    return mul(fromAxes(x, y, z, c), rotX(-tiltDeg * DEG));
}

// One Euro filter: steady while the eyes rest, quick when they jump
struct LowPass { float y = 0; bool init = false; float run(float x, float a) { if (!init) { y = x; init = true; } else y = a * x + (1 - a) * y; return y; } };
struct OneEuro {
    float minCut = 0.8f, beta = 8.0f, dCut = 1.0f; LowPass x, dx;
    static float alpha(float cut, float dt) { float tau = 1.0f / (2 * 3.14159265f * cut); return 1.0f / (1.0f + tau / dt); }
    float run(float v, float dt) {
        float d = x.init ? (v - x.y) / dt : 0.0f;
        float ed = dx.run(d, alpha(dCut, dt));
        return x.run(v, alpha(minCut + beta * std::fabs(ed), dt));
    }
    void reset() { x.init = dx.init = false; }
};

// ---------------------------------------------------------------- config
struct PanelCfg { M34 pose = ident(); float width = 1.0f; float alpha = 1.0f; float curve = 0.0f; bool placed = false; };
// ---------------------------------------------------------------- buttons
// Every controller button SC Overlay reads on its own, per hand: bit hand * B_PER_HAND + button. A combo is a set of these
// bits, recorded by the user in the settings: the show/hide combo and the eyes/controller switch, each kept apart for
// Quest (Touch) and for Index controllers (F_TOUCH, F_INDEX), the pair in use picked from SteamVR's controller type.
// Defaults: show/hide both triggers and both grips on Quest (Steam Link sends the Quest Pro thumb rest as a touch only,
// no press), the left trackpad click on Index; the switch both triggers on both. A combo may be one button; it is changed
// only by recording a new one and is never empty.
enum { B_TRIGGER, B_GRIP, B_A, B_B, B_STICK, B_PAD, B_PER_HAND };  // B_PAD: the Index trackpad's click (Touch has none)
static const char* BTN_KEY[B_PER_HAND] = { "trigger", "grip", "a", "b", "stick", "pad" };
enum { F_TOUCH, F_INDEX };
static uint32_t btnBit(int hand, int b) { return 1u << (hand * B_PER_HAND + b); }
static const uint32_t COMBO_DEFAULT = (1u << B_TRIGGER) | (1u << B_GRIP) | (1u << (B_PER_HAND + B_TRIGGER)) | (1u << (B_PER_HAND + B_GRIP));
static const int COMBO_MAX = 8;
static int bitCount(uint32_t m) { int n = 0; for (; m; m &= m - 1) n++; return n; }
static std::string comboText(uint32_t m) {
    std::string o;
    for (int h = 0; h < 2; h++) for (int b = 0; b < B_PER_HAND; b++)
        if (m & btnBit(h, b)) o += (o.empty() ? "" : " + ") + std::string(h ? "right " : "left ") + BTN_KEY[b];
    return o;
}
static const uint32_t SWITCH_DEFAULT = (1u << B_TRIGGER) | (1u << (B_PER_HAND + B_TRIGGER));
static const uint32_t INDEX_OPEN_DEFAULT = 1u << B_PAD;  // the left trackpad click
static uint32_t comboFromJson(const picojson::object& o, const char* key, uint32_t def) {
    auto it = o.find(key);
    if (it == o.end() || !it->second.is<picojson::array>()) return def;
    uint32_t m = 0;
    for (auto& e : it->second.get<picojson::array>()) if (e.is<std::string>())
        for (int h = 0; h < 2; h++) for (int b = 0; b < B_PER_HAND; b++)
            if (e.get<std::string>() == std::string(h ? "right_" : "left_") + BTN_KEY[b]) m |= btnBit(h, b);
    return m ? m : def;
}
static picojson::value comboToJson(uint32_t m) {
    picojson::array a;
    for (int h = 0; h < 2; h++) for (int b = 0; b < B_PER_HAND; b++)
        if (m & btnBit(h, b)) a.push_back(picojson::value(std::string(h ? "right_" : "left_") + BTN_KEY[b]));
    return picojson::value(a);
}
enum { OPEN_WRIST, OPEN_BUTTONS, OPEN_BOTH };  // what shows and hides the desktop

struct Config {
    PanelCfg desk;
    float keybWidth = 0.88f;  // fixed: sizing the desktop leaves the keyboard alone
    M34 relHead = ident(); bool hasRel = false;  // the desktop in the head's level frame, from his last grab
    bool visible = true;
    bool moveLocked = false;  // the lock button: the grip no longer moves the desktop
    std::wstring monitorId;   // the chosen monitor's device path (listMonitors); empty: the main monitor
    bool sendErrors = true;   // error reports (see the error reports section)
    int openWith = OPEN_BUTTONS;     // wrist look, the button combo, or both
    uint32_t combo[2] = { COMBO_DEFAULT, INDEX_OPEN_DEFAULT };   // the show/hide combo per F_TOUCH / F_INDEX (buttons section)
    uint32_t switchCombo[2] = { SWITCH_DEFAULT, SWITCH_DEFAULT }; // the eyes/controller switch, the same way
    float gazeMinCutoff = 0.8f, gazeBeta = 8.0f, dragStart = 0.025f;
};
static Config g_cfg;
static std::wstring g_root;  // the installed program: bin\, input\, scoverlay.vrmanifest
static std::wstring g_data;  // the user's files: %APPDATA%\SCOverlay

// a JSON file read whole (a BOM is skipped); false when it does not exist, fatal when it is no JSON
static bool readJsonFile(const std::wstring& path, picojson::value& v, const char* name) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return false;
    std::stringstream ss; ss << f.rdbuf(); std::string t = ss.str();
    if (t.size() >= 3 && (uint8_t)t[0] == 0xEF && (uint8_t)t[1] == 0xBB && (uint8_t)t[2] == 0xBF) t.erase(0, 3);
    std::string err = picojson::parse(v, t);
    if (!err.empty()) fail("%s is not valid JSON: %s", name, err.c_str());
    return true;
}
// written to a .tmp beside it and moved over it, so a crash never leaves half a file
static void writeJsonFile(const std::wstring& dst, const picojson::value& v, const char* name) {
    std::string t = v.serialize(true);
    std::wstring tmp = dst + L".tmp";
    { std::ofstream f(tmp, std::ios::binary | std::ios::trunc); if (!f) fail("cannot write %s.tmp", name); f << t; if (!f) fail("writing %s.tmp failed", name); }
    if (!MoveFileExW(tmp.c_str(), dst.c_str(), MOVEFILE_REPLACE_EXISTING)) fail("cannot replace %s (error %lu)", name, GetLastError());
}

static double jnum(const picojson::object& o, const char* k, double d) {
    auto it = o.find(k); return (it != o.end() && it->second.is<double>()) ? it->second.get<double>() : d;
}
static bool jbool(const picojson::object& o, const char* k, bool d) {
    auto it = o.find(k); return (it != o.end() && it->second.is<bool>()) ? it->second.get<bool>() : d;
}
static void panelFromJson(const picojson::object& o, const char* k, PanelCfg& p) {
    auto it = o.find(k);
    if (it == o.end() || !it->second.is<picojson::object>()) return;
    const auto& po = it->second.get<picojson::object>();
    p.width = (float)jnum(po, "width", p.width);
    p.alpha = (float)jnum(po, "alpha", p.alpha);
    p.curve = (float)jnum(po, "curvature", p.curve);
    p.placed = jbool(po, "placed", false);
    auto pit = po.find("pose");
    if (pit != po.end() && pit->second.is<picojson::array>() && pit->second.get<picojson::array>().size() == 12) {
        const auto& a = pit->second.get<picojson::array>();
        for (int i = 0; i < 12; i++) p.pose.m[i / 4][i % 4] = (float)a[i].get<double>();
    } else p.placed = false;
}
static picojson::value panelToJson(const PanelCfg& p) {
    picojson::object o; picojson::array a;
    for (int i = 0; i < 12; i++) a.push_back(picojson::value((double)p.pose.m[i / 4][i % 4]));
    o["pose"] = picojson::value(a); o["width"] = picojson::value((double)p.width);
    o["alpha"] = picojson::value((double)p.alpha); o["curvature"] = picojson::value((double)p.curve); o["placed"] = picojson::value(p.placed);
    return picojson::value(o);
}
static void loadConfig() {
    picojson::value v;
    if (!readJsonFile(g_data + L"\\settings.json", v, "settings.json")) { logf("no settings.json yet, defaults"); g_cfg.desk.width = 1.1f; return; }
    if (!v.is<picojson::object>()) fail("settings.json is not a JSON object");
    const auto& o = v.get<picojson::object>();
    g_cfg.desk.width = 1.1f;
    panelFromJson(o, "desk", g_cfg.desk);
    g_cfg.visible = jbool(o, "visible", true);
    g_cfg.moveLocked = jbool(o, "move_locked", false);
    g_cfg.keybWidth = (float)jnum(o, "keyboard_width", 0.88);
    { PanelCfg r; panelFromJson(o, "rel_head", r); g_cfg.hasRel = r.placed; g_cfg.relHead = r.pose; }
    { auto it = o.find("monitor_id"); if (it != o.end() && it->second.is<std::string>()) g_cfg.monitorId = wide(it->second.get<std::string>()); }
    g_cfg.sendErrors = jbool(o, "send_errors", true); g_sendErrors = g_cfg.sendErrors;
    { auto it = o.find("open_with"); if (it != o.end() && it->second.is<std::string>()) {
        const std::string& v = it->second.get<std::string>(); g_cfg.openWith = v == "wrist" ? OPEN_WRIST : v == "both" ? OPEN_BOTH : OPEN_BUTTONS; } }
    g_cfg.combo[F_TOUCH] = comboFromJson(o, "open_combo", COMBO_DEFAULT);
    g_cfg.switchCombo[F_TOUCH] = comboFromJson(o, "switch_combo", SWITCH_DEFAULT);
    g_cfg.combo[F_INDEX] = comboFromJson(o, "open_combo_index", INDEX_OPEN_DEFAULT);
    g_cfg.switchCombo[F_INDEX] = comboFromJson(o, "switch_combo_index", SWITCH_DEFAULT);
    g_cfg.gazeMinCutoff = (float)jnum(o, "gaze_min_cutoff", 0.8);
    g_cfg.gazeBeta = (float)jnum(o, "gaze_beta", 8.0);
    g_cfg.dragStart = (float)jnum(o, "drag_start_m", 0.025);
}
static void saveConfig() {
    picojson::object o;
    o["desk"] = panelToJson(g_cfg.desk);
    o["visible"] = picojson::value(g_cfg.visible); o["move_locked"] = picojson::value(g_cfg.moveLocked); o["keyboard_width"] = picojson::value((double)g_cfg.keybWidth);
    if (g_cfg.hasRel) { PanelCfg r; r.pose = g_cfg.relHead; r.placed = true; o["rel_head"] = panelToJson(r); }
    o["monitor_id"] = picojson::value(utf8(g_cfg.monitorId));
    o["send_errors"] = picojson::value(g_cfg.sendErrors);
    o["open_with"] = picojson::value(std::string(g_cfg.openWith == OPEN_WRIST ? "wrist" : g_cfg.openWith == OPEN_BOTH ? "both" : "buttons"));
    o["open_combo"] = comboToJson(g_cfg.combo[F_TOUCH]); o["switch_combo"] = comboToJson(g_cfg.switchCombo[F_TOUCH]);
    o["open_combo_index"] = comboToJson(g_cfg.combo[F_INDEX]); o["switch_combo_index"] = comboToJson(g_cfg.switchCombo[F_INDEX]);
    o["gaze_min_cutoff"] = picojson::value((double)g_cfg.gazeMinCutoff); o["gaze_beta"] = picojson::value((double)g_cfg.gazeBeta);
    o["drag_start_m"] = picojson::value((double)g_cfg.dragStart);
    writeJsonFile(g_data + L"\\settings.json", picojson::value(o), "settings.json");
}

// ---------------------------------------------------------------- eye gaze over OSC (Steam Link)
static std::mutex g_gazeMx;
static V3 g_gazeDir = v3(0, 0, -1);
static double g_gazeT = -1;
static std::atomic<uint64_t> g_gazeCount{0};
static std::atomic<double> g_actGazeT{-1};  // last valid sample of SteamVR's own eye input; while it flows, OSC is ignored
static std::atomic<bool> g_run{true};

static uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
static float bef(const uint8_t* p) { uint32_t u = be32(p); float f; memcpy(&f, &u, 4); return f; }
static size_t pad4(size_t n) { return (n + 3) & ~(size_t)3; }

static void oscParse(const uint8_t* p, size_t n, int depth) {
    if (depth > 4 || n < 4) return;
    if (n >= 16 && memcmp(p, "#bundle", 8) == 0) {
        size_t i = 16;
        while (i + 4 <= n) { uint32_t sz = be32(p + i); i += 4; if (sz > n - i) return; oscParse(p + i, sz, depth + 1); i += sz; }
        return;
    }
    size_t al = strnlen((const char*)p, n);
    if (al >= n || strcmp((const char*)p, "/sl/eyeTrackedGazePoint") != 0) return;
    size_t i = pad4(al + 1);
    if (i >= n || p[i] != ',') return;
    size_t tl = strnlen((const char*)p + i, n - i);
    size_t a = i + pad4(tl + 1);
    if (tl < 4 || memcmp(p + i, ",fff", 4) != 0 || a + 12 > n) return;
    V3 d = v3(bef(p + a), bef(p + a + 4), bef(p + a + 8));
    if (!std::isfinite(d.x) || !std::isfinite(d.y) || !std::isfinite(d.z) || len(d) < 1e-4f) return;
    if (nowS() - g_actGazeT.load() < 0.25) return;
    std::lock_guard<std::mutex> lk(g_gazeMx);
    g_gazeDir = norm(d); g_gazeT = nowS(); g_gazeCount++;
}

// a head-space direction as angles: yaw positive to the right, pitch positive up (OpenVR head: +x right, +y up, -z forward)
static void gazeAngles(V3 d, float& yaw, float& pit) { yaw = std::atan2(d.x, -d.z); pit = std::atan2(d.y, std::sqrt(d.x * d.x + d.z * d.z)); }
static V3 angleDir(float yaw, float pit) { return v3(std::sin(yaw) * std::cos(pit), std::sin(pit), -std::cos(yaw) * std::cos(pit)); }
// ---------------------------------------------------------------- eye calibration (eyecal.json)
// Every finished calibration run is kept in eyecal.json (the last CAL_KEEP runs, each dot as the dot's and the raw
// gaze's angles in the head's view, degrees). The correction is fitted afresh from all kept runs at every start and
// after every run: per axis, true angle = a polynomial in the raw yaw and pitch (quadratic from two runs on, linear
// with one), least squares with dots that miss by far more than the rest dropped as misses. Measured on his three
// first runs, held out run by run: no correction 0.81 deg mean error, gain and offset 0.62, linear 0.51, quadratic 0.48.
struct CalDot { float tyaw, tpit, ryaw, rpit; };
struct CalRun { std::string when; std::vector<CalDot> dots; };
static std::vector<CalRun> g_calRuns;
static const size_t CAL_KEEP = 8;
struct GazeFit { bool on = false; double cy[6] = {}, cp[6] = {}; float y0 = 0, y1 = 0, p0 = 0, p1 = 0; int runs = 0, used = 0, dropped = 0; float before = 0, after = 0; };
static GazeFit g_fit;

static void loadEyeCal() {
    g_calRuns.clear();
    picojson::value v;
    if (!readJsonFile(g_data + L"\\eyecal.json", v, "eyecal.json")) { logf("no eyecal.json yet: eye gaze uncorrected"); return; }
    if (!v.is<picojson::object>()) fail("eyecal.json is not a JSON object");
    auto& o = v.get<picojson::object>();
    auto it = o.find("runs");
    if (it == o.end() || !it->second.is<picojson::array>()) fail("eyecal.json has no runs array");
    for (auto& rv : it->second.get<picojson::array>()) {
        if (!rv.is<picojson::object>()) fail("eyecal.json: a run is not an object");
        auto& ro = rv.get<picojson::object>(); CalRun r;
        auto w = ro.find("when"); if (w != ro.end() && w->second.is<std::string>()) r.when = w->second.get<std::string>();
        auto d = ro.find("dots");
        if (d == ro.end() || !d->second.is<picojson::array>()) fail("eyecal.json: a run has no dots");
        for (auto& dv : d->second.get<picojson::array>()) {
            if (!dv.is<picojson::array>() || dv.get<picojson::array>().size() != 4) fail("eyecal.json: a dot is not [dot yaw, dot pitch, gaze yaw, gaze pitch]");
            auto& q = dv.get<picojson::array>();
            for (auto& x : q) if (!x.is<double>()) fail("eyecal.json: a dot holds a non-number");
            r.dots.push_back({ (float)q[0].get<double>(), (float)q[1].get<double>(), (float)q[2].get<double>(), (float)q[3].get<double>() });
        }
        g_calRuns.push_back(r);
    }
}
static void saveEyeCal() {
    picojson::array runs;
    for (auto& r : g_calRuns) {
        picojson::object ro; picojson::array dots;
        for (auto& d : r.dots) {
            picojson::array q;
            for (float x : { d.tyaw, d.tpit, d.ryaw, d.rpit }) q.push_back(picojson::value(std::round(x * 1000.0) / 1000.0));
            dots.push_back(picojson::value(q));
        }
        ro["when"] = picojson::value(r.when); ro["dots"] = picojson::value(dots);
        runs.push_back(picojson::value(ro));
    }
    picojson::object o; o["runs"] = picojson::value(runs);
    writeJsonFile(g_data + L"\\eyecal.json", picojson::value(o), "eyecal.json");
}
static void gazeFeat(double y, double p, double f[6]) { f[0] = 1; f[1] = y; f[2] = p; f[3] = y * y; f[4] = y * p; f[5] = p * p; }
// least squares over the first k features; false when the dots do not pin the k terms down
static bool gazeSolve(const std::vector<CalDot>& ds, const std::vector<bool>& keep, int k, bool pitch, double c[6]) {
    double A[6][7] = {};
    for (size_t i = 0; i < ds.size(); i++) {
        if (!keep[i]) continue;
        double f[6]; gazeFeat(ds[i].ryaw, ds[i].rpit, f);
        double t = pitch ? ds[i].tpit : ds[i].tyaw;
        for (int r = 0; r < k; r++) { for (int q = 0; q < k; q++) A[r][q] += f[r] * f[q]; A[r][k] += f[r] * t; }
    }
    for (int col = 0; col < k; col++) {
        int piv = col;
        for (int r = col + 1; r < k; r++) if (std::fabs(A[r][col]) > std::fabs(A[piv][col])) piv = r;
        if (std::fabs(A[piv][col]) < 1e-9) return false;
        for (int q = 0; q <= k; q++) std::swap(A[col][q], A[piv][q]);
        for (int r = 0; r < k; r++) if (r != col) { double m = A[r][col] / A[col][col]; for (int q = col; q <= k; q++) A[r][q] -= m * A[col][q]; }
    }
    for (int i = 0; i < 6; i++) c[i] = i < k ? A[i][k] / A[i][i] : 0.0;
    return true;
}
static void gazePoly(const GazeFit& g, double y, double p, double& ty, double& tp) {
    double f[6]; gazeFeat(y, p, f); ty = tp = 0;
    for (int i = 0; i < 6; i++) { ty += g.cy[i] * f[i]; tp += g.cp[i] * f[i]; }
}
static void fitGaze() {
    g_fit = GazeFit{};
    std::vector<CalDot> ds;
    for (auto& r : g_calRuns) ds.insert(ds.end(), r.dots.begin(), r.dots.end());
    if (ds.empty()) return;
    GazeFit g; g.runs = (int)g_calRuns.size();
    int k = g.runs >= 2 ? 6 : 3;
    std::vector<bool> keep(ds.size(), true);
    std::vector<float> res(ds.size());
    for (int pass = 0; pass < 5; pass++) {
        if (!gazeSolve(ds, keep, k, false, g.cy) || !gazeSolve(ds, keep, k, true, g.cp)) { logf("eye correction: the dots do not fit (too few or all in one line), gaze uncorrected"); return; }
        std::vector<float> kr;
        for (size_t i = 0; i < ds.size(); i++) {
            double ty, tp; gazePoly(g, ds[i].ryaw, ds[i].rpit, ty, tp);
            res[i] = (float)std::hypot(ty - ds[i].tyaw, tp - ds[i].tpit);
            if (keep[i]) kr.push_back(res[i]);
        }
        std::nth_element(kr.begin(), kr.begin() + kr.size() / 2, kr.end());
        float thr = std::max(2.5f * kr[kr.size() / 2], 0.75f);  // a miss: well beyond the usual scatter
        bool changed = false;
        for (size_t i = 0; i < ds.size(); i++) { bool kk = res[i] < thr; if (kk != keep[i]) { keep[i] = kk; changed = true; } }
        if (!changed) break;
    }
    g.y0 = g.p0 = 1e9f; g.y1 = g.p1 = -1e9f;
    for (size_t i = 0; i < ds.size(); i++) {
        if (!keep[i]) { g.dropped++; continue; }
        g.used++;
        g.y0 = std::min(g.y0, ds[i].ryaw); g.y1 = std::max(g.y1, ds[i].ryaw); g.p0 = std::min(g.p0, ds[i].rpit); g.p1 = std::max(g.p1, ds[i].rpit);
        g.before += (float)std::hypot(ds[i].ryaw - ds[i].tyaw, ds[i].rpit - ds[i].tpit); g.after += res[i];
    }
    g.before /= g.used; g.after /= g.used;
    // the slope at the middle of the view must be a sane stretch, else the runs disagree with each other
    if (!(g.cy[1] > 0.6 && g.cy[1] < 1.6 && g.cp[2] > 0.6 && g.cp[2] < 1.6)) {
        logf("eye correction rejected: slopes %.2f / %.2f are no eye error; gaze uncorrected (delete eyecal.json and calibrate again)", g.cy[1], g.cp[2]);
        return;
    }
    g.on = true; g_fit = g;
    double ty, tp; gazePoly(g, 0, 0, ty, tp);
    logf("eye correction from %d runs (%d dots, %d dropped as misses, %s): mean error %.2f -> %.2f deg; straight ahead it moves the gaze %+.2f deg up, %+.2f deg right",
         g.runs, g.used, g.dropped, k == 6 ? "quadratic" : "linear", g.before, g.after, tp, ty);
}
// the calibration's correction, within the calibrated angles (a little beyond them it holds the edge's correction)
static V3 gazeCorrect(V3 d) {
    if (!g_fit.on) return d;
    float y, p; gazeAngles(d, y, p); y /= DEG; p /= DEG;
    float yc = clampf(y, g_fit.y0 - 3, g_fit.y1 + 3), pc = clampf(p, g_fit.p0 - 3, g_fit.p1 + 3);
    double ty, tp; gazePoly(g_fit, yc, pc, ty, tp);
    return angleDir((float)(y + ty - yc) * DEG, (float)(p + tp - pc) * DEG);
}

// ---------------------------------------------------------------- restore.json: the user's own SteamVR values
// Every SteamVR setting SC Overlay changes is recorded here, the first time, with the user's value from before (null:
// the key was not set at all), so --restore can put each one back. steamlink_port_ours is the Steam Link OSC port SC
// Overlay itself set last; any other value found there at a start is the user's.
static picojson::object g_restore;
static void loadRestore() {
    picojson::value v;
    if (!readJsonFile(g_data + L"\\restore.json", v, "restore.json")) return;
    if (!v.is<picojson::object>()) fail("restore.json is not a JSON object");
    g_restore = v.get<picojson::object>();
}
static void saveRestore() { writeJsonFile(g_data + L"\\restore.json", picojson::value(g_restore), "restore.json"); }
static bool restoreHas(const char* k) { return g_restore.count(k) != 0; }
static int restoreInt(const char* k) { auto it = g_restore.find(k); return (it != g_restore.end() && it->second.is<double>()) ? (int)it->second.get<double>() : 0; }

// the settings SC Overlay changes: restore.json key, SteamVR section and key, an integer (else a bool)
struct Owned { const char* rkey; const char* sec; const char* key; bool isInt; };
static const Owned OWNED[] = {
    { "steamlink_port_user", "driver_vrlink", "OSCOutPort", true },
    { "steamlink_use_osc_user", "driver_vrlink", "useOSC", false },
    { "steamlink_share_eye_user", "driver_vrlink", "shareEyeTrackingData", false },
    { "global_priority_user", "steamvr", "globalActionSetPriority", false },
};

// turns a SteamVR bool on, keeping the user's value in restore.json first; true when it was off
static bool ensureBool(const char* sec, const char* key, const char* rkey) {
    vr::EVRSettingsError se = vr::VRSettingsError_None;
    bool cur = vr::VRSettings()->GetBool(sec, key, &se);
    bool set = se == vr::VRSettingsError_None;
    if (set && cur) return false;
    if (!restoreHas(rkey)) { g_restore[rkey] = set ? picojson::value(cur) : picojson::value(); saveRestore(); }
    vr::VRSettings()->SetBool(sec, key, true, &se);
    if (se != vr::VRSettingsError_None) fail("cannot turn on %s/%s: %s", sec, key, vr::VRSettings()->GetSettingsErrorNameFromEnum(se));
    logf("%s/%s turned on (it was %s)", sec, key, set ? "off" : "unset");
    return true;
}

static const int SL_DEFAULT_PORT = 9000;  // where Steam Link sends OSC while OSCOutPort is unset: VRChat's own port
static std::atomic<SOCKET> g_oscIn{ INVALID_SOCKET };  // swapped when the port changes in the settings
static SOCKET g_oscOut = INVALID_SOCKET;
static std::atomic<int> g_oscListen{ 0 }, g_oscForward{ 0 };
// Steam Link's eye data: the port the user had stays theirs (every packet is forwarded there), SC Overlay listens on a
// free port of its own and points Steam Link at it
static void oscSetup() {
    WSADATA w; if (WSAStartup(MAKEWORD(2, 2), &w) != 0) fail("WSAStartup failed");
    g_oscOut = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (g_oscOut == INVALID_SOCKET) fail("cannot open a UDP socket (%d)", WSAGetLastError());

    vr::EVRSettingsError se = vr::VRSettingsError_None;
    int32_t cur = vr::VRSettings()->GetInt32("driver_vrlink", "OSCOutPort", &se);
    bool curSet = se == vr::VRSettingsError_None;
    int ours = restoreInt("steamlink_port_ours");
    if (!restoreHas("steamlink_port_user") || !curSet || cur != ours) {
        // a value SC Overlay did not write: the user's own (first start, or they changed it in Steam Link since)
        picojson::value uv = curSet ? picojson::value((int64_t)cur) : picojson::value();
        if (!restoreHas("steamlink_port_user") || g_restore["steamlink_port_user"].serialize() != uv.serialize()) {
            g_restore["steamlink_port_user"] = uv; saveRestore();
            if (curSet) logf("Steam Link OSC port of the user: %d", (int)cur); else logf("Steam Link OSC port of the user: unset (Steam Link sends to %d)", SL_DEFAULT_PORT);
        }
    }
    int user = restoreInt("steamlink_port_user");
    g_oscForward = user > 0 ? user : SL_DEFAULT_PORT;

    int start = ours > 0 ? ours : 9025;
    for (int port = start; port < start + 200 && !g_oscListen; port++) {
        if (port == g_oscForward || port == 9000 || port == 9001 || port == 9016) continue;  // the user's, VRChat's, vrserver's
        SOCKET sk = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
        if (sk == INVALID_SOCKET) fail("cannot open a UDP socket (%d)", WSAGetLastError());
        BOOL excl = TRUE; setsockopt(sk, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, (const char*)&excl, sizeof excl);
        sockaddr_in a{}; a.sin_family = AF_INET; a.sin_port = htons((u_short)port);
        inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);
        if (bind(sk, (sockaddr*)&a, sizeof a) == 0) { g_oscIn = sk; g_oscListen = port; }
        else { logf("UDP port %d is taken (error %d), trying the next", port, WSAGetLastError()); closesocket(sk); }
    }
    if (!g_oscListen) fail("no free UDP port for Steam Link's eye data between %d and %d", start, start + 199);
    DWORD to = 300; setsockopt(g_oscIn, SOL_SOCKET, SO_RCVTIMEO, (const char*)&to, sizeof to);

    if (!curSet || cur != g_oscListen) {
        vr::VRSettings()->SetInt32("driver_vrlink", "OSCOutPort", g_oscListen, &se);
        if (se != vr::VRSettingsError_None) fail("cannot set Steam Link OSCOutPort: %s", vr::VRSettings()->GetSettingsErrorNameFromEnum(se));
        logf("Steam Link OSCOutPort %s -> %d", curSet ? std::to_string(cur).c_str() : "unset", g_oscListen.load());
    }
    if (ours != g_oscListen) { g_restore["steamlink_port_ours"] = picojson::value((int64_t)g_oscListen); saveRestore(); }
    logf("eye data: listening on 127.0.0.1:%d, forwarding to 127.0.0.1:%d (the user's Steam Link port)", g_oscListen.load(), g_oscForward.load());
}
// the settings panel's ports, applied at once: SC Overlay's own port (Steam Link follows it live) ...
static bool oscListenOn(int port) {
    if (port < 1024 || port > 65535 || port == g_oscForward || port == 9016) return false;
    SOCKET sk = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sk == INVALID_SOCKET) fail("cannot open a UDP socket (%d)", WSAGetLastError());
    BOOL excl = TRUE; setsockopt(sk, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, (const char*)&excl, sizeof excl);
    sockaddr_in a{}; a.sin_family = AF_INET; a.sin_port = htons((u_short)port);
    inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);
    if (bind(sk, (sockaddr*)&a, sizeof a) != 0) { logf("UDP port %d is taken (error %d)", port, WSAGetLastError()); closesocket(sk); return false; }
    DWORD to = 300; setsockopt(sk, SOL_SOCKET, SO_RCVTIMEO, (const char*)&to, sizeof to);
    closesocket(g_oscIn.exchange(sk));
    vr::EVRSettingsError se = vr::VRSettingsError_None;
    vr::VRSettings()->SetInt32("driver_vrlink", "OSCOutPort", port, &se);
    if (se != vr::VRSettingsError_None) fail("cannot set Steam Link OSCOutPort: %s", vr::VRSettings()->GetSettingsErrorNameFromEnum(se));
    g_oscListen = port; g_restore["steamlink_port_ours"] = picojson::value((int64_t)port); saveRestore();
    logf("eye data now on port %d (settings panel)", port);
    return true;
}
// ... and the user's port the packets are forwarded to (it is also what --restore gives back to Steam Link)
static bool oscForwardTo(int port) {
    if (port < 1 || port > 65535 || port == g_oscListen) return false;
    g_oscForward = port; g_restore["steamlink_port_user"] = picojson::value((int64_t)port); saveRestore();
    logf("forwarding to port %d (settings panel)", port);
    return true;
}

static bool processRunning(const wchar_t* exe) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) fail("cannot list processes (%lu)", GetLastError());
    PROCESSENTRY32W pe{}; pe.dwSize = sizeof pe; bool found = false;
    for (BOOL ok = Process32FirstW(snap, &pe); ok && !found; ok = Process32NextW(snap, &pe)) found = _wcsicmp(pe.szExeFile, exe) == 0;
    CloseHandle(snap);
    return found;
}
static std::wstring knownFolder(REFKNOWNFOLDERID id, const char* what) {
    PWSTR p = nullptr;
    if (FAILED(SHGetKnownFolderPath(id, KF_FLAG_CREATE, nullptr, &p))) fail("cannot find the %s folder", what);
    std::wstring r(p); CoTaskMemFree(p);
    return r;
}
// SteamVR's config folder (steamvr.vrsettings, appconfig.json, vrappconfig\) as SteamVR itself finds it: the "config"
// entry of %LOCALAPPDATA%\openvr\openvrpaths.vrpath, which Steam writes wherever Steam is installed
static std::wstring steamvrConfigDir() {
    std::wstring vp = knownFolder(FOLDERID_LocalAppData, "local AppData") + L"\\openvr\\openvrpaths.vrpath";
    picojson::value v;
    if (!readJsonFile(vp, v, "openvrpaths.vrpath")) fail("SteamVR is not installed: no %s", utf8(vp).c_str());
    if (v.is<picojson::object>()) {
        auto& o = v.get<picojson::object>(); auto it = o.find("config");
        if (it != o.end() && it->second.is<picojson::array>() && !it->second.get<picojson::array>().empty() && it->second.get<picojson::array>()[0].is<std::string>())
            return wide(it->second.get<picojson::array>()[0].get<std::string>());
    }
    fail("openvrpaths.vrpath names no SteamVR config folder");
}
// --restore: every recorded user value goes back and SC Overlay leaves SteamVR's app list (the uninstaller's step)
static void restoreAll() {
    loadRestore();
    std::string manifest = utf8(g_root + L"\\scoverlay.vrmanifest");
    if (processRunning(L"vrserver.exe")) {
        vr::EVRInitError ie = vr::VRInitError_None;
        vr::VR_Init(&ie, vr::VRApplication_Utility);
        if (ie != vr::VRInitError_None) fail("SteamVR runs but is not reachable: %s", vr::VR_GetVRInitErrorAsEnglishDescription(ie));
        g_vrUp = true;
        for (auto& w : OWNED) {
            if (!restoreHas(w.rkey)) continue;
            const picojson::value& v = g_restore[w.rkey];
            vr::EVRSettingsError se = vr::VRSettingsError_None;
            if (v.is<picojson::null>()) vr::VRSettings()->RemoveKeyInSection(w.sec, w.key, &se);
            else if (w.isInt) vr::VRSettings()->SetInt32(w.sec, w.key, (int32_t)v.get<double>(), &se);
            else vr::VRSettings()->SetBool(w.sec, w.key, v.get<bool>(), &se);
            if (se != vr::VRSettingsError_None) fail("cannot put back %s/%s: %s", w.sec, w.key, vr::VRSettings()->GetSettingsErrorNameFromEnum(se));
            logf("restored %s/%s to %s", w.sec, w.key, v.serialize().c_str());
        }
        if (vr::VRApplications()->IsApplicationInstalled(APP_KEY)) {
            vr::VRApplications()->SetApplicationAutoLaunch(APP_KEY, false);
            auto ae = vr::VRApplications()->RemoveApplicationManifest(manifest.c_str());
            if (ae != vr::VRApplicationError_None) fail("RemoveApplicationManifest: %s", vr::VRApplications()->GetApplicationsErrorNameFromEnum(ae));
            logf("unregistered from SteamVR");
        }
        vr::VR_Shutdown(); g_vrUp = false;
    } else {
        // SteamVR is closed: its own files are edited (it reads them at its next start)
        std::wstring dir = steamvrConfigDir();
        picojson::value sv;
        if (readJsonFile(dir + L"\\steamvr.vrsettings", sv, "steamvr.vrsettings")) {
            if (!sv.is<picojson::object>()) fail("steamvr.vrsettings is not a JSON object");
            auto& so = sv.get<picojson::object>();
            for (auto& w : OWNED) {
                if (!restoreHas(w.rkey)) continue;
                const picojson::value& v = g_restore[w.rkey];
                if (!so[w.sec].is<picojson::object>()) so[w.sec] = picojson::value(picojson::object());
                auto& sec = so[w.sec].get<picojson::object>();
                if (v.is<picojson::null>()) sec.erase(w.key); else sec[w.key] = v;
                logf("restored %s/%s to %s", w.sec, w.key, v.serialize().c_str());
            }
            writeJsonFile(dir + L"\\steamvr.vrsettings", sv, "steamvr.vrsettings");
        }
        picojson::value ac;
        if (readJsonFile(dir + L"\\appconfig.json", ac, "appconfig.json") && ac.is<picojson::object>()) {
            auto& ao = ac.get<picojson::object>(); auto it = ao.find("manifest_paths");
            if (it != ao.end() && it->second.is<picojson::array>()) {
                auto& arr = it->second.get<picojson::array>(); size_t n = arr.size();
                arr.erase(std::remove_if(arr.begin(), arr.end(), [&](const picojson::value& m) {
                    return m.is<std::string>() && _wcsicmp(wide(m.get<std::string>()).c_str(), wide(manifest).c_str()) == 0; }), arr.end());
                if (arr.size() != n) { writeJsonFile(dir + L"\\appconfig.json", ac, "appconfig.json"); logf("unregistered from SteamVR"); }
            }
        }
        std::wstring vac = dir + L"\\vrappconfig\\" + wide(APP_KEY) + L".vrappconfig";
        if (!DeleteFileW(vac.c_str()) && GetLastError() != ERROR_FILE_NOT_FOUND) fail("cannot delete %s (%lu)", utf8(vac).c_str(), GetLastError());
    }
    if (!DeleteFileW((g_data + L"\\restore.json").c_str()) && GetLastError() != ERROR_FILE_NOT_FOUND) fail("cannot delete restore.json (%lu)", GetLastError());
    g_restore.clear();
    logf("SteamVR is back as it was before SC Overlay");
}
// --register (and the installer's step): SC Overlay joins SteamVR's app list with auto-launch on, so SteamVR starts it.
// With SteamVR running through its API; closed, by writing SteamVR's own files, which it reads at its next start.
static void registerApp() {
    std::string manifest = utf8(g_root + L"\\scoverlay.vrmanifest");
    if (GetFileAttributesW(wide(manifest).c_str()) == INVALID_FILE_ATTRIBUTES) fail("scoverlay.vrmanifest is missing beside the program");
    if (processRunning(L"vrserver.exe")) {
        vr::EVRInitError ie = vr::VRInitError_None;
        vr::VR_Init(&ie, vr::VRApplication_Utility);
        if (ie != vr::VRInitError_None) fail("SteamVR runs but is not reachable: %s", vr::VR_GetVRInitErrorAsEnglishDescription(ie));
        g_vrUp = true;
        auto ae = vr::VRApplications()->AddApplicationManifest(manifest.c_str(), false);
        if (ae != vr::VRApplicationError_None) fail("AddApplicationManifest: %s", vr::VRApplications()->GetApplicationsErrorNameFromEnum(ae));
        ae = vr::VRApplications()->SetApplicationAutoLaunch(APP_KEY, true);
        if (ae != vr::VRApplicationError_None) fail("SetApplicationAutoLaunch: %s", vr::VRApplications()->GetApplicationsErrorNameFromEnum(ae));
        vr::VR_Shutdown(); g_vrUp = false;
        logf("registered with the running SteamVR, auto-launch on");
        return;
    }
    std::wstring dir = steamvrConfigDir();
    picojson::value ac;
    if (!readJsonFile(dir + L"\\appconfig.json", ac, "appconfig.json")) ac = picojson::value(picojson::object());
    if (!ac.is<picojson::object>()) fail("appconfig.json is not a JSON object");
    auto& ao = ac.get<picojson::object>();
    if (!ao["manifest_paths"].is<picojson::array>()) ao["manifest_paths"] = picojson::value(picojson::array());
    auto& arr = ao["manifest_paths"].get<picojson::array>();
    bool has = false;
    for (auto& m : arr) has |= m.is<std::string>() && _wcsicmp(wide(m.get<std::string>()).c_str(), wide(manifest).c_str()) == 0;
    if (!has) { arr.push_back(picojson::value(manifest)); writeJsonFile(dir + L"\\appconfig.json", ac, "appconfig.json"); }
    std::wstring vdir = dir + L"\\vrappconfig";
    if (!CreateDirectoryW(vdir.c_str(), nullptr) && GetLastError() != ERROR_ALREADY_EXISTS) fail("cannot create SteamVR's vrappconfig folder (%lu)", GetLastError());
    picojson::object va; va["autolaunch"] = picojson::value(true); va["last_launch_time"] = picojson::value(std::string("0"));
    writeJsonFile(vdir + L"\\" + wide(APP_KEY) + L".vrappconfig", picojson::value(va), "the vrappconfig file");
    logf("registered in SteamVR's files (SteamVR closed), auto-launch on");
}
// Velopack runs the program with --veloapp-install / --veloapp-uninstall; these run inside VelopackApp::Run and the
// process exits after them (30 s at most). Removing SC Overlay in Windows' Apps runs the uninstall one.
static void onInstalled(void*, const char* ver) { logf("installed %s", ver); registerApp(); }
static void onUninstalling(void*, const char* ver) { logf("uninstalling %s", ver); restoreAll(); }

static std::atomic<uint64_t> g_fwdCount{ 0 };       // packets forwarded to the user's port
static std::atomic<double> g_fwdRefusedT{ -10.0 };   // the last "port unreachable": nothing listens on the user's port
static void oscThread() {
    u_long nb = 1; ioctlsocket(g_oscOut, FIONBIO, &nb);  // read only to collect "port unreachable" answers, never waits
    std::vector<uint8_t> buf(65536); char probe[16];
    while (g_run) {
        int n = recv(g_oscIn.load(), (char*)buf.data(), (int)buf.size(), 0);
        if (n <= 0) continue;  // timeout (lets the loop see g_run), or the socket was just swapped for a new port
        sockaddr_in fwd{}; fwd.sin_family = AF_INET; fwd.sin_port = htons((u_short)g_oscForward.load());
        inet_pton(AF_INET, "127.0.0.1", &fwd.sin_addr);
        sendto(g_oscOut, (const char*)buf.data(), n, 0, (sockaddr*)&fwd, sizeof fwd);
        g_fwdCount++;
        // Windows answers a datagram to a port nobody listens on with "port unreachable", reported on the next read
        if (recv(g_oscOut, probe, sizeof probe, 0) == SOCKET_ERROR && WSAGetLastError() == WSAECONNRESET) g_fwdRefusedT = nowS();
        oscParse(buf.data(), (size_t)n, 0);
    }
}

// ---------------------------------------------------------------- D3D
static ID3D11Device* g_dev = nullptr;
static ID3D11DeviceContext* g_ctx = nullptr;
static IDXGIAdapter1* g_adapter = nullptr;
static ID3D11VertexShader* g_vs = nullptr;
static ID3D11PixelShader* g_ps = nullptr;
static ID3D11BlendState* g_alphaOnly = nullptr;
static LUID g_adapterLuid{};  // SteamVR's GPU

static void d3dInit() {
    int32_t ai = 0; vr::VRSystem()->GetDXGIOutputInfo(&ai);
    IDXGIFactory1* fac = nullptr; HR(CreateDXGIFactory1(IID_PPV_ARGS(&fac)));
    HR(fac->EnumAdapters1((UINT)ai, &g_adapter)); fac->Release();
    DXGI_ADAPTER_DESC1 ad; g_adapter->GetDesc1(&ad);
    logf("GPU: %s", utf8(ad.Description).c_str());
    g_adapterLuid = ad.AdapterLuid;
    D3D_FEATURE_LEVEL fl[] = { D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0 };
    HR(D3D11CreateDevice(g_adapter, D3D_DRIVER_TYPE_UNKNOWN, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, fl, 2, D3D11_SDK_VERSION, &g_dev, nullptr, &g_ctx));
    const char* vs = "float4 main(uint i:SV_VertexID):SV_Position{float2 t=float2((i<<1)&2,i&2);return float4(t*float2(2,-2)+float2(-1,1),0,1);}";
    const char* ps = "float4 main():SV_Target{return float4(0,0,0,1);}";
    ID3DBlob *b = nullptr, *e = nullptr;
    if (FAILED(D3DCompile(vs, strlen(vs), "vs", nullptr, nullptr, "main", "vs_5_0", 0, 0, &b, &e))) fail("vertex shader: %s", e ? (char*)e->GetBufferPointer() : "?");
    HR(g_dev->CreateVertexShader(b->GetBufferPointer(), b->GetBufferSize(), nullptr, &g_vs)); b->Release();
    if (FAILED(D3DCompile(ps, strlen(ps), "ps", nullptr, nullptr, "main", "ps_5_0", 0, 0, &b, &e))) fail("pixel shader: %s", e ? (char*)e->GetBufferPointer() : "?");
    HR(g_dev->CreatePixelShader(b->GetBufferPointer(), b->GetBufferSize(), nullptr, &g_ps)); b->Release();
    D3D11_BLEND_DESC bd{}; bd.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALPHA;
    HR(g_dev->CreateBlendState(&bd, &g_alphaOnly));
}

static ID3D11Texture2D* makeSharedTex(int w, int h) {
    D3D11_TEXTURE2D_DESC td{};
    td.Width = w; td.Height = h; td.MipLevels = 1; td.ArraySize = 1; td.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    td.SampleDesc.Count = 1; td.Usage = D3D11_USAGE_DEFAULT;
    td.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET; td.MiscFlags = D3D11_RESOURCE_MISC_SHARED;
    ID3D11Texture2D* t = nullptr; HR(g_dev->CreateTexture2D(&td, nullptr, &t));
    return t;
}

static void setTex(vr::VROverlayHandle_t h, ID3D11Texture2D* t) {
    vr::Texture_t vt{ (void*)t, vr::TextureType_DirectX, vr::ColorSpace_Gamma };
    auto e = vr::VROverlay()->SetOverlayTexture(h, &vt);
    if (e != vr::VROverlayError_None) fail("SetOverlayTexture: %s", vr::VROverlay()->GetOverlayErrorNameFromEnum(e));
}

// ---------------------------------------------------------------- monitors and desktop capture
// Every monitor on the desktop, left to right as they stand: its GDI name (\\.\DISPLAY1), the monitor's own name and a
// stable id (its device path, from the display configuration), where it sits, and the DXGI adapter and output showing it.
struct Monitor { std::wstring gdi, name, id; RECT rc{}; bool primary = false; UINT adapter = 0, output = 0; bool own = false; };
static std::vector<Monitor> listMonitors() {
    std::vector<Monitor> v;
    IDXGIFactory1* fac = nullptr; HR(CreateDXGIFactory1(IID_PPV_ARGS(&fac)));
    IDXGIAdapter1* ad = nullptr;
    for (UINT a = 0; fac->EnumAdapters1(a, &ad) != DXGI_ERROR_NOT_FOUND; a++) {
        DXGI_ADAPTER_DESC1 d; ad->GetDesc1(&d);
        bool own = d.AdapterLuid.LowPart == g_adapterLuid.LowPart && d.AdapterLuid.HighPart == g_adapterLuid.HighPart;
        IDXGIOutput* o = nullptr;
        for (UINT i = 0; ad->EnumOutputs(i, &o) != DXGI_ERROR_NOT_FOUND; i++) {
            DXGI_OUTPUT_DESC od; o->GetDesc(&od); o->Release();
            if (!od.AttachedToDesktop) continue;
            Monitor m; m.gdi = od.DeviceName; m.rc = od.DesktopCoordinates; m.adapter = a; m.output = i; m.own = own;
            MONITORINFOEXW mi{}; mi.cbSize = sizeof mi;
            if (GetMonitorInfoW(od.Monitor, &mi)) m.primary = (mi.dwFlags & MONITORINFOF_PRIMARY) != 0;
            v.push_back(m);
        }
        ad->Release();
    }
    fac->Release();
    // the monitors' own names and ids, from the display configuration (source GDI name -> target monitor)
    UINT32 np = 0, nm = 0;
    if (GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &np, &nm) == ERROR_SUCCESS) {
        std::vector<DISPLAYCONFIG_PATH_INFO> paths(np); std::vector<DISPLAYCONFIG_MODE_INFO> modes(nm);
        if (QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &np, paths.data(), &nm, modes.data(), nullptr) == ERROR_SUCCESS) {
            for (UINT32 i = 0; i < np; i++) {
                DISPLAYCONFIG_SOURCE_DEVICE_NAME sn{}; sn.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME; sn.header.size = sizeof sn;
                sn.header.adapterId = paths[i].sourceInfo.adapterId; sn.header.id = paths[i].sourceInfo.id;
                DISPLAYCONFIG_TARGET_DEVICE_NAME tn{}; tn.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_TARGET_NAME; tn.header.size = sizeof tn;
                tn.header.adapterId = paths[i].targetInfo.adapterId; tn.header.id = paths[i].targetInfo.id;
                if (DisplayConfigGetDeviceInfo(&sn.header) != ERROR_SUCCESS || DisplayConfigGetDeviceInfo(&tn.header) != ERROR_SUCCESS) continue;
                for (auto& m : v) if (m.gdi == sn.viewGdiDeviceName && m.id.empty()) { m.name = tn.monitorFriendlyDeviceName; m.id = tn.monitorDevicePath; }
            }
        }
    }
    for (auto& m : v) {
        if (m.id.empty()) m.id = m.gdi;  // no display configuration entry (a virtual display): the GDI name it has now
        if (m.name.empty()) m.name = m.gdi.substr(m.gdi.find_last_of(L'\\') + 1);
    }
    std::sort(v.begin(), v.end(), [](const Monitor& a, const Monitor& b) { return a.rc.left != b.rc.left ? a.rc.left < b.rc.left : a.rc.top < b.rc.top; });
    return v;
}
// the chosen monitor (settings.json monitor_id), or the main one while the chosen one is not connected
static int pickMonitor(const std::vector<Monitor>& v) {
    for (int i = 0; i < (int)v.size(); i++) if (v[i].id == g_cfg.monitorId) return i;
    for (int i = 0; i < (int)v.size(); i++) if (v[i].primary) return i;
    return v.empty() ? -1 : 0;
}

struct Capture {
    IDXGIOutputDuplication* dup = nullptr;
    DXGI_OUTPUT_DESC desc{};
    ID3D11Texture2D* tex = nullptr; ID3D11RenderTargetView* rtv = nullptr;
    int w = 0, h = 0;
    // a monitor on another GPU: duplicated by a device of that GPU, its frames carried over through system memory
    bool own = true; int fAdapter = -1; ID3D11Device* fdev = nullptr; ID3D11DeviceContext* fctx = nullptr;
    ID3D11Texture2D* stage = nullptr; int sw = 0, sh = 0;
    std::wstring gdi;  // the monitor shown now
    double nextTry = 0; bool failing = false; std::string status = "starting";
} g_cap;
static std::vector<Monitor> g_mons;  // the monitors as last listed
static int g_monShown = -1;          // which of them is shown
static bool g_menuStale = false;     // the monitors or the capture changed: the settings panel redraws

static void capStop() { if (g_cap.dup) { g_cap.dup->Release(); g_cap.dup = nullptr; } }
static void capForeignRelease() {
    if (g_cap.stage) { g_cap.stage->Release(); g_cap.stage = nullptr; }
    if (g_cap.fctx) { g_cap.fctx->Release(); g_cap.fctx = nullptr; }
    if (g_cap.fdev) { g_cap.fdev->Release(); g_cap.fdev = nullptr; }
    g_cap.fAdapter = -1; g_cap.sw = g_cap.sh = 0;
}
static bool capStart() {
    capStop();
    g_mons = listMonitors(); g_menuStale = true;
    int want = pickMonitor(g_mons); g_monShown = want;
    if (want < 0) { g_cap.status = "NO MONITOR"; return false; }
    const Monitor& m = g_mons[want];
    IDXGIFactory1* fac = nullptr; HR(CreateDXGIFactory1(IID_PPV_ARGS(&fac)));
    IDXGIAdapter1* ad = nullptr; IDXGIOutput* pick = nullptr;
    if (SUCCEEDED(fac->EnumAdapters1(m.adapter, &ad))) ad->EnumOutputs(m.output, &pick);
    fac->Release();
    if (!pick) { if (ad) ad->Release(); g_cap.status = "NO MONITOR"; return false; }
    ID3D11Device* dev = g_dev;
    if (!m.own) {
        if (g_cap.fAdapter != (int)m.adapter) {
            capForeignRelease();
            D3D_FEATURE_LEVEL fl[] = { D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0 };
            HRESULT hr = D3D11CreateDevice(ad, D3D_DRIVER_TYPE_UNKNOWN, nullptr, 0, fl, 2, D3D11_SDK_VERSION, &g_cap.fdev, nullptr, &g_cap.fctx);
            if (FAILED(hr)) {
                if (!g_cap.failing) logf("cannot open the GPU of %s (0x%08lx), retrying every second", utf8(m.name).c_str(), (unsigned long)hr);
                g_cap.failing = true; pick->Release(); ad->Release(); g_cap.status = "NO CAPTURE"; return false;
            }
            g_cap.fAdapter = (int)m.adapter;
        }
        dev = g_cap.fdev;
    }
    ad->Release();
    pick->GetDesc(&g_cap.desc);
    HRESULT hr = E_FAIL;
    IDXGIOutput5* o5 = nullptr;
    if (SUCCEEDED(pick->QueryInterface(IID_PPV_ARGS(&o5)))) {
        DXGI_FORMAT f[] = { DXGI_FORMAT_B8G8R8A8_UNORM };
        hr = o5->DuplicateOutput1(dev, 0, 1, f, &g_cap.dup); o5->Release();
    } else {
        IDXGIOutput1* o1 = nullptr;
        if (SUCCEEDED(pick->QueryInterface(IID_PPV_ARGS(&o1)))) { hr = o1->DuplicateOutput(dev, &g_cap.dup); o1->Release(); }
    }
    pick->Release();
    if (FAILED(hr)) {
        // the secure desktop (UAC, lock screen) and mode switches refuse duplication for a while: retried every second
        if (!g_cap.failing) logf("desktop duplication refused (0x%08lx), retrying every second", (unsigned long)hr);
        g_cap.failing = true; g_cap.status = "NO CAPTURE"; g_cap.dup = nullptr;
        return false;
    }
    g_cap.own = m.own; g_cap.gdi = m.gdi;
    RECT r = g_cap.desc.DesktopCoordinates;
    bool standIn = !g_cfg.monitorId.empty() && m.id != g_cfg.monitorId;
    logf("capturing %s (%s) %ldx%ld at %ld,%ld%s%s", utf8(m.name).c_str(), utf8(m.gdi).c_str(), r.right - r.left, r.bottom - r.top, r.left, r.top,
         m.own ? "" : ", on another GPU: through system memory", standIn ? "; the chosen monitor is not connected, the main one stands in" : "");
    g_cap.failing = false; g_cap.status = "";
    return true;
}
// true when a new desktop image landed in g_cap.tex
static bool capFrame() {
    if (!g_cap.dup) {
        double t = nowS();
        if (t < g_cap.nextTry) return false;
        g_cap.nextTry = t + 1.0;
        if (!capStart()) return false;
    }
    DXGI_OUTDUPL_FRAME_INFO fi{}; IDXGIResource* res = nullptr;
    HRESULT hr = g_cap.dup->AcquireNextFrame(0, &fi, &res);
    if (hr == DXGI_ERROR_WAIT_TIMEOUT) return false;
    if (FAILED(hr)) {
        logf("desktop duplication lost (0x%08lx), restarting", (unsigned long)hr);
        capStop(); g_cap.nextTry = nowS() + 0.2; return false;
    }
    bool got = false;
    if (fi.LastPresentTime.QuadPart != 0) {
        ID3D11Texture2D* src = nullptr;
        if (SUCCEEDED(res->QueryInterface(IID_PPV_ARGS(&src)))) {
            D3D11_TEXTURE2D_DESC sd; src->GetDesc(&sd);
            if ((int)sd.Width != g_cap.w || (int)sd.Height != g_cap.h || !g_cap.tex) {
                if (g_cap.rtv) g_cap.rtv->Release();
                if (g_cap.tex) g_cap.tex->Release();
                g_cap.w = sd.Width; g_cap.h = sd.Height;
                g_cap.tex = makeSharedTex(g_cap.w, g_cap.h);
                HR(g_dev->CreateRenderTargetView(g_cap.tex, nullptr, &g_cap.rtv));
                logf("desk texture %dx%d", g_cap.w, g_cap.h);
            }
            if (g_cap.own) { g_ctx->CopyResource(g_cap.tex, src); got = true; }
            else {
                if (!g_cap.stage || g_cap.sw != (int)sd.Width || g_cap.sh != (int)sd.Height) {
                    if (g_cap.stage) { g_cap.stage->Release(); g_cap.stage = nullptr; }
                    D3D11_TEXTURE2D_DESC td = sd; td.MipLevels = 1; td.ArraySize = 1; td.Usage = D3D11_USAGE_STAGING;
                    td.BindFlags = 0; td.CPUAccessFlags = D3D11_CPU_ACCESS_READ; td.MiscFlags = 0;
                    HR(g_cap.fdev->CreateTexture2D(&td, nullptr, &g_cap.stage)); g_cap.sw = sd.Width; g_cap.sh = sd.Height;
                }
                g_cap.fctx->CopyResource(g_cap.stage, src);
                D3D11_MAPPED_SUBRESOURCE mp;
                HRESULT mh = g_cap.fctx->Map(g_cap.stage, 0, D3D11_MAP_READ, 0, &mp);
                if (SUCCEEDED(mh)) {
                    g_ctx->UpdateSubresource(g_cap.tex, 0, nullptr, mp.pData, mp.RowPitch, 0);
                    g_cap.fctx->Unmap(g_cap.stage, 0); got = true;
                } else logf("reading a frame of the other GPU failed (0x%08lx)", (unsigned long)mh);
            }
            src->Release();
            if (got) {
                // force alpha to 1: duplicated frames may carry alpha 0, which would make the overlay see-through
                D3D11_VIEWPORT vp{ 0, 0, (float)g_cap.w, (float)g_cap.h, 0, 1 };
                g_ctx->OMSetRenderTargets(1, &g_cap.rtv, nullptr);
                g_ctx->OMSetBlendState(g_alphaOnly, nullptr, 0xffffffff);
                g_ctx->RSSetViewports(1, &vp);
                g_ctx->IASetInputLayout(nullptr);
                g_ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
                g_ctx->VSSetShader(g_vs, nullptr, 0);
                g_ctx->PSSetShader(g_ps, nullptr, 0);
                g_ctx->Draw(3, 0);
                g_ctx->Flush();
            }
        }
    }
    res->Release();
    g_cap.dup->ReleaseFrame();
    return got;
}

// ---------------------------------------------------------------- UI drawing (GDI+, premultiplied alpha)
// Every panel is drawn with GDI+ (anti-aliased shapes and text) into a premultiplied 32-bit DIB and handed to SteamVR
// with VROverlayFlags_IsPremultiplied. Nothing is drawn while nothing changes: a panel redraws only on a hover, a press
// or a changed value, and opening or closing is a fade of the overlay's alpha, which redraws nothing.
// The look is his dark iOS kit: panels that look frosted (a plain translucent fill, no real blur, which would cost GPU
// time every frame), raised controls in #2C2C2E / #3A3A3C, ink #F5F5F7 / #A1A1A6 / #636366, one accent amber #FF9F0A,
// green #30D158 and red #FF453A for status only.
namespace G = Gdiplus;
static G::Color rgba(int r, int g, int b, int a = 255) { return G::Color((BYTE)a, (BYTE)r, (BYTE)g, (BYTE)b); }
static const G::Color I_GLASS = rgba(28, 28, 30, 222), I_CARD = rgba(44, 44, 46, 240), I_RAISED = rgba(58, 58, 60),
    I_HOVER = rgba(72, 72, 74), I_INK = rgba(245, 245, 247), I_INK2 = rgba(161, 161, 166), I_INK3 = rgba(99, 99, 102),
    I_AMBER = rgba(255, 159, 10), I_AMBER_T = rgba(255, 159, 10, 41), I_GREEN = rgba(48, 209, 88), I_RED = rgba(255, 69, 58),
    I_HAIR = rgba(255, 255, 255, 20), I_TRACK = rgba(120, 120, 128, 82), I_SHADOW = rgba(0, 0, 0, 70);

struct Canvas {
    int w = 0, h = 0; HDC dc = nullptr; HBITMAP bmp = nullptr; uint32_t* px = nullptr; ID3D11Texture2D* tex = nullptr;
    G::Bitmap* gb = nullptr;
    void create(int W, int H) {
        w = W; h = H;
        BITMAPINFO bi{}; bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER); bi.bmiHeader.biWidth = W; bi.bmiHeader.biHeight = -H;
        bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32; bi.bmiHeader.biCompression = BI_RGB;
        dc = CreateCompatibleDC(nullptr);
        bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, (void**)&px, nullptr, 0);
        if (!dc || !bmp) fail("CreateDIBSection %dx%d failed", W, H);
        SelectObject(dc, bmp);
        gb = new G::Bitmap(W, H, W * 4, PixelFormat32bppPARGB, (BYTE*)px);
        if (gb->GetLastStatus() != G::Ok) fail("GDI+ bitmap %dx%d failed", W, H);
        tex = g_dev ? makeSharedTex(W, H) : nullptr;  // none in --preview, which runs without SteamVR
    }
    // a GDI+ surface on the pixels, cleared to transparent; the drawing lands when it is deleted
    std::unique_ptr<G::Graphics> begin() {
        std::unique_ptr<G::Graphics> g(new G::Graphics(gb));
        g->SetSmoothingMode(G::SmoothingModeAntiAlias);
        g->SetTextRenderingHint(G::TextRenderingHintAntiAliasGridFit);
        g->SetPixelOffsetMode(G::PixelOffsetModeHalf);
        g->Clear(rgba(0, 0, 0, 0));
        return g;
    }
    void upload() {
        GdiFlush();
        if (!tex) return;
        g_ctx->UpdateSubresource(tex, 0, nullptr, px, w * 4, 0);
        g_ctx->Flush();
    }
};
static void roundPath(G::GraphicsPath& p, float x, float y, float w, float h, float r) {
    r = std::min(r, std::min(w, h) / 2); float d = 2 * r;
    if (d <= 0) { p.AddRectangle(G::RectF(x, y, w, h)); return; }
    p.AddArc(x, y, d, d, 180, 90); p.AddArc(x + w - d, y, d, d, 270, 90);
    p.AddArc(x + w - d, y + h - d, d, d, 0, 90); p.AddArc(x, y + h - d, d, d, 90, 90); p.CloseFigure();
}
static void fillRound(G::Graphics& g, float x, float y, float w, float h, float r, const G::Color& c) {
    G::GraphicsPath p; roundPath(p, x, y, w, h, r); G::SolidBrush b(c); g.FillPath(&b, &p);
}
static void strokeRound(G::Graphics& g, float x, float y, float w, float h, float r, const G::Color& c, float width) {
    G::GraphicsPath p; roundPath(p, x, y, w, h, r); G::Pen pen(c, width); g.DrawPath(&pen, &p);
}
static void fillCircle(G::Graphics& g, float cx, float cy, float r, const G::Color& c) { G::SolidBrush b(c); g.FillEllipse(&b, cx - r, cy - r, 2 * r, 2 * r); }
static G::Font* uiFont(float px, bool semibold) {
    static std::vector<std::pair<std::pair<int, bool>, G::Font*>> cache;
    int key = (int)std::lround(px * 4);
    for (auto& c : cache) if (c.first.first == key && c.first.second == semibold) return c.second;
    G::Font* f = new G::Font(semibold ? L"Segoe UI Semibold" : L"Segoe UI", px, G::FontStyleRegular, G::UnitPixel);
    cache.push_back({ { key, semibold }, f });
    return f;
}
// align: 0 left, 1 centre, 2 right; always one line, vertically centred, an ellipsis when it does not fit
static void uiText(G::Graphics& g, const std::wstring& s, float x, float y, float w, float h, float px, const G::Color& c, int align = 0, bool semibold = false) {
    G::StringFormat f(G::StringFormatFlagsNoWrap);
    f.SetAlignment(align == 0 ? G::StringAlignmentNear : align == 1 ? G::StringAlignmentCenter : G::StringAlignmentFar);
    f.SetLineAlignment(G::StringAlignmentCenter); f.SetTrimming(G::StringTrimmingEllipsisCharacter);
    G::SolidBrush b(c);
    g.DrawString(s.c_str(), -1, uiFont(px, semibold), G::RectF(x, y, w, h), &f, &b);
}
static G::Pen* iconPen(const G::Color& c, float w) {
    G::Pen* p = new G::Pen(c, w); p->SetStartCap(G::LineCapRound); p->SetEndCap(G::LineCapRound); p->SetLineJoin(G::LineJoinRound);
    return p;
}

// ---------------------------------------------------------------- icons: simple line drawings in a box of size s at (x, y)
enum Icon { IC_OPACITY, IC_CURVE, IC_KEYBOARD, IC_EYE, IC_SCREEN, IC_PULSE, IC_FACE, IC_UPDATE, IC_INFO, IC_PORTS, IC_REPORT,
            IC_CHEVRON_R, IC_CHEVRON_D, IC_SHIFT, IC_BACKSPACE, IC_RETURN, IC_LEFT, IC_RIGHT, IC_UP, IC_DOWN, IC_DESKTOP,
            IC_TRIGGER, IC_GRIP, IC_STICK };
static void drawIcon(G::Graphics& g, Icon ic, float x, float y, float s, const G::Color& c, float stroke) {
    std::unique_ptr<G::Pen> p(iconPen(c, stroke));
    float u = s / 24.0f;  // drawn on a 24-unit grid
    auto P = [&](float a, float b) { return G::PointF(x + a * u, y + b * u); };
    auto line = [&](float a, float b, float c2, float d) { g.DrawLine(p.get(), P(a, b), P(c2, d)); };
    G::SolidBrush fill(c);
    switch (ic) {
    case IC_OPACITY: {
        g.DrawEllipse(p.get(), x + 4 * u, y + 4 * u, 16 * u, 16 * u);
        G::GraphicsPath h; h.AddPie(x + 4 * u, y + 4 * u, 16 * u, 16 * u, 90, 180); g.FillPath(&fill, &h); break; }
    case IC_CURVE: g.DrawArc(p.get(), x + 2 * u, y + 7 * u, 20 * u, 22 * u, 200, 140); line(5, 19, 19, 19); break;
    case IC_KEYBOARD: {
        G::GraphicsPath r; roundPath(r, x + 2 * u, y + 6 * u, 20 * u, 13 * u, 2.5f * u); g.DrawPath(p.get(), &r);
        for (int i = 0; i < 4; i++) fillCircle(g, x + (6.5f + i * 3.7f) * u, y + 10.5f * u, 1.1f * u, c);
        line(8, 15, 16, 15); break; }
    case IC_EYE: {
        G::GraphicsPath e; e.AddBezier(P(2, 12), P(7, 4), P(17, 4), P(22, 12)); e.AddBezier(P(22, 12), P(17, 20), P(7, 20), P(2, 12));
        g.DrawPath(p.get(), &e); fillCircle(g, x + 12 * u, y + 12 * u, 3.2f * u, c); break; }
    case IC_SCREEN: case IC_DESKTOP: {
        G::GraphicsPath r; roundPath(r, x + 2 * u, y + 4 * u, 20 * u, 13 * u, 2 * u); g.DrawPath(p.get(), &r);
        line(12, 17, 12, 20.5f); line(8, 20.5f, 16, 20.5f); break; }
    case IC_PULSE: { G::PointF pts[] = { P(2, 12), P(7, 12), P(9.5f, 6), P(13.5f, 18), P(16, 12), P(22, 12) }; g.DrawLines(p.get(), pts, 6); break; }
    case IC_FACE:
        g.DrawEllipse(p.get(), x + 3 * u, y + 3 * u, 18 * u, 18 * u);
        fillCircle(g, x + 9 * u, y + 10 * u, 1.3f * u, c); fillCircle(g, x + 15 * u, y + 10 * u, 1.3f * u, c);
        g.DrawArc(p.get(), x + 8 * u, y + 10 * u, 8 * u, 6 * u, 20, 140); break;
    case IC_UPDATE:
        g.DrawArc(p.get(), x + 4 * u, y + 4 * u, 16 * u, 16 * u, -60, 300);
        line(18.5f, 3.5f, 19.2f, 8); line(19.2f, 8, 14.8f, 8.6f); break;
    case IC_INFO:
        g.DrawEllipse(p.get(), x + 3 * u, y + 3 * u, 18 * u, 18 * u);
        line(12, 11, 12, 16.5f); fillCircle(g, x + 12 * u, y + 7.8f * u, 1.3f * u, c); break;
    case IC_PORTS:
        line(4, 9, 19, 9); line(15, 5, 19, 9); line(19, 9, 15, 13);
        line(20, 16, 5, 16); line(9, 12, 5, 16); line(5, 16, 9, 20); break;
    case IC_REPORT: {
        G::GraphicsPath r; roundPath(r, x + 4 * u, y + 3 * u, 16 * u, 18 * u, 2.5f * u); g.DrawPath(p.get(), &r);
        line(8, 8.5f, 16, 8.5f); line(8, 12.5f, 16, 12.5f); line(8, 16.5f, 13, 16.5f); break; }
    case IC_CHEVRON_R: line(9, 5, 16, 12); line(16, 12, 9, 19); break;
    case IC_CHEVRON_D: line(5, 9, 12, 16); line(12, 16, 19, 9); break;
    case IC_SHIFT: { G::PointF pts[] = { P(12, 3), P(21, 12.5f), P(16, 12.5f), P(16, 20), P(8, 20), P(8, 12.5f), P(3, 12.5f) }; g.DrawPolygon(p.get(), pts, 7); break; }
    case IC_BACKSPACE: {
        G::PointF pts[] = { P(8, 5), P(21, 5), P(21, 19), P(8, 19), P(2, 12) }; g.DrawPolygon(p.get(), pts, 5);
        line(11.5f, 9, 17, 15); line(17, 9, 11.5f, 15); break; }
    case IC_RETURN: line(19, 5, 19, 14); line(19, 14, 5, 14); line(9, 10, 5, 14); line(5, 14, 9, 18); break;
    case IC_LEFT: line(15, 5, 8, 12); line(8, 12, 15, 19); break;
    case IC_RIGHT: line(9, 5, 16, 12); line(16, 12, 9, 19); break;
    case IC_UP: line(5, 15, 12, 8); line(12, 8, 19, 15); break;
    case IC_DOWN: line(5, 9, 12, 16); line(12, 16, 19, 9); break;
    case IC_TRIGGER: {  // the trigger seen from the side: the controller's edge and the curved blade under the finger
        line(7, 3, 7, 21);
        G::GraphicsPath b; b.AddBezier(P(7, 5), P(18, 6), P(19, 15), P(7, 19)); g.DrawPath(p.get(), &b); break; }
    case IC_GRIP: {     // the grip: a capsule with ridges
        G::GraphicsPath r; roundPath(r, x + 7 * u, y + 3 * u, 10 * u, 18 * u, 5 * u); g.DrawPath(p.get(), &r);
        line(10, 9, 14, 9); line(10, 12, 14, 12); line(10, 15, 14, 15); break; }
    case IC_STICK:      // the stick pressed: a ring with a dot
        g.DrawEllipse(p.get(), x + 4 * u, y + 4 * u, 16 * u, 16 * u); fillCircle(g, x + 12 * u, y + 12 * u, 3.5f * u, c); break;
    }
}

// ---------------------------------------------------------------- keyboard
// The keys are physical key positions (scan codes); what each one types comes from the user's own Windows keyboard
// layout (the layout of the window in front), read again whenever that layout changes.
enum KeyKind { K_CHAR, K_VK, K_SHIFT, K_CTRL, K_ALT, K_ALTGR, K_WIN, K_CAPS, K_FN };
// ch: what the key types plain, with Shift, with AltGr, with Shift and AltGr (0: nothing)
// row: 0 the number row .. 4 the bottom row, -1 the F1-F12 row, shown above the number row while fn is on
struct Key { KeyKind kind; WORD sc; WORD vk; wchar_t ch[4]; float wu; std::wstring label; bool repeat; RECT rc{}; int row = 0; };
static std::vector<Key> g_keys;
static HKL g_hkl = nullptr;
static bool g_shift = false, g_ctrl = false, g_alt = false, g_altgr = false, g_win = false, g_caps = false;
// the canvas holds six rows; with the F row hidden only the top five are shown (texture bounds), so the panel is shorter
static const int KB_W = 1500, KB_H = 500, KB_H_FN = 595;
static bool g_fnRow = false;  // the F1-F12 row, switched by the fn key
static int kbH() { return g_fnRow ? KB_H_FN : KB_H; }

static wchar_t upperOf(wchar_t c) { wchar_t s[2] = { c, 0 }; CharUpperBuffW(s, 1); return s[0]; }
static bool isLetterKey(const Key& k) { return k.ch[0] && upperOf(k.ch[0]) != k.ch[0] && k.ch[1] == upperOf(k.ch[0]); }
// what a press of the key types now, with the one-shot modifiers as they are
static wchar_t keyChar(const Key& k) {
    if (g_altgr) return g_shift ? k.ch[3] : k.ch[2];
    if (isLetterKey(k)) return (g_shift ^ g_caps) ? k.ch[1] : k.ch[0];
    return g_shift ? k.ch[1] : k.ch[0];
}

static void placeKeys() {
    const float pad = 14, unit = (KB_W - 2 * pad) / 15.0f, rowH = (KB_H - 2 * pad) / 5.0f;
    float x[6]; for (float& v : x) v = pad;
    for (auto& k : g_keys) {
        if (k.row < 0 && !g_fnRow) { k.rc = RECT{ -100, -100, -100, -100 }; continue; }
        int r = k.row < 0 ? 0 : k.row + (g_fnRow ? 1 : 0);
        k.rc = RECT{ (LONG)(x[r] + 4), (LONG)(pad + r * rowH + 4), (LONG)(x[r] + k.wu * unit - 4), (LONG)(pad + (r + 1) * rowH - 4) };
        x[r] += k.wu * unit;
    }
}
static void buildKeys() {
    auto sc = [](WORD s, float wu = 1.0f) { return Key{ K_CHAR, s, 0, {}, wu, L"", false }; };
    auto vk = [](WORD v, const wchar_t* l, float wu, bool rep) { return Key{ K_VK, 0, v, {}, wu, l, rep }; };
    auto mod = [](KeyKind k, const wchar_t* l, float wu) { return Key{ k, 0, 0, {}, wu, l, false }; };
    std::vector<std::vector<Key>> rows(5);
    // an ISO board 15 units wide: every row adds up to 15
    rows[0].push_back(vk(VK_ESCAPE, L"esc", 1, false)); rows[0].push_back(sc(0x29));
    for (WORD s = 0x02; s <= 0x0D; s++) rows[0].push_back(sc(s));
    rows[0].push_back(vk(VK_BACK, L"", 1, true));
    rows[1].push_back(vk(VK_TAB, L"tab", 1.5f, false));
    for (WORD s = 0x10; s <= 0x1B; s++) rows[1].push_back(sc(s));
    rows[1].push_back(sc(0x2B, 1.5f));
    rows[2].push_back(mod(K_CAPS, L"caps", 1.75f));
    for (WORD s = 0x1E; s <= 0x28; s++) rows[2].push_back(sc(s));
    rows[2].push_back(vk(VK_RETURN, L"", 2.25f, false));
    rows[3].push_back(mod(K_SHIFT, L"", 1.25f)); rows[3].push_back(sc(0x56));
    for (WORD s = 0x2C; s <= 0x35; s++) rows[3].push_back(sc(s));
    rows[3].push_back(mod(K_SHIFT, L"", 2.75f));
    rows[4].push_back(mod(K_FN, L"fn", 1)); rows[4].push_back(mod(K_CTRL, L"ctrl", 1.25f)); rows[4].push_back(mod(K_WIN, L"win", 1.25f));
    rows[4].push_back(mod(K_ALT, L"alt", 1.25f));
    rows[4].push_back(Key{ K_CHAR, 0x39, VK_SPACE, { L' ', L' ', L' ', L' ' }, 4.25f, L"space", true });
    rows[4].push_back(mod(K_ALTGR, L"alt gr", 1));
    rows[4].push_back(vk(VK_LEFT, L"", 1, true)); rows[4].push_back(vk(VK_UP, L"", 1, true));
    rows[4].push_back(vk(VK_DOWN, L"", 1, true)); rows[4].push_back(vk(VK_RIGHT, L"", 1, true));
    rows[4].push_back(vk(VK_DELETE, L"del", 1, true));
    for (int r = 0; r < 5; r++) for (auto& k : rows[r]) { k.row = r; g_keys.push_back(k); }
    // the F row comes last, so the other keys keep their places in g_keys when it is shown or hidden
    for (int f = 0; f < 12; f++) {
        wchar_t l[4]; swprintf(l, 4, L"F%d", f + 1);
        Key k = vk((WORD)(VK_F1 + f), l, 1.25f, true); k.row = -1; g_keys.push_back(k);
    }
    placeKeys();
}
// fills what every key types from a keyboard layout; ToUnicodeEx with flag 4 leaves the keyboard state alone, so a dead
// key (an accent) only reports its own spacing character
static void layoutKeys(HKL hkl) {
    for (auto& k : g_keys) {
        if (k.kind != K_CHAR || !k.label.empty()) continue;
        k.vk = (WORD)MapVirtualKeyExW(k.sc, MAPVK_VSC_TO_VK, hkl);
        for (int s = 0; s < 4; s++) {
            BYTE ks[256] = {};
            if (s & 1) ks[VK_SHIFT] = ks[VK_LSHIFT] = 0x80;
            if (s & 2) ks[VK_CONTROL] = ks[VK_LCONTROL] = ks[VK_MENU] = ks[VK_RMENU] = 0x80;
            wchar_t buf[8] = {};
            int n = k.vk ? ToUnicodeEx(k.vk, k.sc, ks, buf, 8, 4, hkl) : 0;
            k.ch[s] = (n != 0 && buf[0] >= 0x20 && !IS_HIGH_SURROGATE(buf[0])) ? buf[0] : 0;
        }
    }
}
// the layout of the window in front; true when it changed (the keys were relabelled)
static bool checkLayout() {
    HWND fg = GetForegroundWindow();
    HKL h = GetKeyboardLayout(fg ? GetWindowThreadProcessId(fg, nullptr) : 0);
    if (!h) h = g_hkl ? g_hkl : GetKeyboardLayout(0);
    if (h == g_hkl) return false;
    g_hkl = h; layoutKeys(h);
    wchar_t name[LOCALE_NAME_MAX_LENGTH] = L"?";
    LCIDToLocaleName(MAKELCID(LOWORD((UINT_PTR)h), SORT_DEFAULT), name, LOCALE_NAME_MAX_LENGTH, 0);
    logf("keyboard layout %s (%08llx)", utf8(name).c_str(), (unsigned long long)(UINT_PTR)h);
    return true;
}

static bool modActive(KeyKind k) {
    return (k == K_SHIFT && g_shift) || (k == K_CTRL && g_ctrl) || (k == K_ALT && g_alt) || (k == K_ALTGR && g_altgr) ||
           (k == K_WIN && g_win) || (k == K_CAPS && g_caps) || (k == K_FN && g_fnRow);
}
// the iOS dark keyboard: character keys lighter, function keys darker, an active modifier in amber; the gaze's key
// lightens, a pressed key pops lighter still for 110 ms
static void drawKeyboard(Canvas& c, int hover, int pressed) {
    auto g = c.begin();
    fillRound(*g, 0, 0, (float)c.w, (float)kbH(), 34, I_GLASS);
    for (int i = 0; i < (int)g_keys.size(); i++) {
        const Key& k = g_keys[i];
        if (k.row < 0 && !g_fnRow) continue;
        float x = (float)k.rc.left, y = (float)k.rc.top, w = (float)(k.rc.right - k.rc.left), h = (float)(k.rc.bottom - k.rc.top);
        bool on = modActive(k.kind), hov = i == hover, down = i == pressed;
        bool charKey = k.kind == K_CHAR;
        // a laptop key: the cap stands on its own darker side, KEY_SIDE px deep; pressed (110 ms, or while it repeats)
        // the cap drops into its well and the side disappears. One redraw on press and one on release, as before.
        const float KEY_SIDE = 7;
        G::Color fillC = down ? (charKey ? rgba(116, 116, 121) : rgba(80, 80, 84)) : hov ? (charKey ? rgba(130, 130, 135) : rgba(92, 92, 96)) : on ? I_AMBER : charKey ? rgba(104, 104, 108) : rgba(66, 66, 70);
        G::Color sideC = on && !down && !hov ? rgba(150, 92, 6) : charKey ? rgba(62, 62, 66) : rgba(40, 40, 43);
        fillRound(*g, x, y, w, h, 13, rgba(8, 8, 10, 230));  // the well
        if (down) { y += KEY_SIDE; h -= KEY_SIDE; }
        else { fillRound(*g, x, y + KEY_SIDE, w, h - KEY_SIDE, 13, sideC); h -= KEY_SIDE; }
        fillRound(*g, x, y, w, h, 13, fillC);
        G::Color ink = on && !down && !hov ? rgba(0, 0, 0) : I_INK;
        float is = 40;
        auto icon = [&](Icon ic) { drawIcon(*g, ic, x + (w - is) / 2, y + (h - is) / 2, is, ink, 3.2f); };
        if (k.kind == K_SHIFT) { icon(IC_SHIFT); continue; }
        if (k.kind == K_VK && k.vk == VK_BACK) { icon(IC_BACKSPACE); continue; }
        if (k.kind == K_VK && k.vk == VK_RETURN) { icon(IC_RETURN); continue; }
        if (k.kind == K_VK && k.vk == VK_LEFT) { icon(IC_LEFT); continue; }
        if (k.kind == K_VK && k.vk == VK_RIGHT) { icon(IC_RIGHT); continue; }
        if (k.kind == K_VK && k.vk == VK_UP) { icon(IC_UP); continue; }
        if (k.kind == K_VK && k.vk == VK_DOWN) { icon(IC_DOWN); continue; }
        if (!k.label.empty()) { uiText(*g, k.label, x, y, w, h, 26, ink, 1); continue; }
        wchar_t m = keyChar(k);
        if (m) uiText(*g, std::wstring(1, m), x, y - 2, w, h, 44, ink, 1);
        if (!g_altgr) {
            wchar_t other = isLetterKey(k) ? 0 : (g_shift ? k.ch[0] : k.ch[1]);
            if (other && other != m) uiText(*g, std::wstring(1, other), x + w - 34, y + 4, 28, 30, 22, I_INK2, 1);
            wchar_t ag = k.ch[2];
            if (ag && ag != k.ch[0] && ag != k.ch[1]) uiText(*g, std::wstring(1, ag), x + w - 34, y + h - 34, 28, 30, 22, I_AMBER, 1);
        }
    }
    g.reset();
    c.upload();
}

static int keyAt(float px, float py) {
    for (int i = 0; i < (int)g_keys.size(); i++) {
        const RECT& r = g_keys[i].rc;
        if (px >= r.left - 4 && px < r.right + 4 && py >= r.top - 4 && py < r.bottom + 4) return i;
    }
    return -1;
}

// a short "thock": a 170 Hz body under a fast noise snap, 45 ms, built once into a WAV in memory
static std::vector<uint8_t> g_clickWav;
static void buildClick() {
    const int rate = 44100, n = rate * 45 / 1000;
    std::vector<int16_t> pcm(n);
    uint32_t seed = 12345;
    for (int i = 0; i < n; i++) {
        float t = (float)i / rate;
        seed = seed * 1664525u + 1013904223u;
        float noise = ((seed >> 9) / 8388608.0f - 1.0f) * std::exp(-t * 900.0f);
        float body = std::sin(2 * 3.14159265f * 170 * t) * std::exp(-t * 110.0f);
        float v = clampf(0.55f * noise + 0.6f * body, -1, 1);
        pcm[i] = (int16_t)(v * 22000);
    }
    auto u32 = [](std::vector<uint8_t>& b, uint32_t v) { for (int k = 0; k < 4; k++) b.push_back((uint8_t)(v >> (8 * k))); };
    auto u16 = [](std::vector<uint8_t>& b, uint16_t v) { b.push_back((uint8_t)v); b.push_back((uint8_t)(v >> 8)); };
    std::vector<uint8_t>& b = g_clickWav;
    uint32_t data = n * 2;
    b.insert(b.end(), { 'R', 'I', 'F', 'F' }); u32(b, 36 + data); b.insert(b.end(), { 'W', 'A', 'V', 'E', 'f', 'm', 't', ' ' });
    u32(b, 16); u16(b, 1); u16(b, 1); u32(b, rate); u32(b, rate * 2); u16(b, 2); u16(b, 16);
    b.insert(b.end(), { 'd', 'a', 't', 'a' }); u32(b, data);
    const uint8_t* pp = (const uint8_t*)pcm.data(); b.insert(b.end(), pp, pp + data);
}
static void playClick() { PlaySoundW((LPCWSTR)g_clickWav.data(), nullptr, SND_MEMORY | SND_ASYNC | SND_NODEFAULT); }

static bool isExtendedVk(WORD vk) {
    switch (vk) { case VK_LEFT: case VK_RIGHT: case VK_UP: case VK_DOWN: case VK_DELETE: case VK_INSERT: case VK_HOME: case VK_END:
        case VK_PRIOR: case VK_NEXT: case VK_LWIN: case VK_RWIN: return true; default: return false; }
}
static int g_inputFailLogged = 0;
static void sendInputs(INPUT* in, UINT n) {
    if (SendInput(n, in, sizeof(INPUT)) != n && g_inputFailLogged++ < 5)
        logf("SendInput blocked (error %lu): the window under the gaze runs as administrator", GetLastError());
}
static void vkEvent(std::vector<INPUT>& v, WORD vk, bool up) {
    INPUT in{}; in.type = INPUT_KEYBOARD; in.ki.wVk = vk; in.ki.wScan = (WORD)MapVirtualKeyW(vk, MAPVK_VK_TO_VSC);
    in.ki.dwFlags = (up ? KEYEVENTF_KEYUP : 0) | (isExtendedVk(vk) ? KEYEVENTF_EXTENDEDKEY : 0);
    v.push_back(in);
}
static void pressKey(const Key& k) {
    switch (k.kind) {
    case K_SHIFT: g_shift = !g_shift; return;
    case K_CTRL: g_ctrl = !g_ctrl; return;
    case K_ALT: g_alt = !g_alt; return;
    case K_ALTGR: g_altgr = !g_altgr; return;
    case K_WIN: g_win = !g_win; return;
    case K_CAPS: g_caps = !g_caps; return;
    case K_FN: g_fnRow = !g_fnRow; placeKeys(); logf(g_fnRow ? "F keys shown" : "F keys hidden"); return;
    default: break;
    }
    std::vector<INPUT> v;
    bool combo = (g_ctrl || g_alt || g_win) && !g_altgr;
    if (k.kind == K_CHAR && !combo) {
        // the character itself as Unicode: the receiving program gets exactly what the cap shows
        wchar_t c = keyChar(k);
        if (c) {
            INPUT in{}; in.type = INPUT_KEYBOARD; in.ki.wScan = c; in.ki.dwFlags = KEYEVENTF_UNICODE; v.push_back(in);
            in.ki.dwFlags |= KEYEVENTF_KEYUP; v.push_back(in);
        }
    } else if (k.vk) {
        if (g_ctrl) vkEvent(v, VK_CONTROL, false);
        if (g_alt) vkEvent(v, VK_MENU, false);
        if (g_win) vkEvent(v, VK_LWIN, false);
        if (g_shift) vkEvent(v, VK_SHIFT, false);
        vkEvent(v, k.vk, false); vkEvent(v, k.vk, true);
        if (g_shift) vkEvent(v, VK_SHIFT, true);
        if (g_win) vkEvent(v, VK_LWIN, true);
        if (g_alt) vkEvent(v, VK_MENU, true);
        if (g_ctrl) vkEvent(v, VK_CONTROL, true);
    }
    if (!v.empty()) sendInputs(v.data(), (UINT)v.size());
    g_shift = g_ctrl = g_alt = g_altgr = g_win = false;  // one-shot modifiers
}

// ---------------------------------------------------------------- mouse
// time of the last physical (not injected) mouse event, from a low-level hook on its own thread
static std::atomic<double> g_physMouseT{-10.0};
static DWORD g_hookThreadId = 0;
static LRESULT CALLBACK llMouse(int code, WPARAM w, LPARAM l) {
    if (code == HC_ACTION && !(((MSLLHOOKSTRUCT*)l)->flags & LLMHF_INJECTED)) g_physMouseT = nowS();
    return CallNextHookEx(nullptr, code, w, l);
}
static void hookThread(HANDLE ready) {
    g_hookThreadId = GetCurrentThreadId();
    HHOOK hk = SetWindowsHookExW(WH_MOUSE_LL, llMouse, GetModuleHandleW(nullptr), 0);
    if (!hk) fail("mouse hook failed (%lu)", GetLastError());
    SetEvent(ready);
    MSG m; while (GetMessageW(&m, nullptr, 0, 0) > 0) {}
    UnhookWindowsHookEx(hk);
}
static void wheelEvent(DWORD flags, int data) {
    INPUT in{}; in.type = INPUT_MOUSE; in.mi.mouseData = (DWORD)data; in.mi.dwFlags = flags;
    sendInputs(&in, 1);
}
static void mouseEvent(int x, int y, DWORD flags, int data = 0) {
    int vx = GetSystemMetrics(SM_XVIRTUALSCREEN), vy = GetSystemMetrics(SM_YVIRTUALSCREEN);
    int vw = GetSystemMetrics(SM_CXVIRTUALSCREEN), vh = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    INPUT in{}; in.type = INPUT_MOUSE;
    in.mi.dx = (LONG)std::lround((x - vx) * 65535.0 / (vw - 1));
    in.mi.dy = (LONG)std::lround((y - vy) * 65535.0 / (vh - 1));
    in.mi.mouseData = (DWORD)data;
    in.mi.dwFlags = flags | MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_VIRTUALDESK;
    sendInputs(&in, 1);
}

// ---------------------------------------------------------------- wrist watch, palm watch and cursor
// the wrist and palm button: a small translucent glass circle, a thin white monitor icon in its middle and a thin ring with round
// ends that fills clockwise from the top while the gaze rests on it (ring 0..1). The circle and the icon are drawn once
// into a cached picture; each redraw while the ring fills copies that picture and draws one arc on a 128 px canvas.
static void drawPalm(Canvas& c, float ring) {
    static G::Bitmap* base = nullptr;
    if (!base) {
        base = new G::Bitmap(c.w, c.h, PixelFormat32bppPARGB);
        G::Graphics g(base);
        g.SetSmoothingMode(G::SmoothingModeAntiAlias); g.SetPixelOffsetMode(G::PixelOffsetModeHalf);
        g.Clear(rgba(0, 0, 0, 0));
        fillCircle(g, c.w / 2.0f, c.h / 2.0f, 50, rgba(28, 28, 30, 150));
        drawIcon(g, IC_DESKTOP, c.w / 2.0f - 24, c.h / 2.0f - 24, 48, rgba(255, 255, 255), 2.4f);
    }
    auto g = c.begin();
    g->SetCompositingMode(G::CompositingModeSourceCopy);
    g->DrawImage(base, 0, 0, c.w, c.h);
    g->SetCompositingMode(G::CompositingModeSourceOver);
    float sweep = 360.0f * clampf(ring, 0, 1);
    if (sweep > 0.5f) {
        G::Pen arc(rgba(255, 255, 255), 4.5f); arc.SetStartCap(G::LineCapRound); arc.SetEndCap(G::LineCapRound);
        g->DrawArc(&arc, c.w / 2.0f - 58, c.h / 2.0f - 58, 116.0f, 116.0f, -90.0f, sweep);
    }
    g.reset();
    c.upload();
}
// the combo recording's countdown beside the recorded buttons: the same thin white ring with round ends, filling over
// the 2 s after the last press, over a faint track; its own small overlay, so the settings panel is not redrawn meanwhile
static void drawRing(Canvas& c, float f) {
    auto g = c.begin();
    float cx = c.w / 2.0f, r = c.w / 2.0f - 8;
    G::Pen track(rgba(255, 255, 255, 46), 5.0f); g->DrawEllipse(&track, cx - r, cx - r, 2 * r, 2 * r);
    float sweep = 360.0f * clampf(f, 0, 1);
    if (sweep > 0.5f) {
        G::Pen arc(rgba(255, 255, 255), 5.0f); arc.SetStartCap(G::LineCapRound); arc.SetEndCap(G::LineCapRound);
        g->DrawArc(&arc, cx - r, cx - r, 2 * r, 2 * r, -90.0f, sweep);
    }
    g.reset();
    c.upload();
}
// a guide panel: a title and an instruction, the ring (the combo ring's overlay) on its right; the eye calibration
// opens with it
static const int GUIDE_W = 760, GUIDE_H = 260;
static const wchar_t* CAL_TITLE = L"Eye calibration";
static const wchar_t* CAL_TEXT = L"Look at the centre and keep your head still. Centre your head on it, then move only your eyes to each dot. It starts by itself.";
static void drawGuide(Canvas& c, const std::wstring& title, const std::wstring& body) {
    auto g = c.begin();
    // nearly opaque: it hangs over the busy desktop, whose text would show through the usual glass
    fillRound(*g, 0, 0, (float)c.w, (float)c.h, 36, rgba(28, 28, 30, 250));
    uiText(*g, title, 36, 28, c.w - 220.0f, 50, 36, I_INK, 0, true);
    G::StringFormat f; G::SolidBrush b(I_INK2);
    g->DrawString(body.c_str(), -1, uiFont(27, false), G::RectF(36, 88, c.w - 230.0f, c.h - 108.0f), &f, &b);
    g.reset();
    c.upload();
}
static const int GEAR_PX = 96;
// the settings button under the desktop's bottom right corner: a round glass button with a gear
static void drawGear(Canvas& c, bool hover, bool open) {
    auto g = c.begin();
    float cx = c.w / 2.0f, cy = c.h / 2.0f;
    fillCircle(*g, cx, cy + 2, 46, I_SHADOW);
    fillCircle(*g, cx, cy, 46, open ? rgba(72, 58, 30, 235) : rgba(44, 44, 46, 235));
    G::Color ink = hover || open ? I_AMBER : I_INK;
    G::SolidBrush b(ink);
    for (int i = 0; i < 8; i++) {
        G::Matrix m; m.RotateAt(i * 45.0f, G::PointF(cx, cy));
        G::GraphicsPath tooth; roundPath(tooth, cx - 6, cy - 30, 12, 14, 3); tooth.Transform(&m);
        g->FillPath(&b, &tooth);
    }
    fillCircle(*g, cx, cy, 21, ink);
    fillCircle(*g, cx, cy, 9, open ? rgba(72, 58, 30) : rgba(44, 44, 46));
    g.reset();
    c.upload();
}

// the lock button left of the gear: an open padlock while the grip moves the desktop, a closed amber one on an amber
// tint while it is locked in place
static void drawLock(Canvas& c, bool hover, bool locked) {
    auto g = c.begin();
    float cx = c.w / 2.0f, cy = c.h / 2.0f + 6;
    fillCircle(*g, cx, cy - 4, 46, I_SHADOW);
    fillCircle(*g, cx, cy - 6, 46, locked ? rgba(72, 58, 30, 235) : rgba(44, 44, 46, 235));
    G::Color ink = hover || locked ? I_AMBER : I_INK;
    G::Pen pen(ink, 6.0f); pen.SetStartCap(G::LineCapRound); pen.SetEndCap(G::LineCapRound);
    float lift = locked ? 0.0f : 9.0f;  // the open shackle stands up, its right leg out of the body
    g->DrawLine(&pen, cx - 11, cy - 2, cx - 11, cy - 15 - lift);
    g->DrawArc(&pen, cx - 11, cy - 26 - lift, 22.0f, 22.0f, 180.0f, 180.0f);
    g->DrawLine(&pen, cx + 11, cy - 15 - lift, cx + 11, locked ? cy - 2 : cy - 13);
    G::SolidBrush b(ink);
    G::GraphicsPath body; roundPath(body, cx - 19, cy - 4, 38, 30, 7); g->FillPath(&b, &body);
    fillCircle(*g, cx, cy + 9, 4.5f, locked ? rgba(72, 58, 30) : rgba(44, 44, 46));
    g.reset();
    c.upload();
}

// ---------------------------------------------------------------- settings panel
// The gear opens it in the keyboard's place (same hinge and tilt under the desktop) until the gear closes it. It is laid
// out like iOS Settings: grouped cards in three columns, rows at least 100 px tall so the gaze hits them easily. Every
// change applies and saves at once; there is no save button.
static const int MENU_W = 1800, MENU_H = 1000, COL_W = 560;
static const float MENU_WIDTH_M = 0.9f;
static const int COL_X[3] = { 40, 620, 1200 };
enum { W_NONE = -1, W_OPACITY, W_CURVE, W_KEYB, W_CAL, W_UPDATE, W_REPORTS, W_ADV, W_LISTEN_DN, W_LISTEN_UP, W_FWD_DN, W_FWD_UP,
       W_OPEN0, W_OPEN1, W_OPEN2, W_COMBO, W_SWITCH, W_MON0 };  // W_OPEN0 + OPEN_WRIST / OPEN_BUTTONS / OPEN_BOTH
static const int SLIDERS = 3, TRACK_X = 88, TRACK_R = 28;  // a slider's track runs from TRACK_X to the card's width minus TRACK_R
static const float CURVE_MAX = 0.3f;              // the desktop's width spans at most 30 % of a circle
static const float KB_MIN = 0.4f, KB_MAX = 1.4f;  // keyboard width in metres
struct Widget { int id; RECT rc; };
static std::vector<Widget> g_widgets;  // where drawMenu put every control, for the gaze's hit test
static bool g_advOpen = false;
static int g_eyeState = 0;   // 0 no eye data, 1 arriving
static int g_faceState = 0;  // 0 no data to forward, 1 forwarded, 2 nothing listens on the user's port
static std::wstring g_updateText, g_portNote;
static std::atomic<bool> g_updReady{ false };  // an update is downloaded: the row offers Install now
static std::vector<std::pair<std::wstring, G::Bitmap*>> g_thumbs;  // a small picture of each monitor, by monitor id
static bool g_recording = false;  // a combo is being recorded
static int g_recWhich = 0;        // which: 0 the show/hide combo, 1 the eyes/controller switch
static std::wstring g_comboNote;  // why the last recording was refused, shown in its row for a few seconds
static int g_comboNoteWhich = 0;
static uint32_t g_recMask = 0;    // the buttons recorded so far
static bool g_isIndex = false;    // Index controllers: A and B on both hands (Touch: X and Y on the left)
static int fam() { return g_isIndex ? F_INDEX : F_TOUCH; }  // whose combos are in use and shown
static int g_ringPx[2] = {};      // where the recording's countdown ring sits on the settings panel, in its pixels

static float rowValue(int r) {
    if (r == W_OPACITY) return g_cfg.desk.alpha;
    if (r == W_CURVE) return g_cfg.desk.curve / CURVE_MAX;
    return (g_cfg.keybWidth - KB_MIN) / (KB_MAX - KB_MIN);
}
static std::wstring rowText(int r) {
    if (r == W_KEYB) return std::to_wstring((int)std::lround(g_cfg.keybWidth * 100)) + L" cm";
    return std::to_wstring((int)std::lround(rowValue(r) * 100)) + L" %";
}
// a picture of every monitor, taken when the panel opens or the monitors change (never on a timer: an idle panel draws nothing)
static void grabThumbs() {
    for (auto& t : g_thumbs) delete t.second;
    g_thumbs.clear();
    double t0 = nowS();
    HDC sdc = GetDC(nullptr);
    for (auto& m : g_mons) {
        int mw = m.rc.right - m.rc.left, mh = m.rc.bottom - m.rc.top;
        if (mw <= 0 || mh <= 0) continue;
        int tw = 384, th = std::max(1, tw * mh / mw);
        G::Bitmap* b = new G::Bitmap(tw, th, PixelFormat32bppRGB);
        { G::Graphics gg(b); HDC bdc = gg.GetHDC(); SetStretchBltMode(bdc, HALFTONE); SetBrushOrgEx(bdc, 0, 0, nullptr);
          StretchBlt(bdc, 0, 0, tw, th, sdc, m.rc.left, m.rc.top, mw, mh, SRCCOPY); gg.ReleaseHDC(bdc); }
        g_thumbs.push_back({ m.id, b });
    }
    ReleaseDC(nullptr, sdc);
    logf("monitor pictures: %d in %.0f ms", (int)g_thumbs.size(), (nowS() - t0) * 1000);
}

static void drawMenu(Canvas& c, int hover, int pressed, int calStep, int calPoints) {
    double t0 = nowS();
    auto g = c.begin();
    g_widgets.clear();
    fillRound(*g, 0, 0, (float)c.w, (float)c.h, 44, I_GLASS);
    auto header = [&](int col, int y, const wchar_t* s) { uiText(*g, s, (float)COL_X[col] + 20, (float)y, COL_W - 40.0f, 40, 24, I_INK2, 0, true); };
    auto card = [&](int col, int y, int h) { fillRound(*g, (float)COL_X[col], (float)y, (float)COL_W, (float)h, 24, I_CARD); };
    auto rowBg = [&](int col, int y, int h, int id, bool first, bool last) {
        if (id == W_NONE || (id != hover && id != pressed)) return;
        G::GraphicsPath p; float x = (float)COL_X[col], w = (float)COL_W, r = 24;
        // a hovered row lightens; the card's rounded corners stay rounded
        roundPath(p, x, (float)y, w, (float)h, (first || last) ? r : 0);
        G::SolidBrush b(id == pressed ? rgba(99, 99, 102, 200) : rgba(72, 72, 74, 200)); g->FillPath(&b, &p);
    };
    auto hair = [&](int col, int y) { G::Pen p(I_HAIR, 2); g->DrawLine(&p, (float)COL_X[col] + TRACK_X, (float)y, (float)COL_X[col] + COL_W, (float)y); };
    auto tile = [&](int col, int y, Icon ic) {
        fillRound(*g, (float)COL_X[col] + 20, (float)y, 52, 52, 13, I_AMBER_T);
        drawIcon(*g, ic, (float)COL_X[col] + 28, (float)y + 8, 36, I_INK, 2.8f);
    };
    auto widget = [&](int id, int x, int y, int w, int h) { g_widgets.push_back({ id, RECT{ x, y, x + w, y + h } }); };
    auto dotText = [&](float xr, float y, float h, const std::wstring& s, const G::Color& dot) {
        // a status value: right aligned, a coloured dot before it
        G::RectF bb; G::StringFormat f(G::StringFormatFlagsNoWrap);
        g->MeasureString(s.c_str(), -1, uiFont(28, false), G::PointF(0, 0), &f, &bb);
        uiText(*g, s, xr - bb.Width - 4, y, bb.Width + 8, h, 28, I_INK2, 2);
        fillCircle(*g, xr - bb.Width - 22, y + h / 2, 8, dot);
    };
    auto rowLabel = [&](int col, int y, int h, const std::wstring& s) { uiText(*g, s, (float)COL_X[col] + TRACK_X, (float)y, 300, (float)h, 32, I_INK); };
    auto chevron = [&](int col, int y, int h, Icon ic) { drawIcon(*g, ic, (float)COL_X[col] + COL_W - 52, (float)y + (h - 28) / 2.0f, 28, I_INK3, 3.2f); };

    // ---- column 1: DISPLAY, EYES
    header(0, 30, L"DISPLAY");
    card(0, 76, 3 * 124);
    const wchar_t* sname[3] = { L"Opacity", L"Curve", L"Keyboard width" };
    Icon sicon[3] = { IC_OPACITY, IC_CURVE, IC_KEYBOARD };
    for (int r = 0; r < SLIDERS; r++) {
        int y = 76 + r * 124, x = COL_X[0];
        rowBg(0, y, 124, r, r == 0, false);
        if (r) hair(0, y);
        tile(0, y + 18, sicon[r]);
        uiText(*g, sname[r], (float)x + TRACK_X, (float)y + 12, 300, 50, 32, I_INK);
        uiText(*g, rowText(r), (float)x + COL_W - 200, (float)y + 12, 172, 50, 30, I_INK2, 2);
        float tx0 = (float)x + TRACK_X, tx1 = (float)x + COL_W - TRACK_R, ty = (float)y + 90, v = clampf(rowValue(r), 0, 1);
        fillRound(*g, tx0, ty - 4, tx1 - tx0, 8, 4, I_TRACK);
        fillRound(*g, tx0, ty - 4, (tx1 - tx0) * v, 8, 4, I_AMBER);
        float kx = tx0 + (tx1 - tx0) * v;
        fillCircle(*g, kx, ty + 2, 17, I_SHADOW); fillCircle(*g, kx, ty, 16, rgba(255, 255, 255));
        widget(r, x, y, COL_W, 124);
    }
    header(0, 470, L"EYES");
    card(0, 514, 100);
    rowBg(0, 514, 100, W_CAL, true, true);
    tile(0, 538, IC_EYE);
    rowLabel(0, 514, 100, calStep >= 0 ? L"Look at the dot" : calStep == -2 ? L"Getting ready" : L"Calibrate eyes");
    {
        wchar_t v[96];
        if (calStep >= 0) swprintf(v, 96, L"dot %d of %d", calStep + 1, calPoints);
        else if (calStep == -2) swprintf(v, 96, L"starting");
        else if (g_fit.on) swprintf(v, 96, L"%.1f° → %.1f°", g_fit.before, g_fit.after);
        else swprintf(v, 96, L"not calibrated");
        uiText(*g, v, (float)COL_X[0] + 300, 514, COL_W - 370.0f, 100, 28, calStep != -1 ? I_AMBER : I_INK2, 2);
        chevron(0, 514, 100, IC_CHEVRON_R);
    }
    widget(W_CAL, COL_X[0], 514, COL_W, 100);
    header(0, 636, L"STATUS");
    card(0, 682, 200);
    tile(0, 706, IC_PULSE);
    rowLabel(0, 682, 100, L"Eye data");
    dotText((float)COL_X[0] + COL_W - 28, 682, 100, g_eyeState ? L"arriving" : L"none", g_eyeState ? I_GREEN : I_RED);
    hair(0, 782);
    tile(0, 806, IC_FACE);
    rowLabel(0, 782, 100, L"Face tracking");
    {
        std::wstring port = std::to_wstring(g_oscForward.load());
        if (g_faceState == 1) dotText((float)COL_X[0] + COL_W - 28, 782, 100, L"sent to " + port, I_GREEN);
        else if (g_faceState == 2) dotText((float)COL_X[0] + COL_W - 28, 782, 100, L"nothing on " + port, I_AMBER);
        else dotText((float)COL_X[0] + COL_W - 28, 782, 100, L"waiting", I_INK3);
    }
    if (!g_eyeState) {
        G::StringFormat f; G::SolidBrush b(I_AMBER);
        g->DrawString(L"No eye data. On the Quest Pro: Settings › Movement tracking › Eye tracking on. Allow eye tracking for Steam Link: Settings › Apps › Permissions.",
                      -1, uiFont(21, false), G::RectF((float)COL_X[0] + 20, 892, COL_W - 40.0f, 104), &f, &b);
    }

    // ---- column 2: SCREEN
header(1, 30, L"SCREEN");
    int openY;
    {
        int n = std::min((int)g_mons.size(), 4), cols = n <= 1 ? 1 : 2, rows = n <= 0 ? 1 : (n + cols - 1) / cols;
        int innerW = COL_W - 40, tw = cols == 1 ? innerW : (innerW - 20) / 2, maxTh = cols == 1 ? 200 : rows == 1 ? 150 : 90;
        int textH = 64, cellH = maxTh + textH;
        bool standIn = !g_cfg.monitorId.empty() && (g_monShown < 0 || g_monShown >= (int)g_mons.size() || g_mons[g_monShown].id != g_cfg.monitorId);
        int cardH = 20 + rows * cellH + (rows - 1) * 16 + 20 + (standIn ? 40 : 0);
        card(1, 76, cardH);
        if (n == 0) uiText(*g, L"no monitor found", (float)COL_X[1] + 20, 96, (float)innerW, (float)cellH, 28, I_INK2, 1);
        for (int i = 0; i < n; i++) {
            const Monitor& m = g_mons[i];
            int cx = COL_X[1] + 20 + (i % cols) * (tw + 20), cy = 96 + (i / cols) * (cellH + 16);
            int mw = m.rc.right - m.rc.left, mh = m.rc.bottom - m.rc.top;
            float th = std::min((float)maxTh, tw * (float)mh / std::max(1, mw)), twi = th * mw / std::max(1, mh);
            float px = cx + (tw - twi) / 2, py = (float)cy + (maxTh - th) / 2;
            G::Bitmap* pic = nullptr;
            for (auto& t : g_thumbs) if (t.first == m.id) pic = t.second;
            G::GraphicsPath clip; roundPath(clip, px, py, twi, th, 14);
            if (pic) { g->SetClip(&clip); g->DrawImage(pic, G::RectF(px, py, twi, th)); g->ResetClip(); }
            else { G::SolidBrush b(I_RAISED); g->FillPath(&b, &clip); }
            int id = W_MON0 + i;
            bool shown = i == g_monShown;
            if (shown) strokeRound(*g, px - 5, py - 5, twi + 10, th + 10, 18, I_AMBER, 5);
            else if (id == hover || id == pressed) strokeRound(*g, px - 5, py - 5, twi + 10, th + 10, 18, rgba(255, 255, 255, 140), 4);
            uiText(*g, m.name, (float)cx, (float)cy + maxTh + 6, (float)tw, 34, 26, shown ? I_AMBER : I_INK, 1, true);
            std::wstring res = std::to_wstring(mw) + L" × " + std::to_wstring(mh) + (m.primary ? L"  ·  main" : L"");
            uiText(*g, res, (float)cx, (float)cy + maxTh + 38, (float)tw, 30, 22, I_INK2, 1);
            widget(id, cx, cy, tw, cellH);
        }
        if (standIn) uiText(*g, L"Your chosen screen is not connected, the main one stands in", (float)COL_X[1] + 20, 76.0f + cardH - 54, (float)innerW, 40, 22, I_AMBER, 1);
        openY = 76 + cardH + 28;
    }

    // a combo row: its buttons as chips (hand, then the button's icon or letter) and Change; while it records, the chips
    // light up and the countdown ring (its own overlay) sits where Change was
    // a combo row: its name on top, the buttons as chips under it and Change on the right; taller when the chips take
    // two lines (more than four buttons)
    auto comboMask = [&](int which) { return g_recording && g_recWhich == which ? g_recMask : (which ? g_cfg.switchCombo[fam()] : g_cfg.combo[fam()]); };
    auto comboH = [&](int which) { return bitCount(comboMask(which)) > 4 ? 204 : 150; };
    auto comboRow = [&](int ry, int which, int idChange, bool first, bool last) {
        bool rec = g_recording && g_recWhich == which;
        uint32_t m = comboMask(which);
        int rh = comboH(which), cy0 = ry + 56, ch = rh - 56 - 14;  // the chips' area under the name
        rowBg(1, ry, rh, rec ? W_NONE : idChange, first, last);
        uiText(*g, which ? L"Switch eye tracking / controller" : L"Show / hide desktop", (float)COL_X[1] + 22, (float)ry + 12, COL_W - 44.0f, 40, 28, I_INK);
        if (!rec && !g_comboNote.empty() && g_comboNoteWhich == which) {
            // a refused recording says why, in place of the chips, for a few seconds; the old combo stays
            G::StringFormat f; f.SetLineAlignment(G::StringAlignmentCenter); G::SolidBrush b(I_AMBER);
            g->DrawString(g_comboNote.c_str(), -1, uiFont(22, false), G::RectF((float)COL_X[1] + 22, (float)cy0 - 6, COL_W - 190.0f, (float)ch + 12), &f, &b);
            m = 0;
        }
        int n = bitCount(m), lines = n > 4 ? 2 : 1, k = 0;
        const float CW = 80, CH = 48;
        for (int h = 0; h < 2; h++) for (int b = 0; b < B_PER_HAND; b++) {
            if (!(m & btnBit(h, b))) continue;
            float cx = (float)COL_X[1] + 20 + (k % 4) * (CW + 6);
            float cy = lines == 1 ? cy0 + (ch - CH) / 2 : cy0 + 4 + (k / 4) * (CH + 8);
            k++;
            fillRound(*g, cx, cy, CW, CH, 12, rec ? I_AMBER_T : I_RAISED);
            G::Color ink = rec ? I_AMBER : I_INK;
            uiText(*g, h ? L"R" : L"L", cx + 4, cy, 24, CH, 22, I_INK2, 1, true);
            float ix = cx + 34, iy = cy + 8;
            if (b == B_TRIGGER) drawIcon(*g, IC_TRIGGER, ix, iy, 32, ink, 2.6f);
            else if (b == B_GRIP) drawIcon(*g, IC_GRIP, ix, iy, 32, ink, 2.6f);
            else if (b == B_STICK) drawIcon(*g, IC_STICK, ix, iy, 32, ink, 2.6f);
            else if (b == B_PAD) {  // the Index trackpad: an upright oval pad, pressed in its middle
                std::unique_ptr<G::Pen> rp(iconPen(ink, 2.6f)); G::GraphicsPath pad; roundPath(pad, ix + 8, iy + 1, 16, 30, 8);
                g->DrawPath(rp.get(), &pad); G::SolidBrush db(ink); g->FillEllipse(&db, ix + 12.5f, iy + 12.5f, 7.0f, 7.0f);
            }
            else {
                const wchar_t* letter = (h == 0 && !g_isIndex) ? (b == B_A ? L"X" : L"Y") : (b == B_A ? L"A" : L"B");
                std::unique_ptr<G::Pen> rp(iconPen(ink, 2.6f)); g->DrawEllipse(rp.get(), ix + 1, iy + 1, 30.0f, 30.0f);
                uiText(*g, letter, ix, iy, 32, 32, 19, ink, 1, true);
            }
        }
        if (rec) {
            if (!n) uiText(*g, L"Press the buttons one by one", (float)COL_X[1] + 22, (float)cy0, COL_W - 150.0f, (float)ch, 26, I_AMBER);
            g_ringPx[0] = COL_X[1] + COL_W - 68; g_ringPx[1] = cy0 + ch / 2;
            return;
        }
        uiText(*g, L"Change", (float)COL_X[1] + COL_W - 168, (float)cy0, 140, (float)ch, 30, I_AMBER, 2);
        widget(idChange, COL_X[1], ry, COL_W, rh);
    };

    // ---- column 2: OPEN WITH CONTROLLERS (what shows and hides the desktop with controllers), BUTTON COMBOS (both keybinds)
    header(1, openY, L"OPEN WITH CONTROLLERS");
    {
        int oy = openY + 46;
        card(1, oy, 100);
        // the iOS segmented control
        float sx = (float)COL_X[1] + 20, sy = (float)oy + 18, sw = COL_W - 40.0f, sh = 64, seg = sw / 3;
        fillRound(*g, sx, sy, sw, sh, 16, rgba(118, 118, 128, 61));
        const wchar_t* names[3] = { L"Look at wrist", L"Button combo", L"Both" };
        // the two long names get more room than "Both", so the chosen one fits in semibold
        const float segW[3] = { sw * 0.38f, sw * 0.38f, sw * 0.24f };
        for (int i = 0; i < 3; i++) {
            int id = W_OPEN0 + i; float x = sx + (i > 0 ? segW[0] : 0) + (i > 1 ? segW[1] : 0); seg = segW[i];
            if (i == g_cfg.openWith) { fillRound(*g, x + 4, sy + 6, seg - 8, sh - 8, 12, I_SHADOW); fillRound(*g, x + 4, sy + 4, seg - 8, sh - 8, 12, rgba(99, 99, 102)); }
            else if (id == hover || id == pressed) fillRound(*g, x + 4, sy + 4, seg - 8, sh - 8, 12, rgba(118, 118, 128, 70));
            uiText(*g, names[i], x, sy, seg, sh, 25, I_INK, 1, i == g_cfg.openWith);
            widget(id, (int)x, oy, (int)seg, 100);
        }
    }
    {
        int hy = openY + 46 + 100 + 28, cy = hy + 46, h0 = comboH(0), h1 = comboH(1);
        header(1, hy, g_isIndex ? L"BUTTON COMBOS \u00B7 INDEX" : L"BUTTON COMBOS \u00B7 QUEST");
        card(1, cy, h0 + h1);
        comboRow(cy, 0, W_COMBO, true, false);
        { G::Pen hp(I_HAIR, 2); g->DrawLine(&hp, (float)COL_X[1] + 22, (float)(cy + h0), (float)COL_X[1] + COL_W, (float)(cy + h0)); }
        comboRow(cy + h0, 1, W_SWITCH, false, true);
    }

    // ---- column 3: UPDATES, ERROR REPORTS, ADVANCED
    header(2, 30, L"UPDATES");
    card(2, 76, 200);
    tile(2, 100, IC_INFO);
    rowLabel(2, 76, 100, L"Version");
    uiText(*g, wide(SC_VERSION), (float)COL_X[2] + 300, 76, COL_W - 328.0f, 100, 30, I_INK2, 2);
    hair(2, 176);
    rowBg(2, 176, 100, W_UPDATE, false, true);
    tile(2, 200, IC_UPDATE);
    uiText(*g, g_updReady ? L"Install now" : L"Check for updates", (float)COL_X[2] + TRACK_X, 176, 300, 100, 32, I_AMBER);
    if (!g_updateText.empty()) uiText(*g, g_updateText, (float)COL_X[2] + 330, 176, COL_W - 358.0f, 100, 24, I_INK2, 2);
    widget(W_UPDATE, COL_X[2], 176, COL_W, 100);

    header(2, 304, L"ERROR REPORTS");
    card(2, 350, 100);
    rowBg(2, 350, 100, W_REPORTS, true, true);
    tile(2, 374, IC_REPORT);
    rowLabel(2, 350, 100, L"Send error reports");
    {   // the iOS switch
        bool on = g_cfg.sendErrors;
        float sx = (float)COL_X[2] + COL_W - 130, sy = 350 + 19;
        fillRound(*g, sx, sy, 102, 62, 31, on ? I_AMBER : I_TRACK);
        float kx = on ? sx + 102 - 31 : sx + 31;
        fillCircle(*g, kx, sy + 33, 27, I_SHADOW); fillCircle(*g, kx, sy + 31, 27, rgba(255, 255, 255));
    }
    widget(W_REPORTS, COL_X[2], 350, COL_W, 100);
    {
        G::StringFormat f; G::SolidBrush b(I_INK3);
        g->DrawString(L"Only the error text written in SC Overlay and its version are sent. Nothing from your PC.",
                      -1, uiFont(22, false), G::RectF((float)COL_X[2] + 20, 458, COL_W - 40.0f, 60), &f, &b);
    }

    header(2, 530, L"ADVANCED");
    card(2, 576, g_advOpen ? 300 : 100);
    rowBg(2, 576, 100, W_ADV, true, !g_advOpen);
    tile(2, 600, IC_PORTS);
    rowLabel(2, 576, 100, L"Ports");
    chevron(2, 576, 100, g_advOpen ? IC_CHEVRON_D : IC_CHEVRON_R);
    widget(W_ADV, COL_X[2], 576, COL_W, 100);
    if (g_advOpen) {
        auto stepper = [&](int y, const wchar_t* label, int value, int idDn, int idUp) {
            hair(2, y);
            uiText(*g, label, (float)COL_X[2] + TRACK_X, (float)y, 170, 100, 28, I_INK);
            uiText(*g, std::to_wstring(value), (float)COL_X[2] + 258, (float)y, 96, 100, 30, I_AMBER, 2);
            float bx = (float)COL_X[2] + COL_W - 196, by = (float)y + 20;
            fillRound(*g, bx, by, 176, 60, 14, rgba(118, 118, 128, 61));
            if (hover == idDn || pressed == idDn) fillRound(*g, bx, by, 88, 60, 14, rgba(118, 118, 128, 120));
            if (hover == idUp || pressed == idUp) fillRound(*g, bx + 88, by, 88, 60, 14, rgba(118, 118, 128, 120));
            G::Pen sep(I_HAIR, 2); g->DrawLine(&sep, bx + 88, by + 14, bx + 88, by + 46);
            std::unique_ptr<G::Pen> p(iconPen(I_INK, 4));
            g->DrawLine(p.get(), bx + 32, by + 30, bx + 56, by + 30);
            g->DrawLine(p.get(), bx + 120, by + 30, bx + 144, by + 30); g->DrawLine(p.get(), bx + 132, by + 18, bx + 132, by + 42);
            widget(idDn, (int)bx - 10, y, 98, 100); widget(idUp, (int)bx + 88, y, 108, 100);
        };
        stepper(676, L"Listens on", g_oscListen.load(), W_LISTEN_DN, W_LISTEN_UP);
        stepper(776, L"Forwards to", g_oscForward.load(), W_FWD_DN, W_FWD_UP);
        if (!g_portNote.empty()) uiText(*g, g_portNote, (float)COL_X[2] + 20, 884, COL_W - 40.0f, 40, 22, I_AMBER, 0);
    }
    g.reset();
    c.upload();
    static int logged = 0;
    if (logged++ < 3) logf("settings panel drawn in %.1f ms", (nowS() - t0) * 1000);
}
static int menuWidgetAt(float px, float py) {
    for (auto& w : g_widgets) if (px >= w.rc.left && px < w.rc.right && py >= w.rc.top && py < w.rc.bottom) return w.id;
    return W_NONE;
}

// the current Windows pointer shape, drawn on black and on white to recover its alpha; drawn on black it already is the
// premultiplied colour
static const int MCUR_PX = 128;
static bool drawMousePointer(Canvas& c, HCURSOR hc, int& hotX, int& hotY) {
    ICONINFO ii{};
    if (!GetIconInfo(hc, &ii)) return false;
    hotX = (int)ii.xHotspot; hotY = (int)ii.yHotspot;
    if (ii.hbmMask) DeleteObject(ii.hbmMask);
    if (ii.hbmColor) DeleteObject(ii.hbmColor);
    std::vector<uint32_t> blk(c.w * c.h);
    RECT all{ 0, 0, c.w, c.h };
    HBRUSH bk = CreateSolidBrush(RGB(0, 0, 0)), wh = CreateSolidBrush(RGB(255, 255, 255));
    FillRect(c.dc, &all, bk);
    DrawIconEx(c.dc, 0, 0, hc, 0, 0, 0, nullptr, DI_NORMAL); GdiFlush();
    memcpy(blk.data(), c.px, blk.size() * 4);
    FillRect(c.dc, &all, wh);
    DrawIconEx(c.dc, 0, 0, hc, 0, 0, 0, nullptr, DI_NORMAL); GdiFlush();
    DeleteObject(bk); DeleteObject(wh);
    for (int i = 0; i < c.w * c.h; i++) {
        uint32_t b = blk[i], w = c.px[i];
        int a = 255 - (int)((w & 0xFF) - (b & 0xFF));
        a = a < 0 ? 0 : (a > 255 ? 255 : a);
        c.px[i] = a ? ((uint32_t)a << 24 | (b & 0x00FFFFFFu)) : 0;
    }
    c.upload();
    return true;
}
// the gaze cursor: an amber ring around an amber dot, each with a thin dark rim so it reads on white and black
static void drawCursor(Canvas& c) {
    auto g = c.begin();
    float cx = c.w / 2.0f, cy = c.h / 2.0f;
    G::Pen rim(rgba(0, 0, 0, 150), 10); g->DrawEllipse(&rim, cx - 22, cy - 22, 44.0f, 44.0f);
    G::Pen ring(I_AMBER, 6); g->DrawEllipse(&ring, cx - 22, cy - 22, 44.0f, 44.0f);
    fillCircle(*g, cx, cy, 7, rgba(0, 0, 0, 150)); fillCircle(*g, cx, cy, 5, I_AMBER);
    g.reset();
    c.upload();
}
// an eye calibration dot: a small amber centre to fixate inside a faint ring that fills green while the gaze holds still
static void drawCalDot(Canvas& c, float fill) {
    auto g = c.begin();
    float cx = c.w / 2.0f, cy = c.h / 2.0f;
    fillCircle(*g, cx, cy, 56, rgba(0, 0, 0, 110));
    G::Pen track(rgba(245, 245, 247, 150), 7); g->DrawEllipse(&track, cx - 42, cy - 42, 84.0f, 84.0f);
    float sweep = 360.0f * clampf(fill, 0, 1);
    if (sweep > 0.5f) {
        G::Pen arc(I_GREEN, 9.0f); arc.SetStartCap(G::LineCapRound); arc.SetEndCap(G::LineCapRound);
        g->DrawArc(&arc, cx - 42, cy - 42, 84.0f, 84.0f, -90.0f, sweep);
    }
    fillCircle(*g, cx, cy, 9, rgba(0, 0, 0, 200)); fillCircle(*g, cx, cy, 6, I_AMBER);
    g.reset();
    c.upload();
}

// Updates come from the GitHub releases through Velopack: an installed copy asks at start and on "Check for updates"
// and downloads a newer version in the background. Its row then turns into "Install now": SC Overlay hands the update
// to Velopack's Update.exe, saves and exits, and Update.exe swaps the files and starts it again a few seconds later,
// with SteamVR still running. Left alone, the downloaded update is applied at the next start (Velopack's auto apply in
// VelopackApp::Run). Settings and calibration live in %APPDATA%\SCOverlay, outside the swapped files. A copy that is
// not installed (a build folder) has no Update.exe one folder above the program and says so. A failed check (no
// network, GitHub down) is shown in the row and logged, and the next check tries again.
static const char* UPDATE_URL = "https://github.com/SubPhaser/SC-Overlay/releases/latest/download";
static std::mutex g_updMx;
static std::wstring g_updNext;            // the row's text from the update thread, taken over by the frame loop
static std::atomic<bool> g_updNew{ false }, g_updBusy{ false };
static std::optional<Velopack::VelopackAsset> g_updAsset;  // the downloaded release, guarded by g_updMx
static void updateSay(const std::wstring& t) { { std::lock_guard<std::mutex> lk(g_updMx); g_updNext = t; } g_updNew = true; }
static void updateCheck() {
    std::wstring up = g_root.substr(0, g_root.find_last_of(L'\\')) + L"\\Update.exe";
    if (GetFileAttributesW(up.c_str()) == INVALID_FILE_ATTRIBUTES) {
        updateSay(L"this copy is not installed");
        logf("update check: no Update.exe beside the program, not an installed copy");
        return;
    }
    if (g_updBusy.exchange(true)) return;
    updateSay(L"checking...");
    std::thread([] {
        try {
            Velopack::UpdateManager mgr(UPDATE_URL);
            std::optional<Velopack::VelopackAsset> ready = mgr.UpdatePendingRestart();
            if (!ready) {
                if (auto info = mgr.CheckForUpdates()) {
                    std::string v = info->TargetFullRelease.Version;
                    updateSay(L"downloading " + wide(v) + L"...");
                    logf("update check: %s is out, downloading", v.c_str());
                    mgr.DownloadUpdates(info.value());
                    ready = info->TargetFullRelease;
                }
            }
            if (ready) {
                { std::lock_guard<std::mutex> lk(g_updMx); g_updAsset = ready; }
                g_updReady = true;
                updateSay(wide(ready->Version) + L" is ready");
                logf("update %s downloaded: Install now in the settings, or it applies at the next start", ready->Version.c_str());
            } else {
                updateSay(L"up to date");
                logf("update check: up to date (%s)", SC_VERSION);
            }
        } catch (const std::exception& e) {
            updateSay(L"check failed, no connection?");
            logf("update check failed: %s", e.what());
        }
        g_updBusy = false;
    }).detach();
}

static bool updateInstallNow() {
    std::optional<Velopack::VelopackAsset> a;
    { std::lock_guard<std::mutex> lk(g_updMx); a = g_updAsset; }
    if (!a) return false;
    try {
        Velopack::UpdateManager mgr(UPDATE_URL);
        mgr.WaitExitThenApplyUpdates(*a, true, true);
    } catch (const std::exception& e) {
        updateSay(L"install failed, try again");
        logf("update %s: install now failed: %s", a->Version.c_str(), e.what());
        return false;
    }
    logf("update %s: installing now, SC Overlay exits and comes back by itself", a->Version.c_str());
    return true;
}

// ---------------------------------------------------------------- overlays
struct Ov {
    vr::VROverlayHandle_t h = vr::k_ulOverlayHandleInvalid;
    M34 pose = ident(); float w = 1.0f; float aspect = 9.0f / 16.0f; bool shown = false; float curve = 0.0f;
    float hgt() const { return w * aspect; }
    float radius() const { return w / (2 * 3.14159265f * curve); }
};
static Ov g_desk, g_keyb, g_cursor, g_wrist, g_gear, g_lock, g_menu, g_mouse, g_cal, g_ring, g_guide;
enum { P_NONE = -1, P_DESK, P_KEYB, P_WRIST, P_GEAR, P_MENU, P_LOCK };

static void ovCreate(Ov& o, const char* key, const char* name, uint32_t sort) {
    auto e = vr::VROverlay()->CreateOverlay(key, name, &o.h);
    if (e != vr::VROverlayError_None) fail("CreateOverlay %s: %s", key, vr::VROverlay()->GetOverlayErrorNameFromEnum(e));
    vr::VROverlay()->SetOverlaySortOrder(o.h, sort);
}
static void ovShow(Ov& o, bool s) {
    if (s == o.shown) return;
    o.shown = s;
    if (s) vr::VROverlay()->ShowOverlay(o.h); else vr::VROverlay()->HideOverlay(o.h);
}
static void ovPlace(Ov& o) {
    vr::VROverlay()->SetOverlayWidthInMeters(o.h, o.w);
    vr::VROverlay()->SetOverlayTransformAbsolute(o.h, vr::TrackingUniverseStanding, &o.pose);
}
static M34 rotY(float a) { M34 m = ident(); m.m[0][0] = std::cos(a); m.m[0][2] = std::sin(a); m.m[2][0] = -std::sin(a); m.m[2][2] = std::cos(a); return m; }
// a pose on a panel's surface at arc length lx, height ly, zoff toward the viewer; a curved panel bends toward +Z
// around a vertical axis at (0, 0, radius), and its centre stays on the panel's own pose
static M34 onSurface(const Ov& o, float lx, float ly, float zoff) {
    if (o.curve < 1e-4f) return mul(o.pose, translate(lx, ly, zoff));
    float R = o.radius(), phi = lx / R;
    return mul(o.pose, mul(translate(R * std::sin(phi), ly, R - R * std::cos(phi)), mul(rotY(-phi), translate(0, 0, zoff))));
}
static bool rayHit(const Ov& o, V3 org, V3 dir, float margin, float& lx, float& ly, float& t) {
    if (o.curve >= 1e-4f) {
        M34 inv = rinv(o.pose);
        V3 lo = col(mul(inv, translate(org.x, org.y, org.z)), 3), ld = xdir(inv, dir);
        float R = o.radius(), qa = ld.x * ld.x + ld.z * ld.z, qb = 2 * (lo.x * ld.x + (lo.z - R) * ld.z);
        float qc = lo.x * lo.x + (lo.z - R) * (lo.z - R) - R * R, disc = qb * qb - 4 * qa * qc;
        if (qa < 1e-8f || disc < 0) return false;
        float sq = std::sqrt(disc), ts[2] = { (-qb - sq) / (2 * qa), (-qb + sq) / (2 * qa) };
        for (float tt : ts) {
            if (tt <= 0) continue;
            V3 p = lo + ld * tt;
            if (p.z >= R) continue;  // the far half of the circle is no part of the panel
            t = tt; lx = std::atan2(p.x, R - p.z) * R; ly = p.y;
            return std::fabs(lx) <= o.w / 2 + margin && std::fabs(ly) <= o.hgt() / 2 + margin;
        }
        return false;
    }
    V3 n = col(o.pose, 2), c = col(o.pose, 3);
    float den = dot(dir, n);
    if (std::fabs(den) < 1e-5f) return false;
    t = dot(c - org, n) / den;
    if (t <= 0) return false;
    V3 rel = org + dir * t - c;
    lx = dot(rel, col(o.pose, 0)); ly = dot(rel, col(o.pose, 1));
    return std::fabs(lx) <= o.w / 2 + margin && std::fabs(ly) <= o.hgt() / 2 + margin;
}
// the keyboard hangs from the desktop's bottom edge, its far edge at the hinge, tilted toward the user
static const float KB_TILT = 40.0f;
// the watch spot in the left controller's tip pose (x right, y up, -z forward): left of and behind the grip
static const float WRIST_POS[3] = { -0.035f, -0.015f, 0.13f };
static const float TRIG_ON = 0.5f, TRIG_OFF = 0.4f;  // the Index trigger's pull that clicks and that lets go
// the keyboard, and the settings panel in its place, hang under the desktop. A panel stays flat; on a curved desktop
// its hinge moves forward until its back corners meet the screen's bent bottom edge, so no part of it sits behind it
static void placeUnderDesk(Ov& o) {
    float fwd = 0;
    if (g_desk.curve >= 1e-4f) { float R = g_desk.radius(), x = std::min(o.w / 2, R); fwd = R - std::sqrt(R * R - x * x) + 0.005f; }
    o.pose = mul(g_desk.pose, mul(translate(0, -(g_desk.hgt() / 2 + 0.015f), fwd), mul(rotX(-KB_TILT * DEG), translate(0, -o.hgt() / 2, 0))));
}
// opening and closing are fades of the overlays' alphas (no redraw): deskF for the desktop and everything on it,
// menuF for the settings panel, which the keyboard gives way to
static float easeOut(float t) { t = clampf(t, 0, 1); return 1 - (1 - t) * (1 - t) * (1 - t); }
static void applyAlphas(float deskF, float menuF) {
    float d = easeOut(deskF), m = easeOut(menuF);
    vr::VROverlay()->SetOverlayAlpha(g_desk.h, g_cfg.desk.alpha * d);
    vr::VROverlay()->SetOverlayAlpha(g_keyb.h, g_cfg.desk.alpha * d * (1 - m));
    vr::VROverlay()->SetOverlayAlpha(g_menu.h, d * m);
    vr::VROverlay()->SetOverlayAlpha(g_gear.h, d);
    vr::VROverlay()->SetOverlayAlpha(g_lock.h, d);
}
// the head's view frame without roll: at the head, facing where it looks (pitch included), its x axis level
static M34 yawFrame(const M34& hmd) {
    V3 z = norm(col(hmd, 2));
    V3 x = cross(v3(0, 1, 0), z);
    if (len(x) < 0.1f) x = col(hmd, 0);  // straight up or down: the head's own right
    x = norm(x);
    return fromAxes(x, norm(cross(z, x)), z, col(hmd, 3));
}
static M34 openPose(const M34& hmd) {
    return g_cfg.hasRel ? mul(yawFrame(hmd), g_cfg.relHead) : placeInFront(hmd, 0.9f, -0.12f, 0);
}
static bool outOfView(const M34& hmd, const Ov& o) {
    V3 f = col(hmd, 2) * -1.0f; f.y = 0; f = norm(f);
    V3 d = col(o.pose, 3) - col(hmd, 3); float dist = len(d); d.y = 0; d = norm(d);
    return dist > 3.5f || dot(f, d) < std::cos(70 * DEG);
}

// ---------------------------------------------------------------- --preview
// Every panel drawn once, without SteamVR, into %APPDATA%\SCOverlay\preview: each as its own PNG, and sheet.png with all
// of them over a dark room-like backdrop, to judge the look on a monitor before it goes into the headset.
static void savePng(G::Bitmap* b, const std::wstring& path) {
    UINT n = 0, size = 0; G::GetImageEncodersSize(&n, &size);
    std::vector<uint8_t> buf(size); auto* enc = (G::ImageCodecInfo*)buf.data(); G::GetImageEncoders(n, size, enc);
    for (UINT i = 0; i < n; i++)
        if (wcscmp(enc[i].MimeType, L"image/png") == 0) {
            if (b->Save(path.c_str(), &enc[i].Clsid, nullptr) != G::Ok) fail("cannot write a preview picture");
            return;
        }
    fail("no PNG encoder");
}
static void previewPanels() {
    std::wstring dir = g_data + L"\\preview";
    CreateDirectoryW(dir.c_str(), nullptr);
    g_oscListen = 9025; g_oscForward = 9015; g_eyeState = 1; g_faceState = 1; g_advOpen = true;
    g_mons = listMonitors(); g_monShown = pickMonitor(g_mons); grabThumbs();
    buildKeys(); checkLayout();
    Canvas kb, kbFn, menu, menuNoEyes, gear, lockOn, lockOff, palm, ring, cursor, dot, guide;
    kb.create(KB_W, KB_H_FN); drawKeyboard(kb, 24, 26);  // one key looked at, one pressed into its well
    g_fnRow = true; placeKeys(); kbFn.create(KB_W, KB_H_FN); drawKeyboard(kbFn, 3, -1); g_fnRow = false; placeKeys();
    menu.create(MENU_W, MENU_H); drawMenu(menu, W_CAL, W_NONE, -1, 9);
    g_eyeState = 0; g_faceState = 0; g_advOpen = false;
    g_recording = true; g_recWhich = 1; g_recMask = btnBit(0, B_TRIGGER) | btnBit(1, B_A); g_cfg.openWith = OPEN_BOTH;  // the second panel records the switch
    menuNoEyes.create(MENU_W, MENU_H); drawMenu(menuNoEyes, W_MON0, W_NONE, -1, 9);
    gear.create(GEAR_PX, GEAR_PX); drawGear(gear, false, false);
    lockOn.create(GEAR_PX, GEAR_PX); drawLock(lockOn, false, true); lockOff.create(GEAR_PX, GEAR_PX); drawLock(lockOff, false, false);
    palm.create(128, 128); drawPalm(palm, 0.65f);
    ring.create(96, 96); drawRing(ring, 0.6f);
    cursor.create(64, 64); drawCursor(cursor);
    dot.create(128, 128); drawCalDot(dot, 0.6f);
    guide.create(GUIDE_W, GUIDE_H); drawGuide(guide, CAL_TITLE, CAL_TEXT);
    struct Item { Canvas* c; const wchar_t* name; } items[] = { { &kb, L"keyboard" }, { &kbFn, L"keyboard-fn" }, { &menu, L"settings" }, { &menuNoEyes, L"settings-no-eye-data" },
        { &gear, L"gear" }, { &lockOn, L"lock-locked" }, { &lockOff, L"lock-movable" }, { &palm, L"palm" }, { &ring, L"combo-ring" }, { &cursor, L"cursor" }, { &dot, L"calibration-dot" }, { &guide, L"calibration-guide" } };
    for (auto& it : items) savePng(it.c->gb, dir + L"\\" + it.name + L".png");
    // the sheet: the panels as they hang in VR, over a dark gradient standing in for a room
    G::Bitmap sheet(3800, 2400, PixelFormat32bppARGB);
    {
        G::Graphics g(&sheet); g.SetSmoothingMode(G::SmoothingModeAntiAlias); g.SetInterpolationMode(G::InterpolationModeHighQualityBicubic);
        G::LinearGradientBrush bg(G::PointF(0, 0), G::PointF(0, 2400), rgba(70, 82, 96), rgba(18, 20, 24));
        g.FillRectangle(&bg, 0, 0, 3800, 2400);
        g.DrawImage(menu.gb, 100, 100, MENU_W, MENU_H);
        g.DrawImage(menuNoEyes.gb, 1950, 100, MENU_W, MENU_H);
        g.DrawImage(kb.gb, G::RectF(100, 1200, KB_W, KB_H), 0, 0, KB_W, KB_H, G::UnitPixel);
        g.DrawImage(kbFn.gb, G::RectF(100, 1760, KB_W, KB_H_FN), 0, 0, KB_W, KB_H_FN, G::UnitPixel);
        g.DrawImage(gear.gb, 1700, 1200, GEAR_PX, GEAR_PX);
        g.DrawImage(lockOff.gb, 1810, 1200, GEAR_PX, GEAR_PX); g.DrawImage(lockOn.gb, 1920, 1200, GEAR_PX, GEAR_PX);
        g.DrawImage(palm.gb, 1700, 1400, 256, 256);
        // the ring overlay where it hangs over the recording panel (0.035 m on the 0.9 m panel)
        { float rp = 0.035f / MENU_WIDTH_M * MENU_W; g.DrawImage(ring.gb, 1950 + g_ringPx[0] - rp / 2, 100 + g_ringPx[1] - rp / 2, rp, rp); }
        g.DrawImage(cursor.gb, 2650, 1400, 128, 128);
        g.DrawImage(dot.gb, 2900, 1400, 256, 256);
        // the calibration's guide panel with its ring
        g.DrawImage(guide.gb, 2000, 1800, GUIDE_W, GUIDE_H);
        { float rp = 0.035f / 0.36f * GUIDE_W, rx = GUIDE_W - 0.045f / 0.36f * GUIDE_W; g.DrawImage(ring.gb, 2000 + rx - rp / 2, 1800 + GUIDE_H / 2.0f - rp / 2, rp, rp); }
    }
    savePng(&sheet, dir + L"\\sheet.png");
    logf("preview pictures written to %s", utf8(dir).c_str());
}

// ---------------------------------------------------------------- main
int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    wchar_t exe[MAX_PATH]; GetModuleFileNameW(nullptr, exe, MAX_PATH);
    std::wstring bin(exe); bin = bin.substr(0, bin.find_last_of(L'\\'));
    g_root = bin.substr(0, bin.find_last_of(L'\\'));
    g_data = knownFolder(FOLDERID_RoamingAppData, "AppData") + L"\\SCOverlay";
    if (!CreateDirectoryW(g_data.c_str(), nullptr) && GetLastError() != ERROR_ALREADY_EXISTS) ExitProcess(1);
    const wchar_t* cmd = GetCommandLineW();
    bool restoreMode = wcsstr(cmd, L"--restore") != nullptr, registerMode = wcsstr(cmd, L"--register") != nullptr;
    // a restore, a registration, an installer step or --preview adds to the log of the last run instead of wiping it
    bool oneStep = restoreMode || registerMode || wcsstr(cmd, L"--veloapp-") != nullptr || wcsstr(cmd, L"--preview") != nullptr;
    std::wstring logPath = g_data + L"\\scoverlay.log";
    if (!oneStep) {
        // the one running copy owns the log: a second start only adds a line to it and exits, before touching anything
        HANDLE mx = CreateMutexW(nullptr, TRUE, L"Local\\sc_overlay");
        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            g_log = _wfsopen(logPath.c_str(), L"a", _SH_DENYNO); logf("another SC Overlay is already running, this one exits"); return 0;
        }
        (void)mx;
        // a normal start keeps the last run's log as scoverlay.prev.log, so a crash's log survives the restart after it
        MoveFileExW(logPath.c_str(), (g_data + L"\\scoverlay.prev.log").c_str(), MOVEFILE_REPLACE_EXISTING);
    }
    g_log = _wfsopen(logPath.c_str(), oneStep ? L"a" : L"w", _SH_DENYNO);
    if (oneStep) loadConfig();  // only for the user's "Send error reports" choice, should one of these steps fail
    Velopack::VelopackApp::Build().OnAfterInstall(onInstalled).OnBeforeUninstall(onUninstalling).Run();
    if (restoreMode) { logf("--restore"); restoreAll(); return 0; }
    if (registerMode) { logf("--register"); registerApp(); return 0; }
    SetUnhandledExceptionFilter(crashFilter);
    loadConfig();
    loadEyeCal(); fitGaze();
    loadRestore();
    G::GdiplusStartupInput gsi; ULONG_PTR gdipToken = 0;
    if (G::GdiplusStartup(&gdipToken, &gsi, nullptr) != G::Ok) fail("GDI+ did not start");
    if (wcsstr(GetCommandLineW(), L"--preview")) { previewPanels(); return 0; }

    vr::EVRInitError ie = vr::VRInitError_None;
    vr::VR_Init(&ie, vr::VRApplication_Overlay);
    if (ie != vr::VRInitError_None) fail("SteamVR is not reachable: %s", vr::VR_GetVRInitErrorAsEnglishDescription(ie));
    g_vrUp = true;

    std::string manifest = utf8(g_root + L"\\scoverlay.vrmanifest"), actions = utf8(g_root + L"\\input\\actions.json");
    auto ae = vr::VRApplications()->AddApplicationManifest(manifest.c_str(), false);
    if (ae != vr::VRApplicationError_None) fail("AddApplicationManifest: %s", vr::VRApplications()->GetApplicationsErrorNameFromEnum(ae));
    ae = vr::VRApplications()->SetApplicationAutoLaunch(APP_KEY, true);
    if (ae != vr::VRApplicationError_None) fail("SetApplicationAutoLaunch: %s", vr::VRApplications()->GetApplicationsErrorNameFromEnum(ae));
    if (!vr::VRApplications()->GetApplicationAutoLaunch(APP_KEY)) fail("SteamVR did not keep auto-launch for %s", APP_KEY);
    logf("auto-launch with SteamVR: on");
    ae = vr::VRApplications()->IdentifyApplication(GetCurrentProcessId(), APP_KEY);
    logf("identify as %s: %s", APP_KEY, vr::VRApplications()->GetApplicationsErrorNameFromEnum(ae));

    auto ine = vr::VRInput()->SetActionManifestPath(actions.c_str());
    if (ine != vr::VRInputError_None) fail("SetActionManifestPath error %d", (int)ine);
    vr::VRActionSetHandle_t setMain; vr::VRActionHandle_t aClick, aTrigVal, aRClick, aGrab, aStick, aPointer, aHaptic, aBtnA, aBtnB, aBtnPad;
    vr::VRInputValueHandle_t hand[2];
    auto act = [](const char* n, vr::VRActionHandle_t& h) { if (vr::VRInput()->GetActionHandle(n, &h) != vr::VRInputError_None) fail("action %s missing", n); };
    if (vr::VRInput()->GetActionSetHandle("/actions/main", &setMain) != vr::VRInputError_None) fail("action set /actions/main missing");
    act("/actions/main/in/click", aClick); act("/actions/main/in/trigger_value", aTrigVal); act("/actions/main/in/grab", aGrab);
    act("/actions/main/in/stick", aStick); act("/actions/main/in/pointer", aPointer); act("/actions/main/out/haptic", aHaptic); act("/actions/main/in/rclick", aRClick);
    act("/actions/main/in/btn_a", aBtnA); act("/actions/main/in/btn_b", aBtnB); act("/actions/main/in/btn_pad", aBtnPad);
    vr::VRActionHandle_t aSkel[2];  // the tracked hands' fingers, for the open palm check
    act("/actions/main/in/skel_left", aSkel[0]); act("/actions/main/in/skel_right", aSkel[1]);
    vr::VRActionHandle_t aGaze; act("/actions/main/in/gaze", aGaze);  // SteamVR's own eye input (bindings_<HMD type>.json)
    vr::VRInput()->GetInputSourceHandle("/user/hand/left", &hand[0]);
    vr::VRInput()->GetInputSourceHandle("/user/hand/right", &hand[1]);

    d3dInit();
    ovCreate(g_desk, "sc.overlay.desk", "SC Overlay", 0);
    g_notifyOv = g_desk.h;
    ovCreate(g_keyb, "sc.overlay.keyb", "SC Overlay keyboard", 2);
    ovCreate(g_wrist, "sc.overlay.wrist", "SC Overlay wrist", 3);
    ovCreate(g_gear, "sc.overlay.gear", "SC Overlay gear", 3);
    ovCreate(g_lock, "sc.overlay.lock", "SC Overlay move lock", 3);
    ovCreate(g_menu, "sc.overlay.menu", "SC Overlay menu", 3);
    ovCreate(g_cursor, "sc.overlay.cursor", "SC Overlay cursor", 10);
    ovCreate(g_mouse, "sc.overlay.mouse", "SC Overlay mouse pointer", 11);
    ovCreate(g_cal, "sc.overlay.cal", "SC Overlay eye calibration", 12);
    ovCreate(g_ring, "sc.overlay.ring", "SC Overlay combo countdown", 13);
    ovCreate(g_guide, "sc.overlay.guide", "SC Overlay guide", 12);

    buildKeys(); checkLayout();
    buildClick();
    Canvas cKeyb, cPalm, cRing, cCursor, cGear, cLock, cMenu, cMouse, cCal, cGuide;
    cCal.create(128, 128); g_cal.aspect = 1;
    cMouse.create(MCUR_PX, MCUR_PX); g_mouse.aspect = 1;
    HCURSOR lastHc = nullptr; int hotX = 0, hotY = 0;
    cGear.create(GEAR_PX, GEAR_PX); cMenu.create(MENU_W, MENU_H);
    cLock.create(GEAR_PX, GEAR_PX); g_lock.aspect = 1; g_lock.w = 0.05f;
    g_gear.aspect = 1; g_gear.w = 0.05f; g_menu.aspect = (float)MENU_H / MENU_W; g_menu.w = MENU_WIDTH_M;
    cKeyb.create(KB_W, KB_H_FN); cPalm.create(128, 128); cRing.create(96, 96); cCursor.create(64, 64);
    g_ring.aspect = 1; g_ring.w = 0.035f;
    cGuide.create(GUIDE_W, GUIDE_H); g_guide.aspect = (float)GUIDE_H / GUIDE_W; g_guide.w = 0.36f;
    for (Ov* o : { &g_keyb, &g_wrist, &g_gear, &g_lock, &g_menu, &g_cursor, &g_mouse, &g_cal, &g_ring, &g_guide })
        vr::VROverlay()->SetOverlayFlag(o->h, vr::VROverlayFlags_IsPremultiplied, true);
    g_keyb.aspect = 0; g_wrist.aspect = 1;  // the keyboard's aspect and texture bounds are set at its first drawing g_cursor.aspect = 1;
    g_wrist.w = 0.045f;
    drawCursor(cCursor); setTex(g_cursor.h, cCursor.tex);
    vr::VROverlay()->SetOverlayWidthInMeters(g_cursor.h, 0.012f);

    g_desk.pose = g_cfg.desk.pose; g_desk.w = g_cfg.desk.width;
    applyAlphas(0, 0);
    g_desk.curve = g_cfg.desk.curve; vr::VROverlay()->SetOverlayCurvature(g_desk.h, g_desk.curve);

    HANDLE hookReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    std::thread hookT(hookThread, hookReady);
    WaitForSingleObject(hookReady, 5000);
    {   // overlay global input priority (what keeps the sticks and triggers away from VRChat while he looks at a panel)
        // is SteamVR's developer setting "Experimental overlay input overrides" (steamvr/globalActionSetPriority), off
        // by default; without it VRChat walks while the stick scrolls
        ensureBool("steamvr", "globalActionSetPriority", "global_priority_user");
    }
    {   // Steam Link sends eye data over OSC only with these on
        bool a = ensureBool("driver_vrlink", "useOSC", "steamlink_use_osc_user");
        bool b = ensureBool("driver_vrlink", "shareEyeTrackingData", "steamlink_share_eye_user");
        if (a || b) {
            vr::VRNotificationId id;
            vr::VRNotifications()->CreateNotification(g_desk.h, 0, vr::EVRNotificationType_Transient,
                "SC Overlay turned on Steam Link's eye tracking sharing (OSC)", vr::EVRNotificationStyle_None, nullptr, &id);
        }
    }
    oscSetup();
    std::thread osc(oscThread);

    float hz = vr::VRSystem()->GetFloatTrackedDeviceProperty(vr::k_unTrackedDeviceIndex_Hmd, vr::Prop_DisplayFrequency_Float);
    if (!(hz > 30 && hz < 400)) hz = 90;
    HANDLE timer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
    if (!timer) fail("CreateWaitableTimerEx failed (%lu)", GetLastError());
    logf("running at %.0f Hz", hz);
    updateCheck();  // an installed copy looks for a newer release once at every start

    OneEuro fx, fy;
    int lastPanel = P_NONE, hoverKey = -1;
    bool keybDirty = true, wristDirty = true;
    bool lastMouseMode = false;
    int menuHover = W_NONE, menuRow = 0, menuPressed = W_NONE; double menuPressedUntil = 0; float menuVal0 = 0;
    float deskFade = 0, menuFade = 0; bool fadeDirty = true;  // 0..1 while opening or closing, see applyAlphas
    int portHeld = W_NONE, portHand = -1; double portRepeatAt = 0;  // a held port button repeats
    double eyeMissingSince = -1, monCheckAt = 0; bool autoCalDone = false; bool eyeHintShown = false; uint64_t lastFwd = 0;
    bool menuOpen = false, gearHover = false, gearDirty = true, lockHover = false, lockDirty = true, menuDirty = true; int menuHand = -1; float menuHead0 = 0;
    bool hot = false; int hotFrames = 0;
    bool prevClick[2] = {}, prevGrab[2] = {}, prevR[2] = {}, consumed[2] = {};
    double palmOpenT = -10;  // last show by the palm button
    bool ctrlMode = false;  // the controllers point instead of the eyes
    int activeHand = 1;     // in controller mode: the hand whose trigger was pulled last
    bool handTracked[2] = {}, vdHand[2] = {}, ctrlHeld[2] = {}; double typeCheckAt = 0;  // a hand seen by the headset's cameras, no controller
    struct Pinch { bool on = false, scrolling = false, dragging = false; double t0 = 0; float startY = 0, lastY = 0, lastFY = 0, lx = 0, ly = 0; } pinch[2];
    OneEuro scrollF[2];  // the pinch-scroll hand height, smoothed (see the scroll below)
    float glideV = 0, glideAcc = 0;  // wheel units per second after a pinch swipe lets go, and its fraction
    double riseT[2 * B_PER_HAND]; for (double& r : riseT) r = -10;
    double comboFiredT = -10; bool prevBtn[2 * B_PER_HAND] = {}, fourFired = false, seenIdle = false;
    // recording the show/hide combo (settings: BUTTON COMBOS > Show / hide desktop > Change)
    double recLastT = -1, recStartT = 0, comboNoteUntil = 0; bool recPrev[2 * B_PER_HAND] = {}, recSwallow = false; float recRing = -1;
    bool openedOnce = false;  // the first good head pose places the desktop
    bool swLate = false; bool swOn = false, swSpoiled = false;  // the eyes/controller switch combo is down; it switches when let go unspoiled
    // the grabbed panel's smoothing: centre x y z in metres (min cutoff 1 Hz, beta 10 per m/s), facing x y z (beta 4)
    OneEuro grabF[6];
    bool trigHeld[2] = {};  // the Index trigger's click state, from its pull
    for (int i = 0; i < 6; i++) { grabF[i].minCut = 1.0f; grabF[i].beta = i < 3 ? 10.0f : 4.0f; }
    M34 preGrab = ident(); double preGrabT = -10; double gripAt[2] = { -1, -1 };  // when a grip went down on a panel   // the desktop before the last grab, for undoing a chord's grab
    const double CHORD_S = 0.12;
    struct Pending { int hand = -1; double t = 0; float lx = 0, ly = 0; } pend;  // a desktop press waiting for its chord partner
    struct Grab { int panel = P_NONE; M34 off = ident(); } grab[2];
    struct Mouse { bool down = false; int hand = -1; bool dragging = false; bool headDrag = false; float hx0 = 0, hy0 = 0; float plx = 0, ply = 0; int px = 0, py = 0;
                   double lastT = -10; float lastLx = 0, lastLy = 0; int lastPx = 0, lastPy = 0; int hoverPx = -9999, hoverPy = -9999; } ms;
    int heldKey = -1, heldHand = -1; double keyRepeatAt = 0;
    float wheelAcc = 0, hwheelAcc = 0;
    float palmDwell = 0; bool palmDone = false; double palmSeenT = -10;  // the palm watch's gaze ring
    int wristHand = 0; bool wristPalm = false;  // where the watch is: which hand, on an open palm or a controller wrist
    bool wristVis = false, eyeOk = false; double statusAt = 0; uint64_t lastCount = 0;
    double lastT = nowS();
    bool configDirty = false;

    auto headOnDesk = [&](const M34& hmd, float& hx, float& hy) {
        float tt; return rayHit(g_desk, col(hmd, 3), norm(col(hmd, 2) * -1.0f), 100.0f, hx, hy, tt);
    };
    // a press aimed by the eyes is dragged by the head from here on
    auto beginHeadDrag = [&](bool byEye, bool hmdOk, const M34& hmd) {
        ms.headDrag = byEye && hmdOk && headOnDesk(hmd, ms.hx0, ms.hy0);
    };
    bool configDirtyEarly = false;  // set by menuPress, merged into configDirty below
    auto menuPress = [&](int id) {
        if (id >= W_MON0) {
            int i = id - W_MON0;
            if (i < (int)g_mons.size()) { g_cfg.monitorId = g_mons[i].id; configDirtyEarly = true; capStop(); g_cap.nextTry = 0; logf("monitor chosen: %s", utf8(g_mons[i].name).c_str()); }
        } else if (id == W_UPDATE) { if (!g_updReady) updateCheck(); else if (updateInstallNow()) g_run = false; }
        else if (id == W_REPORTS) { g_cfg.sendErrors = !g_cfg.sendErrors; g_sendErrors = g_cfg.sendErrors; configDirtyEarly = true; logf(g_cfg.sendErrors ? "error reports on" : "error reports off"); }
        else if (id == W_ADV) g_advOpen = !g_advOpen;
        else if (id >= W_OPEN0 && id <= W_OPEN2) {
            g_cfg.openWith = id - W_OPEN0; configDirtyEarly = true;
            logf("shown and hidden by: %s", g_cfg.openWith == OPEN_WRIST ? "wrist look" : g_cfg.openWith == OPEN_BOTH ? "wrist look and the combo" : "the combo");
        } else if (id == W_COMBO || id == W_SWITCH) {
            // buttons held while Change is clicked (its own trigger) count only after they are let go
            g_recording = true; g_recWhich = id == W_SWITCH; g_recMask = 0; recLastT = -1; recStartT = nowS(); recRing = -1;
            for (bool& b : recPrev) b = true;
            logf(g_recWhich ? "recording the eyes/controller switch" : "recording the show/hide combo");
        }
        else if (id == W_LISTEN_DN || id == W_LISTEN_UP) {
            int d = id == W_LISTEN_UP ? 1 : -1, p = g_oscListen + d;
            while (p == g_oscForward || p == 9016) p += d;
            g_portNote = oscListenOn(p) ? L"" : L"Port " + std::to_wstring(p) + L" is taken or not allowed";
        } else if (id == W_FWD_DN || id == W_FWD_UP) {
            int d = id == W_FWD_UP ? 1 : -1, p = g_oscForward + d;
            if (p == g_oscListen) p += d;
            g_portNote = oscForwardTo(p) ? L"" : L"Port " + std::to_wstring(p) + L" is not allowed";
        }
    };
    auto haptic = [&](int h) { vr::VRInput()->TriggerHapticVibrationAction(aHaptic, 0, 0.02f, 180, 0.35f, hand[h]); };
    auto keyTick = [&](int h) { vr::VRInput()->TriggerHapticVibrationAction(aHaptic, 0, 0.012f, 320, 0.6f, hand[h]); };
    int pressedKey = -1; double pressedUntil = 0;
    // eye calibration: nine dots on the desktop itself (fractions of its width and height from the centre, centre
    // first, then around from the top left), where he really looks; the gaze is recorded around each trigger pull and a
    // gain and offset per axis are fitted from the raw gaze angles against the dots' angles in the head's view
    static const float CAL_PTS[9][2] = { { 0, 0 }, { -0.42f, 0.4f }, { 0, 0.4f }, { 0.42f, 0.4f }, { 0.42f, 0 },
                                         { 0.42f, -0.4f }, { 0, -0.4f }, { -0.42f, -0.4f }, { -0.42f, 0 } };
    const int CAL_N = 9;
    // per gaze sample: the raw gaze and the dot as angles in the head's view (degrees), and where the raw gaze hit the desktop
    struct GazeSample { double t; float yaw, pit, tyaw, tpit; bool hit; float hx, hy; };
    struct Calib { int step = -1; double introT = -1, dotT = 0, steadyT = 0; float fillShown = -1; double lastT = -1; std::vector<GazeSample> buf; float raw[9][2] = {}, tgt[9][2] = {}; } cal;
    auto calDot = [&](float& lx, float& ly) { lx = CAL_PTS[cal.step][0] * g_desk.w; ly = CAL_PTS[cal.step][1] * g_desk.hgt(); };
    auto calPlace = [&]() {
        float lx, ly; calDot(lx, ly);
        g_cal.w = 0.035f; g_cal.pose = onSurface(g_desk, lx, ly, 0.004f); ovPlace(g_cal);
        drawCalDot(cCal, 0); setTex(g_cal.h, cCal.tex);
        cal.dotT = cal.steadyT = nowS(); cal.fillShown = 0;
    };
    auto calStop = [&](const char* why) { if (why) logf("%s", why); cal.step = -1; cal.introT = -1; ovShow(g_cal, false); ovShow(g_guide, false); menuDirty = true; };
    auto calFinish = [&]() {
        CalRun r; SYSTEMTIME st; GetLocalTime(&st);
        char when[32]; snprintf(when, sizeof when, "%04d-%02d-%02d %02d:%02d:%02d", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
        r.when = when;
        for (int i = 0; i < CAL_N; i++) r.dots.push_back({ cal.tgt[i][0], cal.tgt[i][1], cal.raw[i][0], cal.raw[i][1] });
        g_calRuns.push_back(r);
        while (g_calRuns.size() > CAL_KEEP) g_calRuns.erase(g_calRuns.begin());
        saveEyeCal(); fitGaze();
        playClick(); haptic(0); haptic(1);
        calStop(nullptr);
    };
    auto deskPixel = [&](float lx, float ly, int& x, int& y) {
        RECT r = g_cap.desc.DesktopCoordinates;
        float u = clampf(lx / g_desk.w + 0.5f, 0, 1), v = clampf(0.5f - ly / g_desk.hgt(), 0, 1);
        x = r.left + (int)std::lround(u * (r.right - r.left - 1));
        y = r.top + (int)std::lround(v * (r.bottom - r.top - 1));
    };

    while (g_run) {
        LARGE_INTEGER due; due.QuadPart = -(LONGLONG)(1e7 / hz);
        SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE);

        vr::VREvent_t ev;
        while (vr::VRSystem()->PollNextEvent(&ev, sizeof ev))
            if (ev.eventType == vr::VREvent_Quit) { logf("SteamVR is quitting"); vr::VRSystem()->AcknowledgeQuit_Exiting(); g_run = false; }
        if (!g_run) break;

        double t = nowS(); float dt = (float)clampf((float)(t - lastT), 0.001f, 0.1f); lastT = t;

        vr::TrackedDevicePose_t hp;
        vr::VRSystem()->GetDeviceToAbsoluteTrackingPose(vr::TrackingUniverseStanding, 0, &hp, 1);
        bool hmdOk = hp.bPoseIsValid && hp.eTrackingResult == vr::TrackingResult_Running_OK;
        M34 hmd = hp.mDeviceToAbsoluteTracking;

        if (hmdOk && !openedOnce) {
            // a desktop placed before rel_head existed keeps its spot: its pose around this head becomes rel_head
            if (!g_cfg.hasRel && g_cfg.desk.placed) { g_cfg.relHead = mul(rinv(yawFrame(hmd)), g_desk.pose); g_cfg.hasRel = true; }
            g_desk.pose = openPose(hmd); g_cfg.desk.placed = true; openedOnce = true; configDirty = true;
            logf("desk opened where the head looks");
        }

        // desktop image
        bool vis = g_cfg.visible;
        if (vis && capFrame()) {
            setTex(g_desk.h, g_cap.tex);
            g_desk.aspect = (float)g_cap.h / g_cap.w;
        }

        // input (the priority decided from last frame's gaze)
        vr::VRActiveActionSet_t as{}; as.ulActionSet = setMain;
        as.nPriority = hot ? vr::k_nActionSetOverlayGlobalPriorityMin + 16 : 0;
        vr::VRInput()->UpdateActionState(&as, sizeof as, 1);
        bool click[2], rclk[2], grb[2], bA[2], bB[2], bPad[2]; float sx[2], sy[2]; bool poseOk[2]; M34 hpose[2];
        for (int h = 0; h < 2; h++) {
            vr::InputDigitalActionData_t d{}; vr::InputAnalogActionData_t a{}; vr::InputPoseActionData_t p{};
            vr::VRInput()->GetDigitalActionData(aClick, &d, sizeof d, hand[h]); click[h] = d.bActive && d.bState;
            // Index: the trigger clicks at half its pull (its own click sits at the very end), let go below 0.4 so it never
            // flickers; Touch keeps the trigger's click
            vr::VRInput()->GetAnalogActionData(aTrigVal, &a, sizeof a, hand[h]);
            if (a.bActive) { trigHeld[h] = a.x >= (trigHeld[h] ? TRIG_OFF : TRIG_ON); click[h] = trigHeld[h]; }
            vr::VRInput()->GetDigitalActionData(aGrab, &d, sizeof d, hand[h]); grb[h] = d.bActive && d.bState;
            vr::VRInput()->GetDigitalActionData(aRClick, &d, sizeof d, hand[h]); rclk[h] = d.bActive && d.bState;
            vr::VRInput()->GetDigitalActionData(aBtnA, &d, sizeof d, hand[h]); bA[h] = d.bActive && d.bState;
            vr::VRInput()->GetDigitalActionData(aBtnB, &d, sizeof d, hand[h]); bB[h] = d.bActive && d.bState;
            vr::VRInput()->GetDigitalActionData(aBtnPad, &d, sizeof d, hand[h]); bPad[h] = d.bActive && d.bState;
            vr::VRInput()->GetAnalogActionData(aStick, &a, sizeof a, hand[h]);
            sx[h] = a.bActive ? a.x : 0; sy[h] = a.bActive ? a.y : 0;
            vr::VRInput()->GetPoseActionDataForNextFrame(aPointer, vr::TrackingUniverseStanding, &p, sizeof p, hand[h]);
            poseOk[h] = p.bActive && p.pose.bPoseIsValid; hpose[h] = p.pose.mDeviceToAbsoluteTracking;
        }

        bool btn[2 * B_PER_HAND];
        for (int h = 0; h < 2; h++) {
            bool* b = btn + h * B_PER_HAND;
            b[B_TRIGGER] = click[h]; b[B_GRIP] = grb[h]; b[B_A] = bA[h]; b[B_B] = bB[h]; b[B_STICK] = rclk[h]; b[B_PAD] = bPad[h];
        }
        if (g_recording && (!menuOpen || !vis)) { g_recording = false; menuDirty = true; logf("combo recording canceled: the settings closed"); }
        if (g_recording) {
            // every new press joins the combo and starts the 2 s ring from zero; a full ring saves it. Tracked hands
            // record nothing (their combo is both middle-finger pinches).
            for (int i = 0; i < 2 * B_PER_HAND; i++) {
                if (btn[i] && !recPrev[i] && !handTracked[i / B_PER_HAND] && bitCount(g_recMask) < COMBO_MAX) {
                    g_recMask |= 1u << i; recLastT = t; menuDirty = true; haptic(i / B_PER_HAND);
                }
                recPrev[i] = btn[i];
            }
            float f = recLastT < 0 ? 0.0f : (float)((t - recLastT) / 2.0);
            if (g_recMask && f >= 1) {
                // the controller's two combos differ, and a one-button show/hide combo is no button of the switch (it fires
                // on its press, so the switch would hide the desktop). Bigger overlaps are fine: the show/hide combo needs
                // all its buttons, and any extra button spoils the switch.
                g_recording = false; recSwallow = true; menuDirty = true;
                const char* what = g_recWhich ? (g_isIndex ? "Index eyes/controller switch" : "Quest eyes/controller switch")
                                              : (g_isIndex ? "Index show/hide combo" : "Quest show/hide combo");
                uint32_t other = g_recWhich ? g_cfg.combo[fam()] : g_cfg.switchCombo[fam()];
                uint32_t open = g_recWhich ? other : g_recMask, sw = g_recWhich ? g_recMask : other;
                if (open != sw && bitCount(open) == 1 && (open & sw)) {
                    g_comboNote = L"One button of the other combo would fire Show and hide too. The old one stays.";
                    logf("%s refused: %s overlaps the other combo (%s)", what, comboText(g_recMask).c_str(), comboText(other).c_str());
                } else if (g_recMask == other) {
                    g_comboNote = g_recWhich ? L"Same buttons as Show and hide. Pick another combo; the old one stays."
                                             : L"Same buttons as Eyes or controller. Pick another combo; the old one stays.";
                    logf("%s refused: the same as the other combo (%s)", what, comboText(g_recMask).c_str());
                } else {
                    (g_recWhich ? g_cfg.switchCombo : g_cfg.combo)[fam()] = g_recMask; configDirty = true; playClick();
                    logf("%s recorded: %s", what, comboText(g_recMask).c_str());
                    g_comboNote.clear();
                }
                if (!g_comboNote.empty()) { g_comboNoteWhich = g_recWhich; comboNoteUntil = t + 6; haptic(0); haptic(1); }
            } else if (!g_recMask && t - recStartT > 8) {
                // Change with no button after it: after 8 s the row goes back to the old combo and says so
                g_recording = false; menuDirty = true; logf("combo recording: no button in 8 s, nothing changed");
                g_comboNote = L"No button was pressed, so the old combo stays."; g_comboNoteWhich = g_recWhich; comboNoteUntil = t + 4;
            } else if (f != recRing) { recRing = f; drawRing(cRing, f); setTex(g_ring.h, cRing.tex); }
        }
        if (recSwallow) { bool any = false; for (bool b : btn) any = any || b; if (!any) recSwallow = false; }
        if (g_recording || recSwallow)  // the recorded buttons click, grab and scroll nothing, until they are let go
            for (int h = 0; h < 2; h++) { click[h] = grb[h] = rclk[h] = bA[h] = bB[h] = bPad[h] = false; sx[h] = sy[h] = 0; }

        {   // the show/hide combo (settings: BUTTON COMBOS), its buttons pulled together (within 0.25 s) and held 0.4 s,
            // wherever he looks; the start window and the hold keep a game's two-handed grabs from firing it. A one-button
            // combo fires on its press. On tracked
            // hands it is both middle-finger pinches (no grips to hold).
            bool hands = handTracked[0] && handTracked[1];
            bool now[2 * B_PER_HAND] = {}; uint32_t mask;
            if (hands) { now[B_TRIGGER] = rclk[0]; now[B_PER_HAND + B_TRIGGER] = rclk[1]; mask = btnBit(0, B_TRIGGER) | btnBit(1, B_TRIGGER); }
            else { memcpy(now, btn, sizeof now); mask = g_cfg.combo[fam()]; }
            if (g_cfg.openWith == OPEN_WRIST || g_recording || recSwallow) mask = 0;
            bool all = mask != 0, any = false; double lo = 1e9, hi = -1e9;
            for (int i = 0; i < 2 * B_PER_HAND; i++) {
                if (now[i] && !prevBtn[i]) riseT[i] = t;
                prevBtn[i] = now[i];
                if (!(mask & (1u << i))) continue;
                any = any || now[i]; all = all && now[i]; lo = std::min(lo, riseT[i]); hi = std::max(hi, riseT[i]);
            }
            if (!hot && !seenIdle && any) { seenIdle = true; logf("buttons reach SC Overlay while it is not looked at"); }
            if (!all) fourFired = false;
            // the Index trackpad's click comes from its force sensor and can flicker on one press: 0.6 s after a firing the
            // combo cannot fire again (one press once showed and hid and showed the desktop within a second)
            else if (!fourFired && t - comboFiredT > 0.6 && (bitCount(mask) == 1 || (hi - lo < 0.25 && t - hi > 0.4))) {
                fourFired = true; comboFiredT = t; swSpoiled = true;  // the show/hide combo firing is no eyes/controller switch
                if (t - preGrabT < 1.5) g_desk.pose = preGrab;  // the combo's grips grabbed the desktop: put it back
                g_cfg.visible = !g_cfg.visible;
                if (g_cfg.visible && hmdOk) g_desk.pose = openPose(hmd);
                grab[0].panel = grab[1].panel = P_NONE;
                haptic(0); haptic(1); configDirty = true; wristDirty = true;
                logf(g_cfg.visible ? "combo: desktop shown" : "combo: desktop hidden");
            }
        }

        {   // the eyes/controller switch: its buttons pressed together (within 0.4 s) while a panel is looked at, then let go.
            // A button of the show/hide combo joining in (its grips on Quest: that combo starting) spoils it; other buttons
            // do not, since a hand resting on an Index controller reads as a held grip.
            // with no controller in either hand only the eyes point: the switch is off, and a switch made with
            // controllers falls back to the eyes once both are gone. A hand losing tracking reads as no device for a moment,
            // so "no controller" is the test, never "both hands tracked" (that let a pinch pair switch on Virtual Desktop)
            bool anyCtrl = ctrlHeld[0] || ctrlHeld[1];
            if (ctrlMode && !anyCtrl) { ctrlMode = false; logf("no controller in either hand: the eyes point"); }
            uint32_t m = !anyCtrl || g_recording || recSwallow ? 0 : g_cfg.switchCombo[fam()];
            uint32_t spoilers = g_cfg.combo[fam()] & ~m;
            bool all = m != 0, anyM = false, other = false; double lo = 1e9, hi = -1e9; int otherBtn = -1;
            for (int i = 0; i < 2 * B_PER_HAND; i++) {
                if (m & (1u << i)) { all = all && btn[i]; anyM = anyM || btn[i]; lo = std::min(lo, riseT[i]); hi = std::max(hi, riseT[i]); }
                else if (btn[i] && (spoilers & (1u << i))) { other = true; otherBtn = i; }
            }
            if (!m) { swOn = false; swLate = false; }
            else if (!swOn && all && hot) {
                if (hi - lo < 0.4) { swOn = true; swSpoiled = other; }
                else if (!swLate) { swLate = true; logf("switch combo: its buttons came %.2f s apart (at most 0.4), no switch", hi - lo); }
            }
            else if (swOn) {
                if (other && !swSpoiled) logf("switch combo spoiled: %s %s joined in", otherBtn / B_PER_HAND ? "right" : "left", BTN_KEY[otherBtn % B_PER_HAND]);
                if (other) swSpoiled = true;
                if (!anyM) {
                    swOn = false;
                    if (!swSpoiled) {
                        ctrlMode = !ctrlMode; haptic(0); haptic(1);
                        logf(ctrlMode ? "switch combo: the controllers point" : "switch combo: the eyes point");
                    }
                }
            }
            if (!anyM) swLate = false;
        }

        // where the user looks (eye) or points (right controller, else left)
        V3 org, dir; bool haveRay = false, eye = false;
        V3 gd; double gt;
        if (hmdOk) {
            // SteamVR's eye input gives a world-space ray; turned into the head's space it feeds the same path as OSC
            vr::VREyeTrackingData_t ed{};
            if (vr::VRInput()->GetEyeTrackingDataRelativeToNow(aGaze, vr::TrackingUniverseStanding, 0.f, &ed, sizeof ed) == vr::VRInputError_None && ed.bValid) {
                V3 w = v3(ed.vGazeTarget.v[0] - ed.vGazeOrigin.v[0], ed.vGazeTarget.v[1] - ed.vGazeOrigin.v[1], ed.vGazeTarget.v[2] - ed.vGazeOrigin.v[2]);
                V3 d = v3(dot(col(hmd, 0), w), dot(col(hmd, 1), w), dot(col(hmd, 2), w));
                if (std::isfinite(d.x) && std::isfinite(d.y) && std::isfinite(d.z) && len(d) > 1e-4f) {
                    if (g_actGazeT.load() < 0) logf("eye data from SteamVR's eye input");
                    g_actGazeT = t;
                    std::lock_guard<std::mutex> lk(g_gazeMx);
                    g_gazeDir = norm(d); g_gazeT = t; g_gazeCount++;
                }
            }
        }
        { std::lock_guard<std::mutex> lk(g_gazeMx); gd = g_gazeDir; gt = g_gazeT; }
        {
            if (ctrlMode) for (int h = 0; h < 2; h++) if (click[h] && !prevClick[h] && poseOk[h]) activeHand = h;
            int ch = poseOk[activeHand] ? activeHand : (poseOk[1 - activeHand] ? 1 - activeHand : -1);
            if (ctrlMode) {
                // controller mode is controllers only: a controller that drops out of tracking points nowhere, never the eyes
                if (ch >= 0) { org = col(hpose[ch], 3); dir = norm(col(hpose[ch], 2) * -1.0f); haveRay = true; }
            } else if (hmdOk && gt > 0 && t - gt < 0.25) {
                org = col(hmd, 3); dir = norm(xdir(hmd, gazeCorrect(gd))); haveRay = eye = true;
            } else {
                // without eye data a controller points; a tracked hand never does (on any streamer)
                int ph = poseOk[1] && !handTracked[1] ? 1 : (poseOk[0] && !handTracked[0] ? 0 : -1);
                if (ph >= 0) { org = col(hpose[ph], 3); dir = norm(col(hpose[ph], 2) * -1.0f); haveRay = true; }
            }
        }

        // the wrist button (settings: OPEN WITH CONTROLLERS, Look at wrist or Both): on either open palm (tracked hands) while the palm
        // faces the eyes and is looked at, or on the left controller's wrist while the back of that hand turns toward the eyes
        {
            static double wantSince[2] = { -1, -1 };
            bool was = wristVis, wasPalm = wristPalm; int wasHand = wristHand;
            V3 wpH[2], teH[2]; bool want[2] = {};
            for (int h = 0; h < 2; h++) {
                if (!poseOk[h] || !hmdOk || !handTracked[h]) { wantSince[h] = -1; continue; }
                V3 wp = col(hpose[h], 3);
                // Virtual Desktop puts a tracked hand's pointer pose 20-40 cm below the palm (measured), so its palm is
                // taken from the skeleton: halfway between the wrist bone and the middle finger's first joint
                if (vdHand[h]) {
                    vr::InputPoseActionData_t sp{}; vr::VRBoneTransform_t bones[31];
                    if (vr::VRInput()->GetPoseActionDataForNextFrame(aSkel[h], vr::TrackingUniverseStanding, &sp, sizeof sp, vr::k_ulInvalidInputValueHandle) == vr::VRInputError_None
                        && sp.bActive && sp.pose.bPoseIsValid
                        && vr::VRInput()->GetSkeletalBoneData(aSkel[h], vr::VRSkeletalTransformSpace_Model, vr::VRSkeletalMotionRange_WithoutController, bones, 31) == vr::VRInputError_None) {
                        const float* a = bones[1].position.v; const float* b = bones[12].position.v;
                        wp = col(mul(sp.pose.mDeviceToAbsoluteTracking, translate((a[0] + b[0]) * 0.5f, (a[1] + b[1]) * 0.5f, (a[2] + b[2]) * 0.5f)), 3);
                    }
                }
                V3 toEye = col(hmd, 3) - wp; float d = len(toEye); toEye = norm(toEye);
                V3 look = eye ? dir : norm(col(hmd, 2) * -1.0f);
                float aim = dot(look, toEye * -1.0f);  // 1 when the gaze points straight at the palm
                // his gestures, recorded: an open palm looked at from 28-39 cm points the tip pose's y axis at the eyes on the
                // left hand (dot 0.88-0.92) and away from them on the right (-0.95 to -0.98: the right hand's pose is mirrored);
                // on the racing wheel that dot stays within 0.3 (left) and 0.4 (right) of zero
                // Virtual Desktop hands (measured the same way, palm at 31-35 cm): the pose's x axis points at the eyes instead,
                // +0.97 on the left palm and -0.95 on the right, 0.35-0.45 off it with the hand at rest
                float py = dot(col(hpose[h], vdHand[h] ? 0 : 1), toEye) * (h == 0 ? 1.0f : -1.0f);
                bool on = was && wasPalm && wasHand == h;
                // and the hand is open: index to little finger all nearly straight, from SteamVR's skeleton summary
                // (curl 0 straight, 1 a fist), so a fist or a hand round a wheel turned to the eyes shows nothing
                vr::VRSkeletalSummaryData_t sk{};
                auto se = vr::VRInput()->GetSkeletalSummaryData(aSkel[h], vr::VRSummaryType_FromDevice, &sk);
                static bool skelErrLogged[2] = {};
                if (se != vr::VRInputError_None && !skelErrLogged[h]) { logf("finger data for the %s hand: error %d, so its palm button cannot show", h ? "right" : "left", (int)se); skelErrLogged[h] = true; }
                float curl = se == vr::VRInputError_None
                    ? std::max(std::max(sk.flFingerCurl[vr::VRFinger_Index], sk.flFingerCurl[vr::VRFinger_Middle]), std::max(sk.flFingerCurl[vr::VRFinger_Ring], sk.flFingerCurl[vr::VRFinger_Pinky]))
                    : 1.0f;
                bool open = curl < (on ? 0.35f : 0.25f);
                // PALMLOG (taken out once the palm works for him): why a palm facing the eyes does or does not show
                static double palmLogT[2] = {};
                if (!vdHand[h] && py > 0.5f && d < 0.8f && t - palmLogT[h] > 0.3) {
                    palmLogT[h] = t;
                    V3 rel = wp - col(hmd, 3), hh = v3(dot(col(hmd, 0), rel), dot(col(hmd, 1), rel), dot(col(hmd, 2), rel));
                    V3 lh = v3(dot(col(hmd, 0), look), dot(col(hmd, 1), look), dot(col(hmd, 2), look));
                    logf("PALMLOG %s py %.2f(>0.75) d %.2f(<0.65) aim %.2f(>0.9) curl %.2f(<0.25) eye %d | hand head-space cm %+.0f %+.0f %+.0f -> yaw %+.0f pitch %+.0f | look yaw %+.0f pitch %+.0f",
                         h ? "R" : "L", py, d, aim, curl, eye ? 1 : 0, hh.x * 100, hh.y * 100, hh.z * 100,
                         std::atan2(hh.x, -hh.z) * 57.3f, std::atan2(hh.y, std::sqrt(hh.x * hh.x + hh.z * hh.z)) * 57.3f,
                         std::atan2(lh.x, -lh.z) * 57.3f, std::atan2(lh.y, std::sqrt(lh.x * lh.x + lh.z * lh.z)) * 57.3f);
                }
                want[h] = (on ? py > 0.6f : py > 0.75f) && d < 0.65f && aim > (on ? 0.85f : 0.9f) && open;
                if (!want[h]) wantSince[h] = -1; else if (wantSince[h] < 0) wantSince[h] = t;
                // VD draws a controller model in a tracked hand; the button sits 10 cm toward the eyes so the model never covers it
                wpH[h] = vdHand[h] ? wp + toEye * 0.10f : wp; teH[h] = toEye;
            }
            V3 wp, toEye;
            if (was && wasPalm && want[wasHand]) { wp = wpH[wasHand]; toEye = teH[wasHand]; }
            else {
                wristVis = false;
                for (int h = 0; h < 2 && !wristVis; h++)
                    if (want[h] && t - wantSince[h] >= 0.3) { wristVis = true; wristPalm = true; wristHand = h; wp = wpH[h]; toEye = teH[h]; }
                if (!wristVis && poseOk[0] && hmdOk && !handTracked[0]) {
                    wp = col(mul(hpose[0], translate(WRIST_POS[0], WRIST_POS[1], WRIST_POS[2])), 3);
                    V3 back = norm(col(hpose[0], 0) * -1.0f);
                    toEye = col(hmd, 3) - wp; float d = len(toEye); toEye = norm(toEye);
                    float facing = dot(back, toEye);
                    wristVis = d < 0.8f && ((was && !wasPalm) ? facing > 0.35f : facing > 0.6f);
                    if (wristVis) { wristPalm = false; wristHand = 0; }
                }
            }
            // the Open with controllers switch is about controllers; tracked hands have no buttons, so the palm always works
            if (g_cfg.openWith == OPEN_BUTTONS && !wristPalm) wristVis = false;
            bool palmNow = wristVis && wristPalm, palmWas = was && wasPalm;
            if (palmNow && (!palmWas || wristHand != wasHand)) logf("palm watch shown on the %s palm", wristHand == 0 ? "left" : "right");
            else if (palmWas && !palmNow) logf("palm watch gone");
            if (wristVis != was || wristPalm != wasPalm || wristHand != wasHand) wristDirty = true;
            if (wristVis && !was) logf("wrist button shown on the %s %s", wristHand == 0 ? "left" : "right", wristPalm ? "palm" : "wrist");
            if (wristVis) {
                V3 x = norm(cross(v3(0, 1, 0), toEye)), y = cross(toEye, x);
                g_wrist.pose = fromAxes(x, y, toEye, wp); ovPlace(g_wrist);
            }
        }

        // grabbing moves panels with the hand
        for (int h = 0; h < 2; h++) {
            if (grab[h].panel == P_NONE) continue;
            if (click[0] || click[1]) { grab[h].panel = P_NONE; g_desk.pose = preGrab; consumed[0] = consumed[1] = true; logf("trigger during a grab: desktop put back"); continue; }
            if (!grb[h] || !poseOk[h]) {
                grab[h].panel = P_NONE; configDirty = true;
                if (hmdOk) { g_cfg.relHead = mul(rinv(yawFrame(hmd)), g_desk.pose); g_cfg.hasRel = true; }
                continue;
            }
            Ov& o = g_desk;
            PanelCfg& pc = g_cfg.desk;
            {   // One Euro on the panel's centre and facing: slow hand moves are smoothed hard, fast ones follow with little lag;
                // letting go leaves the panel where it is shown
                M34 tgt = upright(mul(hpose[h], grab[h].off));
                V3 p = col(tgt, 3), z = col(tgt, 2);
                float f[6] = { p.x, p.y, p.z, z.x, z.y, z.z };
                for (int i = 0; i < 6; i++) f[i] = grabF[i].run(f[i], dt);
                o.pose = upright(fromAxes(col(tgt, 0), col(tgt, 1), norm(v3(f[3], f[4], f[5])), v3(f[0], f[1], f[2])));
            }
            // the stick sizes what is looked at: the keyboard while the gaze rests on it, else the desktop
            if (std::fabs(sy[h]) > 0.2f && lastPanel == P_KEYB) { g_cfg.keybWidth = clampf(g_cfg.keybWidth * std::exp(sy[h] * 1.2f * dt), KB_MIN, KB_MAX); if (menuOpen) menuDirty = true; }
            else if (std::fabs(sy[h]) > 0.2f) { o.w = clampf(o.w * std::exp(sy[h] * 1.2f * dt), 0.2f, 5.0f); grab[h].off = mul(rinv(hpose[h]), o.pose); }
            if (std::fabs(sx[h]) > 0.2f) { pc.alpha = clampf(pc.alpha + sx[h] * 0.8f * dt, 0.1f, 1.0f); fadeDirty = true; }
        }
        if (g_keyb.aspect == 0) g_keyb.aspect = (float)KB_H / KB_W;
        {   // the gear's crossfade: the keyboard shrinks a little as it fades, the settings panel grows into place
            float m = easeOut(menuFade);
            g_keyb.w = g_cfg.keybWidth * (1 - 0.04f * m); g_menu.w = MENU_WIDTH_M * (0.96f + 0.04f * m);
        }
        placeUnderDesk(g_keyb); placeUnderDesk(g_menu);
        {   // the gear: under the desktop's bottom right corner, the lock right beside it on its left, both clear of the
            // keyboard and the settings panel
            float under = std::max(g_cfg.keybWidth, MENU_WIDTH_M) / 2, gap = 0.012f;
            float gx = std::max(g_desk.w / 2 - g_gear.w / 2, under + 0.02f + g_lock.w + gap + g_gear.w / 2);
            float gy = -(g_desk.hgt() / 2 + 0.015f + g_gear.hgt() / 2);
            g_gear.pose = onSurface(g_desk, gx, gy, 0);
            g_lock.pose = onSurface(g_desk, gx - g_gear.w / 2 - gap - g_lock.w / 2, gy, 0);
        }
        if (!vis) menuOpen = false;
        if (vis) { ovPlace(g_desk); ovPlace(g_keyb); ovPlace(g_gear); ovPlace(g_lock); }
        if (menuOpen || menuFade > 0) ovPlace(g_menu);
        if (g_recording) {
            float rlx = (g_ringPx[0] / (float)MENU_W - 0.5f) * g_menu.w, rly = (0.5f - g_ringPx[1] / (float)MENU_H) * g_menu.hgt();
            g_ring.pose = mul(g_menu.pose, translate(rlx, rly, 0.003f)); ovPlace(g_ring);
        }
        if (cal.step >= 0) { float lx, ly; calDot(lx, ly); g_cal.pose = onSurface(g_desk, lx, ly, 0.004f); ovPlace(g_cal); }
        // the guide panel in the middle of the desktop, where he looks to centre his head; its ring counts 5 s down
        if (cal.introT >= 0) {
            // on a curved desktop the screen's sides bend toward him past the flat panel's edges: the panel stands that much
            // further forward, so no part of it is behind the screen
            float zoff = 0.006f;
            if (g_desk.curve >= 1e-4f) { float R = g_desk.radius(), hw = g_guide.w / 2; zoff += R - std::sqrt(std::max(0.0f, R * R - hw * hw)); }
            g_guide.pose = onSurface(g_desk, 0, 0, zoff); ovPlace(g_guide);
            g_ring.pose = mul(g_guide.pose, translate(g_guide.w / 2 - 0.045f, 0, 0.003f)); ovPlace(g_ring);
            ovShow(g_guide, true);
            float f = (float)((t - cal.introT) / 5.0);
            if (std::fabs(f - cal.fillShown) > 0.01f) { cal.fillShown = f; drawRing(cRing, f); setTex(g_ring.h, cRing.tex); }
            bool gripped = false;
            for (int h = 0; h < 2; h++) gripped |= grb[h] && !prevGrab[h];
            if (!vis) calStop("eye calibration stopped: the desktop was hidden");
            else if (gripped) calStop("eye calibration canceled by a grip");
            else if (f >= 1) {
                cal.introT = -1; ovShow(g_guide, false);
                cal.step = 0; cal.buf.clear(); calPlace(); ovShow(g_cal, true); menuDirty = true;
                logf("eye calibration started");
            }
        }

        // eye calibration running: the raw gaze is recorded, a dot takes itself once the gaze holds still, a grip cancels;
        // no panel is hit
        if (cal.step >= 0) {
            if (!vis) calStop("eye calibration stopped: the desktop was hidden");
            if (cal.step >= 0 && gt > cal.lastT && hmdOk) {
                cal.lastT = gt;
                GazeSample g{}; g.t = gt; gazeAngles(gd, g.yaw, g.pit); g.yaw /= DEG; g.pit /= DEG;
                float lx, ly; calDot(lx, ly);
                V3 dotHead = col(mul(rinv(hmd), onSurface(g_desk, lx, ly, 0)), 3);
                gazeAngles(norm(dotHead), g.tyaw, g.tpit); g.tyaw /= DEG; g.tpit /= DEG;
                float tt; g.hit = rayHit(g_desk, col(hmd, 3), norm(xdir(hmd, gd)), 100.0f, g.hx, g.hy, tt);
                cal.buf.push_back(g);
            }
            while (!cal.buf.empty() && t - cal.buf.front().t > 2.0) cal.buf.erase(cal.buf.begin());
            for (int h = 0; h < 2 && cal.step >= 0; h++)
                if (grb[h] && !prevGrab[h]) { calStop("eye calibration canceled by a grip"); break; }
            if (cal.step >= 0 && t - gt > 0.5) calStop("eye calibration stopped: no eye data");
            // steady: over the last 0.25 s the raw gaze and the dot's place in the head's view (the head) each stay within
            // 1.5°; the first 0.5 s after a dot appears is the eyes travelling to it. Unsteady restarts the 0.8 s.
            if (cal.step >= 0) {
                float lo[4] = { 1e9f, 1e9f, 1e9f, 1e9f }, hi[4] = { -1e9f, -1e9f, -1e9f, -1e9f }; int nw = 0;
                for (auto& g : cal.buf) if (g.t >= t - 0.25) {
                    float q[4] = { g.yaw, g.pit, g.tyaw, g.tpit };
                    for (int i = 0; i < 4; i++) { lo[i] = std::min(lo[i], q[i]); hi[i] = std::max(hi[i], q[i]); }
                    nw++;
                }
                bool steady = nw >= 8 && t - cal.dotT > 0.5;
                for (int i = 0; i < 4 && steady; i++) steady = hi[i] - lo[i] < 1.5f;
                if (!steady) cal.steadyT = t;
                float fill = (float)((t - cal.steadyT) / 0.8);
                if (std::fabs(fill - cal.fillShown) > 0.04f || (fill == 0 && cal.fillShown != 0)) { cal.fillShown = fill; drawCalDot(cCal, fill); setTex(g_cal.h, cCal.tex); }
            }
            if (cal.step >= 0 && t - cal.steadyT >= 0.8) {
                // the gaze of the steady time, median per value
                std::vector<float> v[6];
                for (auto& g : cal.buf) if (g.t >= cal.steadyT - 0.25) {
                    v[0].push_back(g.yaw); v[1].push_back(g.pit); v[2].push_back(g.tyaw); v[3].push_back(g.tpit);
                    if (g.hit) { v[4].push_back(g.hx); v[5].push_back(g.hy); }
                }
                haptic(0); haptic(1); playClick();
                int n = (int)v[0].size();
                if (n < 5) {
                    logf("eye calibration dot %d: only %d gaze samples, it waits for a steady look again", cal.step + 1, n);
                    cal.steadyT = t;
                } else {
                    float m[6] = {};
                    for (int i = 0; i < 6; i++) if (!v[i].empty()) { std::nth_element(v[i].begin(), v[i].begin() + v[i].size() / 2, v[i].end()); m[i] = v[i][v[i].size() / 2]; }
                    cal.raw[cal.step][0] = m[0]; cal.raw[cal.step][1] = m[1]; cal.tgt[cal.step][0] = m[2]; cal.tgt[cal.step][1] = m[3];
                    float lx, ly; calDot(lx, ly);
                    if (v[4].empty())
                        logf("eye calibration dot %d (%+.2f, %+.2f of the desktop): dot at %+.2f right %+.2f up, the eyes reported %+.2f right %+.2f up, off the desktop",
                             cal.step + 1, CAL_PTS[cal.step][0], CAL_PTS[cal.step][1], m[2], m[3], m[0], m[1]);
                    else
                        logf("eye calibration dot %d (%+.2f, %+.2f of the desktop): dot at %+.2f right %+.2f up, the eyes reported %+.2f right %+.2f up; on the desktop the gaze landed %.1f cm %s and %.1f cm %s (%d samples)",
                             cal.step + 1, CAL_PTS[cal.step][0], CAL_PTS[cal.step][1], m[2], m[3], m[0], m[1],
                             std::fabs(m[5] - ly) * 100, m[5] < ly ? "below" : "above", std::fabs(m[4] - lx) * 100, m[4] < lx ? "left" : "right", n);
                    if (++cal.step >= CAL_N) calFinish(); else { calPlace(); menuDirty = true; }
                }
            }
            haveRay = false;
        }

        // hit test
        int panel = P_NONE; float lx = 0, ly = 0, best = 1e9f;
        if (haveRay) {
            struct C { int id; Ov* o; bool v; float margin; } cands[] = {
                { P_DESK, &g_desk, vis && g_cap.tex != nullptr, 0.0f },
                { P_KEYB, &g_keyb, vis && !menuOpen, 0.0f }, { P_WRIST, &g_wrist, wristVis, 0.015f },
                { P_GEAR, &g_gear, vis, 0.0f }, { P_LOCK, &g_lock, vis, 0.0f }, { P_MENU, &g_menu, vis && menuOpen, 0.0f } };
            for (auto& c : cands) {
                float a, b, tt;
                if (c.v && rayHit(*c.o, org, dir, c.margin, a, b, tt) && tt < best) { best = tt; panel = c.id; lx = a; ly = b; }
            }
        }
        if (panel != lastPanel) { fx.reset(); fy.reset(); }
        fx.minCut = fy.minCut = g_cfg.gazeMinCutoff; fx.beta = fy.beta = g_cfg.gazeBeta;
        if (panel != P_NONE && panel != P_WRIST) { lx = fx.run(lx, dt); ly = fy.run(ly, dt); }
        lastPanel = panel;

        bool grabbing = grab[0].panel != P_NONE || grab[1].panel != P_NONE;
        bool newHot = g_recording || cal.step >= 0 || panel != P_NONE || grabbing || ms.down || heldKey >= 0 || menuHand >= 0 || pinch[0].on || pinch[1].on;
        hotFrames = newHot ? (hot ? hotFrames + 1 : 1) : 0;
        hot = newHot;
        bool armed = hotFrames >= 2;  // a button already held when the gaze arrived is no click
        if (t >= monCheckAt) {
            // monitors plugged in or out: the chosen one comes back when it is connected again
            monCheckAt = t + 2.0;
            auto v = listMonitors(); int w = pickMonitor(v);
            bool changed = v.size() != g_mons.size();
            for (size_t i = 0; !changed && i < v.size(); i++) changed = v[i].id != g_mons[i].id || memcmp(&v[i].rc, &g_mons[i].rc, sizeof(RECT)) != 0;
            if (w >= 0 && g_cap.dup && v[w].gdi != g_cap.gdi) { logf("monitors changed: switching to %s", utf8(v[w].name).c_str()); capStop(); g_cap.nextTry = 0; }
            else if (changed) { g_mons = v; g_monShown = w; g_menuStale = true; }
            if (changed && menuOpen) grabThumbs();
        }
        if (g_menuStale) { g_menuStale = false; if (menuOpen) menuDirty = true; }
        if (g_updNew.exchange(false)) { { std::lock_guard<std::mutex> lk(g_updMx); g_updateText = g_updNext; } if (menuOpen) menuDirty = true; }
        if (t >= typeCheckAt) {
            typeCheckAt = t + 1.0;
            if (checkLayout()) keybDirty = true;
            for (int h = 0; h < 2; h++) {
                vr::TrackedDeviceIndex_t di = vr::VRSystem()->GetTrackedDeviceIndexForControllerRole(h == 0 ? vr::TrackedControllerRole_LeftHand : vr::TrackedControllerRole_RightHand);
                char ty[128] = "";
                if (di != vr::k_unTrackedDeviceIndexInvalid) vr::VRSystem()->GetStringTrackedDeviceProperty(di, vr::Prop_ControllerType_String, ty, sizeof ty);
                bool ht = strstr(ty, "hand") != nullptr;
                vdHand[h] = strstr(ty, "vd_hand") != nullptr;
                ctrlHeld[h] = ty[0] && !ht;  // a real controller in that hand
                if (ht != handTracked[h]) { handTracked[h] = ht; logf("%s hand: %s", h == 0 ? "left" : "right", ty[0] ? ty : "none"); }
                if (!ht && ty[0]) { bool ix = strstr(ty, "knuckles") != nullptr; if (ix != g_isIndex) { g_isIndex = ix; menuDirty = true; } }
            }
        }

        // hover feedback
        int nk = panel == P_KEYB ? keyAt((lx / g_keyb.w + 0.5f) * KB_W, (0.5f - ly / g_keyb.hgt()) * kbH()) : -1;
        if (nk != hoverKey) { hoverKey = nk; keybDirty = true; }
        if ((panel == P_GEAR) != gearHover) { gearHover = panel == P_GEAR; gearDirty = true; }
        if ((panel == P_LOCK) != lockHover) { lockHover = panel == P_LOCK; lockDirty = true; }
        int nr = panel == P_MENU ? menuWidgetAt((lx / g_menu.w + 0.5f) * MENU_W, (0.5f - ly / g_menu.hgt()) * MENU_H) : W_NONE;
        if (nr != menuHover) { menuHover = nr; menuDirty = true; }

        bool mouseMode = t - g_physMouseT.load() < 1.5;
        if (mouseMode != lastMouseMode) { lastMouseMode = mouseMode; logf(mouseMode ? "real mouse in use, gaze paused" : "gaze steers the pointer again"); }
        // the OS pointer follows the gaze over the desk, so hover effects and tooltips work
        if (panel == P_DESK && !ms.down && !grabbing && !mouseMode) {
            int x, y; deskPixel(lx, ly, x, y);
            if (std::abs(x - ms.hoverPx) >= 2 || std::abs(y - ms.hoverPy) >= 2) { mouseEvent(x, y, 0); ms.hoverPx = x; ms.hoverPy = y; }
        }

        // the gaze resting on the wrist button (a turned wrist or an open palm) for 0.5 s fills its ring and shows or hides
        // the desktop. Looking away drains the ring over 0.6 s instead of emptying it (the palm button flickers with hand
        // tracking); once fired, the button has to be gone for 0.5 s before the ring fills again.
        if (g_cfg.openWith != OPEN_BUTTONS || (wristVis && wristPalm) || palmDwell > 0 || palmDone) {
            if (wristVis) palmSeenT = t;
            if (palmDone && t - palmSeenT > 0.5) { palmDone = false; wristDirty = true; }
            float was = palmDwell;
            if (panel == P_WRIST && !palmDone) palmDwell += dt / 0.5f;
            else palmDwell = std::max(0.0f, palmDwell - dt / 0.6f);
            if (palmDwell >= 1) {
                palmDwell = 0; palmDone = true;
                g_cfg.visible = !g_cfg.visible;
                if (g_cfg.visible && hmdOk) g_desk.pose = openPose(hmd);
                playClick(); configDirty = true; if (g_cfg.visible) palmOpenT = t;
                logf(g_cfg.visible ? "wrist gaze: desktop shown" : "wrist gaze: desktop hidden");
            }
            if (palmDwell != was || palmDone) wristDirty = true;
        } else if (palmDwell > 0 || palmDone) { palmDwell = 0; palmDone = false; wristDirty = true; }
        for (int h = 0; h < 2; h++) {
            bool cDown = click[h] && !prevClick[h], cUp = !click[h] && prevClick[h];
            bool gDown = grb[h] && !prevGrab[h];
            if (armed && gDown && !grabbing && !handTracked[h] && poseOk[h] && (panel == P_DESK || panel == P_KEYB)) {
                if (g_cfg.moveLocked) logf("grip ignored: moving is locked"); else gripAt[h] = t;
            }
            if (!grb[h] || click[0] || click[1]) gripAt[h] = -1;  // a trigger joining in makes it a chord, never a grab
            if (gripAt[h] >= 0 && t - gripAt[h] >= 0.25 && !grabbing && poseOk[h]) {
                gripAt[h] = -1; preGrab = g_desk.pose; preGrabT = t;
                grab[h].panel = P_DESK; grab[h].off = mul(rinv(hpose[h]), g_desk.pose); grabbing = true; logf("grab desk with hand %d", h);
                for (OneEuro& e : grabF) e.reset();
                haptic(h);
            }
            if (!click[h]) consumed[h] = false;
            // the hand closing after the palm button reads as a pinch (measured on Virtual Desktop: the scroll it starts logged
            // 0.48-0.53 s after the desktop showed, the pinch itself earlier), so a tracked hand's pinch starting within 1 s
            // of a palm show is eaten until the fingers part; one rule for every streamer
            if (handTracked[h] && cDown && t - palmOpenT < 1.0) { consumed[h] = true; logf("pinch right after the palm button: ignored"); }
            if (handTracked[h] && !consumed[h]) {
                if (armed && cDown && !grabbing && !ms.down && panel == P_DESK && !mouseMode && poseOk[h]) {
                    pinch[h].on = true; pinch[h].scrolling = false; pinch[h].dragging = false; pinch[h].t0 = t; pinch[h].lx = lx; pinch[h].ly = ly; glideV = 0;
                    pinch[h].startY = pinch[h].lastY = col(hpose[h], 3).y;
                    scrollF[h].reset(); scrollF[h].minCut = 3.0f; scrollF[h].beta = 10.0f;
                    pinch[h].lastFY = scrollF[h].run(pinch[h].startY, dt);
                }
                if (pinch[h].on) {
                    float y = poseOk[h] ? col(hpose[h], 3).y : pinch[h].lastY;
                    // tracked hands jitter frame to frame (recorded on Steam Link: the height step swung 0.4-1.0 cm per 14 ms
                    // frame at a steady swipe), and a scroll following each step stuttered; it follows the hand through a
                    // One Euro filter (3 Hz at rest, faster with speed)
                    float fy = scrollF[h].run(y, dt);
                    if (!pinch[h].scrolling && !pinch[h].dragging && std::fabs(y - pinch[h].startY) > 0.025f) { pinch[h].scrolling = true; logf("pinch scroll"); }
                    if (!pinch[h].scrolling && !pinch[h].dragging && click[h] && t - pinch[h].t0 >= 0.3 && !ms.down) {
                        // held still: the button goes down here and the gaze drags it (the ms block below follows and releases)
                        pinch[h].dragging = true;
                        int x, y2; deskPixel(pinch[h].lx, pinch[h].ly, x, y2);
                        mouseEvent(x, y2, MOUSEEVENTF_LEFTDOWN); haptic(h); logf("pinch drag from %d,%d", x, y2);
                        ms.down = true; ms.hand = h; ms.dragging = false; ms.plx = pinch[h].lx; ms.ply = pinch[h].ly; ms.px = x; ms.py = y2; beginHeadDrag(eye, hmdOk, hmd);
                    }
                    if (pinch[h].scrolling) {
                        // the page follows the hand: hand up moves the content up, which reads further down
                        float dw = -(fy - pinch[h].lastFY) * 8000.0f;
                        wheelAcc += dw;
                        glideV = 0.6f * glideV + 0.4f * (dw / dt);  // the swipe's speed, smoothed
                        int n = (int)wheelAcc; if (n) { wheelEvent(MOUSEEVENTF_WHEEL, n); wheelAcc -= n; }
                    }
                    pinch[h].lastY = y; pinch[h].lastFY = fy;
                    if (!click[h]) {
                        if (!pinch[h].scrolling) glideV = 0;
                        if (!pinch[h].scrolling && !pinch[h].dragging) {
                            int x, y2; deskPixel(pinch[h].lx, pinch[h].ly, x, y2);
                            mouseEvent(x, y2, MOUSEEVENTF_LEFTDOWN); mouseEvent(x, y2, MOUSEEVENTF_LEFTUP);
                            logf("pinch click at %d,%d", x, y2);
                        }
                        pinch[h].on = false;
                    }
                }
            }
            bool deskPress = false; float plx = lx, ply = ly;
            bool trigSwitch = (g_cfg.switchCombo[fam()] & SWITCH_DEFAULT) == SWITCH_DEFAULT;
            if (armed && cDown && !grabbing && !ms.down && !consumed[h] && panel == P_DESK && !handTracked[h]) {
                if (trigSwitch && pend.hand == 1 - h && t - pend.t < CHORD_S) {
                    pend.hand = -1; consumed[0] = consumed[1] = true;
                } else if (pend.hand < 0) { pend.hand = h; pend.t = t; pend.lx = lx; pend.ly = ly; }
            }
            if (pend.hand == h && (t - pend.t >= (trigSwitch ? CHORD_S : 0.0) || !click[h])) { deskPress = true; plx = pend.lx; ply = pend.ly; pend.hand = -1; }
            if (deskPress && !mouseMode && !ms.down) {
                float lx = plx, ly = ply;
                {
                    int x, y; deskPixel(lx, ly, x, y);
                    // a second click close in time and place lands on the same pixel, so double-clicks work despite eye jitter
                    if (t - ms.lastT < 0.5 && std::hypot(lx - ms.lastLx, ly - ms.lastLy) < 0.04f) { x = ms.lastPx; y = ms.lastPy; }
                    mouseEvent(x, y, MOUSEEVENTF_LEFTDOWN); logf("click at %d,%d (%s)", x, y, eye ? "eye" : "hand");
                    ms.down = true; ms.hand = h; ms.dragging = false; ms.plx = lx; ms.ply = ly; ms.px = x; ms.py = y; beginHeadDrag(eye, hmdOk, hmd);
                    ms.lastT = t; ms.lastLx = lx; ms.lastLy = ly; ms.lastPx = x; ms.lastPy = y;
                    haptic(h);
                }
            }
            if (armed && cDown && !grabbing && !ms.down && !consumed[h] && panel != P_DESK) {
                if (panel == P_KEYB && hoverKey >= 0) {
                    pressKey(g_keys[hoverKey]); keyTick(h); playClick(); keybDirty = true; pressedKey = hoverKey; pressedUntil = t + 0.11;
                    if (g_keys[hoverKey].repeat) { heldKey = hoverKey; heldHand = h; keyRepeatAt = t + 0.45; }
                } else if (panel == P_LOCK) {
                    g_cfg.moveLocked = !g_cfg.moveLocked; lockDirty = true; configDirty = true; haptic(h);
                    logf(g_cfg.moveLocked ? "moving locked" : "moving unlocked");
                } else if (panel == P_GEAR) {
                    menuOpen = !menuOpen; menuDirty = gearDirty = true; haptic(h);
                    if (menuOpen) grabThumbs();
                    logf(menuOpen ? "settings opened" : "settings closed");
                } else if (panel == P_MENU && menuHover == W_CAL) {
                    if (cal.step < 0 && cal.introT < 0 && t - gt < 0.25) {
                        cal.introT = t; cal.fillShown = -1; drawGuide(cGuide, CAL_TITLE, CAL_TEXT); setTex(g_guide.h, cGuide.tex);
                        menuDirty = true; haptic(h);
                        logf("eye calibration: the guide panel, the dots follow in 5 s");
                    } else if (cal.step < 0) logf("eye calibration needs eye data, none is arriving");
                } else if (panel == P_MENU && menuHover >= W_OPACITY && menuHover < SLIDERS) {
                    float hx, hy, ht;
                    if (hmdOk && rayHit(g_menu, col(hmd, 3), norm(col(hmd, 2) * -1.0f), 100.0f, hx, hy, ht)) {
                        menuHand = h; menuHead0 = hx; menuRow = menuHover; menuVal0 = rowValue(menuRow); haptic(h);
                    }
                } else if (panel == P_MENU && menuHover != W_NONE) {
                    menuPress(menuHover); menuPressed = menuHover; menuPressedUntil = t + 0.12; menuDirty = true; haptic(h);
                    if (menuHover >= W_LISTEN_DN && menuHover <= W_FWD_UP) { portHeld = menuHover; portHand = h; portRepeatAt = t + 0.45; }
                } else if (panel == P_WRIST) {
                    g_cfg.visible = !g_cfg.visible;
                    if (g_cfg.visible && hmdOk) g_desk.pose = openPose(hmd);
                    haptic(h); configDirty = true; wristDirty = true;
                    palmDone = true; palmDwell = 0;  // a click on the wrist button: no gaze toggle after it
                }
            }
            if (ms.down && ms.hand == h) {
                // a drag keeps going when the pointer leaves the desktop: it follows the desktop's plane, pinned to the edge
                float dlx = lx, dly = ly; bool onDesk = panel == P_DESK;
                float hx, hy;
                if (ms.headDrag && hmdOk && headOnDesk(hmd, hx, hy)) {
                    dlx = clampf(ms.plx + hx - ms.hx0, -g_desk.w / 2, g_desk.w / 2);
                    dly = clampf(ms.ply + hy - ms.hy0, -g_desk.hgt() / 2, g_desk.hgt() / 2);
                    onDesk = true;
                } else if (!onDesk && haveRay) {
                    float a, b, tt;
                    if (rayHit(g_desk, org, dir, 100.0f, a, b, tt)) { dlx = clampf(a, -g_desk.w / 2, g_desk.w / 2); dly = clampf(b, -g_desk.hgt() / 2, g_desk.hgt() / 2); onDesk = true; }
                }
                if (onDesk) {
                    if (!ms.dragging && std::hypot(dlx - ms.plx, dly - ms.ply) > g_cfg.dragStart) ms.dragging = true;
                    if (ms.dragging) { int x, y; deskPixel(dlx, dly, x, y); if (x != ms.px || y != ms.py) { mouseEvent(x, y, 0); ms.px = x; ms.py = y; } }
                }
                if (cUp || !click[h]) { mouseEvent(ms.px, ms.py, MOUSEEVENTF_LEFTUP); ms.down = false; }
            }
            if (heldHand == h && !click[h]) { heldKey = -1; heldHand = -1; }
            if (menuHand == h) {
                if (!click[h]) { menuHand = -1; configDirty = true; }
                else {
                    float hx, hy, ht;
                    if (hmdOk && rayHit(g_menu, col(hmd, 3), norm(col(hmd, 2) * -1.0f), 100.0f, hx, hy, ht)) {
                        float v = clampf(menuVal0 + (hx - menuHead0) / (g_menu.w * (COL_W - TRACK_X - TRACK_R) / (float)MENU_W), 0.0f, 1.0f);
                        if (std::fabs(v - rowValue(menuRow)) > 0.003f) {
                            menuDirty = true;
                            if (menuRow == W_OPACITY) {
                                g_cfg.desk.alpha = std::max(v, 0.1f); fadeDirty = true;
                            } else if (menuRow == W_CURVE) {
                                g_cfg.desk.curve = g_desk.curve = v < 0.015f ? 0.0f : v * CURVE_MAX;
                                vr::VROverlay()->SetOverlayCurvature(g_desk.h, g_desk.curve);
                            } else {
                                g_cfg.keybWidth = KB_MIN + v * (KB_MAX - KB_MIN);
                            }
                        }
                    }
                }
            }
            if (armed && rclk[h] && !prevR[h] && panel == P_DESK && !grabbing && !mouseMode && !ms.down) {
                int x, y; deskPixel(lx, ly, x, y);
                mouseEvent(x, y, MOUSEEVENTF_RIGHTDOWN); mouseEvent(x, y, MOUSEEVENTF_RIGHTUP); haptic(h);
                logf("right click at %d,%d", x, y);
            }
            prevClick[h] = click[h]; prevGrab[h] = grb[h]; prevR[h] = rclk[h];
        }
        if (!pinch[0].on && !pinch[1].on && glideV != 0) {
            glideAcc += glideV * dt;
            int n = (int)glideAcc; if (n) { wheelEvent(MOUSEEVENTF_WHEEL, n); glideAcc -= n; }
            glideV *= std::exp(-dt / 0.45f);
            if (std::fabs(glideV) < 40) { glideV = 0; glideAcc = 0; }
        }
        if (configDirtyEarly) { configDirty = true; configDirtyEarly = false; }
        if (menuPressed != W_NONE && t >= menuPressedUntil) { menuPressed = W_NONE; menuDirty = true; }
        if (!g_comboNote.empty() && (t >= comboNoteUntil || g_recording)) { g_comboNote.clear(); menuDirty = true; }
        if (portHeld != W_NONE) {
            if (!click[portHand]) portHeld = W_NONE;
            else if (t >= portRepeatAt) { menuPress(portHeld); portRepeatAt = t + 0.08; menuDirty = true; }
        }
        if (heldKey >= 0 && t >= keyRepeatAt) { pressKey(g_keys[heldKey]); playClick(); keyRepeatAt = t + 0.05; keybDirty = true; pressedKey = heldKey; pressedUntil = t + 0.11; }
        if (pressedKey >= 0 && t >= pressedUntil && heldKey != pressedKey) { pressedKey = -1; keybDirty = true; }

        // scrolling with the stick while looking at the desk
        if (panel == P_DESK && !grabbing && hot) {
            float y = 0, x = 0;
            for (int h = 0; h < 2; h++) { if (std::fabs(sy[h]) > 0.15f) y += sy[h] * std::fabs(sy[h]); if (std::fabs(sx[h]) > 0.25f) x += sx[h] * std::fabs(sx[h]); }
            wheelAcc += y * 1500 * dt; hwheelAcc += x * 1500 * dt;
            int n = (int)wheelAcc, m = (int)hwheelAcc;
            if (n) { wheelEvent(MOUSEEVENTF_WHEEL, n); wheelAcc -= n; }
            if (m) { wheelEvent(MOUSEEVENTF_HWHEEL, m); hwheelAcc -= m; }
        } else if (!pinch[0].on && !pinch[1].on) { wheelAcc = hwheelAcc = 0; }

        // visibility and cursor
        vis = g_cfg.visible;
        if (!vis && ms.down) { mouseEvent(ms.px, ms.py, MOUSEEVENTF_LEFTUP); ms.down = false; }
        {   // the fades run only while something opens or closes; at rest no alpha is set and nothing is drawn
            // while the keyboard width slider is held, the same crossfade shows the keyboard itself at its new width, and
            // letting go brings the settings back
            bool kbPreview = menuHand >= 0 && menuRow == W_KEYB;
            float dT = vis && g_cap.tex ? 1.0f : 0.0f, mT = menuOpen && !kbPreview ? 1.0f : 0.0f;
            if (deskFade != dT) { deskFade = dT > deskFade ? std::min(dT, deskFade + dt / 0.22f) : std::max(dT, deskFade - dt / 0.18f); fadeDirty = true; }
            if (menuFade != mT) { menuFade = mT > menuFade ? std::min(mT, menuFade + dt / 0.2f) : std::max(mT, menuFade - dt / 0.2f); fadeDirty = true; }
            if (fadeDirty) { applyAlphas(deskFade, menuFade); fadeDirty = false; }
            bool on = deskFade > 0;
            ovShow(g_desk, on); ovShow(g_keyb, on && menuFade < 1); ovShow(g_gear, on); ovShow(g_lock, on); ovShow(g_menu, on && menuFade > 0);
            ovShow(g_wrist, wristVis);
            ovShow(g_ring, (g_recording && menuFade >= 1) || cal.introT >= 0);
        }
        POINT mp; RECT dr = g_cap.desc.DesktopCoordinates;
        bool showReal = mouseMode && vis && g_desk.shown && GetCursorPos(&mp) && mp.x >= dr.left && mp.x < dr.right && mp.y >= dr.top && mp.y < dr.bottom;
        CURSORINFO ci{}; ci.cbSize = sizeof ci;
        bool pointerShown = showReal && GetCursorInfo(&ci) && (ci.flags & CURSOR_SHOWING) && ci.hCursor;
        if (pointerShown && ci.hCursor != lastHc) {
            if (drawMousePointer(cMouse, ci.hCursor, hotX, hotY)) { setTex(g_mouse.h, cMouse.tex); lastHc = ci.hCursor; }
            else pointerShown = false;
        }
        if (pointerShown) {
            // the pointer image at its true size on the desktop, its hotspot on the mouse position
            float pxm = g_desk.w / (float)(dr.right - dr.left);
            float cxp = mp.x - hotX + MCUR_PX / 2.0f - dr.left, cyp = mp.y - hotY + MCUR_PX / 2.0f - dr.top;
            g_mouse.w = MCUR_PX * pxm;
            g_mouse.pose = onSurface(g_desk, cxp * pxm - g_desk.w / 2, g_desk.hgt() / 2 - cyp * pxm, 0.004f);
            ovPlace(g_mouse);
        }
        ovShow(g_mouse, pointerShown);
        if (showReal) {
            ovShow(g_cursor, false);
        } else if (panel != P_NONE && panel != P_WRIST) {
            Ov& o = panel == P_DESK ? g_desk : (panel == P_KEYB ? g_keyb : (panel == P_GEAR ? g_gear : panel == P_LOCK ? g_lock : g_menu));
            float cl = clampf(lx, -o.w / 2, o.w / 2), cy = clampf(ly, -o.hgt() / 2, o.hgt() / 2);
            g_cursor.pose = onSurface(o, cl, cy, 0.004f);
            g_cursor.w = 0.012f * clampf(best, 0.5f, 3.0f);
            ovPlace(g_cursor); ovShow(g_cursor, true);
        } else ovShow(g_cursor, false);

        // status once a second
        if (t >= statusAt) {
            uint64_t c = g_gazeCount; int rate = (int)(c - lastCount); lastCount = c; statusAt = t + 1.0;
            bool ok = rate > 0;
            if (ok != eyeOk) { eyeOk = ok; logf(ok ? "eye data arriving (%d/s)" : "no eye data, the right controller points (%d/s)", rate); }
            // the panel's status shows states, never counters, so an open panel at rest is not redrawn every second
            uint64_t fc = g_fwdCount; bool fwd = fc != lastFwd; lastFwd = fc;
            int es = ok ? 1 : 0, fs = !fwd ? 0 : (t - g_fwdRefusedT.load() < 3 ? 2 : 1);
            if (fs != g_faceState) logf(fs == 1 ? "face data forwarded to port %d" : fs == 2 ? "nothing listens on port %d: the forwarded data is refused" : "no data to forward to port %d", g_oscForward.load());
            if (es != g_eyeState || fs != g_faceState) { g_eyeState = es; g_faceState = fs; if (menuOpen) menuDirty = true; }
            // no eye data 15 s into a run with the headset tracking: say where eye tracking is turned on, once a run,
            // and open the settings, whose status column shows the same steps
            if (!ok && hmdOk) { if (eyeMissingSince < 0) eyeMissingSince = t; } else eyeMissingSince = -1;
            if (!eyeHintShown && eyeMissingSince >= 0 && t - eyeMissingSince > 15) {
                eyeHintShown = true;
                vr::VRNotificationId id;
                vr::VRNotifications()->CreateNotification(g_desk.h, 0, vr::EVRNotificationType_Transient,
                    "SC Overlay gets no eye data. On the Quest Pro: Settings > Movement tracking > Eye tracking on, and allow eye tracking for Steam Link (Settings > Apps > Permissions).",
                    vr::EVRNotificationStyle_None, nullptr, &id);
                if (g_cfg.visible && !menuOpen) { menuOpen = true; menuDirty = gearDirty = true; grabThumbs(); }
                logf("no eye data for 15 s: told where to turn eye tracking on");
            }
            // never calibrated: the first calibration starts by itself, once, as soon as eye data arrives and the desktop shows
            if (!autoCalDone && g_calRuns.empty() && ok && vis && g_cap.tex && cal.step < 0 && cal.introT < 0 && !g_recording) {
                autoCalDone = true; cal.introT = t; cal.fillShown = -1; drawGuide(cGuide, CAL_TITLE, CAL_TEXT); setTex(g_guide.h, cGuide.tex);
                menuDirty = true; logf("no eye calibration yet: the first one starts by itself");
            }
        }
        if (keybDirty && vis) {
            drawKeyboard(cKeyb, hoverKey, pressedKey); setTex(g_keyb.h, cKeyb.tex); keybDirty = false;
            float a = (float)kbH() / KB_W;
            if (a != g_keyb.aspect) {  // fn showed or hid the F row: only the drawn rows are shown
                g_keyb.aspect = a;
                vr::VRTextureBounds_t tb{ 0, 0, 1, (float)kbH() / KB_H_FN };
                vr::VROverlay()->SetOverlayTextureBounds(g_keyb.h, &tb);
            }
        }
        if (gearDirty && vis) { drawGear(cGear, gearHover, menuOpen); setTex(g_gear.h, cGear.tex); gearDirty = false; }
        if (lockDirty && vis) { drawLock(cLock, lockHover, g_cfg.moveLocked); setTex(g_lock.h, cLock.tex); lockDirty = false; }
        if (menuDirty && menuOpen) { drawMenu(cMenu, menuHover, menuPressed, cal.introT >= 0 ? -2 : cal.step, CAL_N); setTex(g_menu.h, cMenu.tex); menuDirty = false; }
        if (wristDirty && wristVis) {
            drawPalm(cPalm, palmDone ? 1.0f : palmDwell); setTex(g_wrist.h, cPalm.tex);
            wristDirty = false;
        }

        if (configDirty && !grabbing) {
            g_cfg.desk.pose = g_desk.pose; g_cfg.desk.width = g_desk.w;
            saveConfig(); configDirty = false;
        }

        WaitForSingleObject(timer, 100);
    }

    if (ms.down) mouseEvent(ms.px, ms.py, MOUSEEVENTF_LEFTUP);
    if (configDirty) { g_cfg.desk.pose = g_desk.pose; g_cfg.desk.width = g_desk.w; saveConfig(); }
    g_run = false;
    closesocket(g_oscIn.load());
    osc.join();
    PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
    hookT.join();
    vr::VR_Shutdown();
    logf("bye");
    return 0;
}
