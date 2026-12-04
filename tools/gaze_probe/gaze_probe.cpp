// gaze_probe: asks SteamVR for eye gaze through an "eyetracking" input action bound to /user/head/eyetracking,
// and reads Virtual Desktop's shared memory beside it. Prints head-relative yaw/pitch twice a second.
// usage: gaze_probe.exe <seconds> <workdir>
#include <windows.h>
#include <openvr/openvr.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>

static void dirAngles(float x, float y, float z, float& yaw, float& pit) {
    float l = std::sqrt(x * x + y * y + z * z); if (l < 1e-6f) { yaw = pit = 0; return; }
    x /= l; y /= l; z /= l; yaw = std::atan2(x, -z) * 57.2958f; pit = std::atan2(y, std::sqrt(x * x + z * z)) * 57.2958f;
}
// world vector into head space: R^T * v
static void toHead(const vr::HmdMatrix34_t& m, float wx, float wy, float wz, float& x, float& y, float& z) {
    x = m.m[0][0] * wx + m.m[1][0] * wy + m.m[2][0] * wz;
    y = m.m[0][1] * wx + m.m[1][1] * wy + m.m[2][1] * wz;
    z = m.m[0][2] * wx + m.m[1][2] * wy + m.m[2][2] * wz;
}
static void quatFwd(const float* q, float& x, float& y, float& z) {  // rotate (0,0,-1) by q (xyzw)
    float qx = q[0], qy = q[1], qz = q[2], qw = q[3];
    x = -(2 * (qx * qz + qw * qy)); y = -(2 * (qy * qz - qw * qx)); z = -(1 - 2 * (qx * qx + qy * qy));
}

int main(int argc, char** argv) {
    double seconds = argc > 1 ? atof(argv[1]) : 20.0;
    std::string dir = argc > 2 ? argv[2] : ".";
    setvbuf(stdout, nullptr, _IONBF, 0);
    vr::EVRInitError err = vr::VRInitError_None;
    vr::VR_Init(&err, vr::VRApplication_Background);
    if (err != vr::VRInitError_None) { printf("VR_Init failed: %s\n", vr::VR_GetVRInitErrorAsEnglishDescription(err)); return 1; }
    char ct[256] = {}, model[256] = {}, drv[256] = {};
    vr::VRSystem()->GetStringTrackedDeviceProperty(0, vr::Prop_ControllerType_String, ct, sizeof ct);
    vr::VRSystem()->GetStringTrackedDeviceProperty(0, vr::Prop_ModelNumber_String, model, sizeof model);
    vr::VRSystem()->GetStringTrackedDeviceProperty(0, vr::Prop_TrackingSystemName_String, drv, sizeof drv);
    vr::ETrackedPropertyError pe; bool eg = vr::VRSystem()->GetBoolTrackedDeviceProperty(0, vr::Prop_SupportsXrEyeGazeInteraction_Bool, &pe);
    printf("HMD controller type '%s', model '%s', driver '%s', SupportsXrEyeGaze=%d (err %d)\n", ct, model, drv, eg, (int)pe);
    std::string bind = std::string("{ \"controller_type\": \"") + ct + "\", \"bindings\": { \"/actions/probe\": { \"eyetracking\": [ { \"path\": \"/user/head/eyetracking\", \"output\": \"/actions/probe/in/gaze\" } ] } } }";
    std::ofstream(dir + "\\bindings_hmd.json") << bind;
    std::ofstream(dir + "\\actions.json") << std::string("{ \"default_bindings\": [ { \"controller_type\": \"") + ct +
        "\", \"binding_url\": \"bindings_hmd.json\" } ], \"actions\": [ { \"name\": \"/actions/probe/in/gaze\", \"type\": \"eyetracking\" } ], \"action_sets\": [ { \"name\": \"/actions/probe\", \"usage\": \"single\" } ], \"localization\": [] }";
    auto* in = vr::VRInput();
    printf("SetActionManifestPath = %d\n", (int)in->SetActionManifestPath((dir + "\\actions.json").c_str()));
    vr::VRActionSetHandle_t set = 0; vr::VRActionHandle_t gaze = 0;
    printf("set %d, action %d\n", (int)in->GetActionSetHandle("/actions/probe", &set), (int)in->GetActionHandle("/actions/probe/in/gaze", &gaze));

    HANDLE vdMap = nullptr; const uint8_t* vd = nullptr;
    DWORD t0 = GetTickCount(); int lastErr = -999, n = 0, ok = 0, vdOk = 0;
    while ((GetTickCount() - t0) / 1000.0 < seconds) {
        if (!vd) {
            vdMap = OpenFileMappingW(FILE_MAP_READ, FALSE, L"VirtualDesktop.BodyState");
            if (vdMap) { vd = (const uint8_t*)MapViewOfFile(vdMap, FILE_MAP_READ, 0, 0, 360); printf("VD shared memory opened: %s\n", vd ? "yes" : "map failed"); }
        }
        vr::VRActiveActionSet_t as{}; as.ulActionSet = set; in->UpdateActionState(&as, sizeof as, 1);
        vr::VREyeTrackingData_t d{};
        int e = (int)in->GetEyeTrackingDataRelativeToNow(gaze, vr::TrackingUniverseStanding, 0.f, &d, sizeof d);
        if (e != lastErr) { printf("GetEyeTrackingData = %d\n", e); lastErr = e; }
        vr::TrackedDevicePose_t hp[1];
        vr::VRSystem()->GetDeviceToAbsoluteTrackingPose(vr::TrackingUniverseStanding, 0, hp, 1);
        n++;
        bool print = (n % 25 == 0);
        if (e == 0 && d.bValid) {
            ok++;
            if (print) {
                float wx = d.vGazeTarget.v[0] - d.vGazeOrigin.v[0], wy = d.vGazeTarget.v[1] - d.vGazeOrigin.v[1], wz = d.vGazeTarget.v[2] - d.vGazeOrigin.v[2], x, y, z, yw, pt;
                toHead(hp[0].mDeviceToAbsoluteTracking, wx, wy, wz, x, y, z); dirAngles(x, y, z, yw, pt);
                printf("STEAMVR active=%d tracked=%d head yaw %+6.1f pitch %+6.1f\n", d.bActive, d.bTracked, yw, pt);
            }
        } else if (print) printf("STEAMVR no valid gaze (err %d, active=%d valid=%d)\n", e, d.bActive, d.bValid);
        if (vd) {
            bool lv = vd[292] != 0, rv = vd[293] != 0;
            if (lv || rv) {
                vdOk++;
                if (print) {
                    float q[4]; float sx = 0, sy = 0, sz = 0, x, y, z;
                    for (int k = 0; k < 2; k++) { if (!(k ? rv : lv)) continue; memcpy(q, vd + (k ? 324 : 296), 16); quatFwd(q, x, y, z); sx += x; sy += y; sz += z; }
                    float yw, pt; dirAngles(sx, sy, sz, yw, pt);
                    printf("VD L%d R%d raw yaw %+6.1f pitch %+6.1f\n", lv, rv, yw, pt);
                }
            } else if (print) printf("VD eyes not valid (flags %u)\n", vd[0]);
        }
        Sleep(20);
    }
    printf("%d polls, %d SteamVR gaze samples, %d VD samples\n", n, ok, vdOk);
    vr::VR_Shutdown();
    return 0;
}
