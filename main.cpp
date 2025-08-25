#include <iostream>
#include <libconfig.h++>
#include <openvr.h>
#include <iostream>

int main()
{
    vr::IVRSystem* vr_system = nullptr;

    vr::EVRInitError error = vr::VRInitError_None;
    vr_system = vr::VR_Init(&error, vr::VRApplication_Scene);

    if (error != vr::VRInitError_None) {
        std::cerr << "Unable to init VR runtime: "
                  << vr::VR_GetVRInitErrorAsEnglishDescription(error) << std::endl;
        return -1;
    }

    vr::TrackedDevicePose_t poses[vr::k_unMaxTrackedDeviceCount];
    vr_system->GetDeviceToAbsoluteTrackingPose(
        vr::TrackingUniverseStanding, // "Standing" tracking origin
        0,                            // predicted seconds into the future
        poses,
        vr::k_unMaxTrackedDeviceCount
    );

    if (poses[vr::k_unTrackedDeviceIndex_Hmd].bPoseIsValid) {
        const vr::HmdMatrix34_t& mat = poses[vr::k_unTrackedDeviceIndex_Hmd].mDeviceToAbsoluteTracking;

        // Position is in the last column of the matrix
        float x = mat.m[0][3];
        float y = mat.m[1][3];
        float z = mat.m[2][3];

        std::cout << "HMD Position: (" << x << ", " << y << ", " << z << ")" << std::endl;

        // Orientation can be extracted from the 3x3 rotation part of the matrix
        // (you can convert it to a quaternion if needed)
    }

    vr::VR_Shutdown();
    vr_system = nullptr;
}
