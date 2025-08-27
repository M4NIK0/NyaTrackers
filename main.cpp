#include <iostream>
// #include <libconfig.h++>
#include <openvr.h>
#include <iostream>
#include <iostream>
#include <thread>
#include <chrono>
#include <raylib-cpp.hpp>

int main()
{
    bool display_enabled = true;
    bool isVREnabled = false;

    // Init simple 3D window
    // Initialize window
    raylib::Window window(800, 600, "Wireframe Cube Example");

    // Define a camera
    raylib::Camera3D camera(
        { 4.0f, 4.0f, 4.0f }, // Position
        { 0.0f, 0.0f, 0.0f }, // Target
        { 0.0f, 1.0f, 0.0f }, // Up vector
        45.0f,                // FOV
        CAMERA_PERSPECTIVE
    );

    raylib::Vector3 camPos = camera.GetPosition();
    raylib::Vector3 camTarget = camera.GetTarget();

    SetTargetFPS(60);

    vr::IVRSystem* vr_system = nullptr;

    vr::EVRInitError error = vr::VRInitError_None;
    vr_system = vr::VR_Init(&error, vr::VRApplication_Background);

    if (error != vr::VRInitError_None)
        std::cerr << "Unable to init VR runtime: " << vr::VR_GetVRInitErrorAsEnglishDescription(error) << std::endl;
    else
        isVREnabled = true;

    // Draw gizmo roatted to HMD orientation (axes)
    // Compute gizmo end pos using roation matrix from SteamVR (apply rotation matrix to points
    float xend[3] = { 0.0f, 0.0f, 0.0f }; // X axis
    float yend[3] = { 0.0f, 0.0f, 0.0f }; // Y axis
    float zend[3] = { 0.0f, 0.0f, 0.0f }; // Z axis

    float xlhand[3] = { 0.0f, 0.0f, 0.0f };
    float ylhand[3] = { 0.0f, 0.0f, 0.0f };
    float zlhand[3] = { 0.0f, 0.0f, 0.0f };

    float xrhand[3] = { 0.0f, 0.0f, 0.0f };
    float yrhand[3] = { 0.0f, 0.0f, 0.0f };
    float zrhand[3] = { 0.0f, 0.0f, 0.0f };

    float xhmd = 0.0f, yhmd = 0.0f, zhmd = 0.0f;
    float xl = 0.0f, yl = 0.0f, zl = 0.0f;
    float xr = 0.0f, yr = 0.0f, zr = 0.0f;

    while (1)
    {
        if (isVREnabled)
        {
            vr::TrackedDevicePose_t poses[vr::k_unMaxTrackedDeviceCount];
            vr_system->GetDeviceToAbsoluteTrackingPose(
                vr::TrackingUniverseStanding, // "Standing" tracking origin
                0,                            // predicted seconds into the future
                poses,
                vr::k_unMaxTrackedDeviceCount
            );

            // Get HMD pose
            if (poses[vr::k_unTrackedDeviceIndex_Hmd].bPoseIsValid) {
                const vr::HmdMatrix34_t& mat = poses[vr::k_unTrackedDeviceIndex_Hmd].mDeviceToAbsoluteTracking;

                // Position is in the last column of the matrix
                xhmd = mat.m[0][3];
                yhmd = mat.m[1][3];
                zhmd = mat.m[2][3];

                xend[0] = mat.m[0][0] * 1.0f + mat.m[0][1] * 0.0f + mat.m[0][2] * 0.0f;
                xend[1] = mat.m[1][0] * 1.0f + mat.m[1][1] * 0.0f + mat.m[1][2] * 0.0f;
                xend[2] = mat.m[2][0] * 1.0f + mat.m[2][1] * 0.0f + mat.m[2][2] * 0.0f;

                yend[0] = mat.m[0][0] * 0.0f + mat.m[0][1] * 1.0f + mat.m[0][2] * 0.0f;
                yend[1] = mat.m[1][0] * 0.0f + mat.m[1][1] * 1.0f + mat.m[1][2] * 0.0f;
                yend[2] = mat.m[2][0] * 0.0f + mat.m[2][1] * 1.0f + mat.m[2][2] * 0.0f;

                zend[0] = mat.m[0][0] * 0.0f + mat.m[0][1] * 0.0f + mat.m[0][2] * 1.0f;
                zend[1] = mat.m[1][0] * 0.0f + mat.m[1][1] * 0.0f + mat.m[1][2] * 1.0f;
                zend[2] = mat.m[2][0] * 0.0f + mat.m[2][1] * 0.0f + mat.m[2][2] * 1.0f;
            }

            // Get Left controller pose
            if (poses[vr::k_unTrackedDeviceIndex_Hmd + 1].bPoseIsValid)
            {
                const vr::HmdMatrix34_t& mat = poses[vr::k_unTrackedDeviceIndex_Hmd + 1].mDeviceToAbsoluteTracking;
                xl = mat.m[0][3];
                yl = mat.m[1][3];
                zl = mat.m[2][3];
                xlhand[0] = mat.m[0][0] * 0.5f + mat.m[0][1] * 0.0f + mat.m[0][2] * 0.0f;
                xlhand[1] = mat.m[1][0] * 0.5f + mat.m[1][1] * 0.0f + mat.m[1][2] * 0.0f;
                xlhand[2] = mat.m[2][0] * 0.5f + mat.m[2][1] * 0.0f + mat.m[2][2] * 0.0f;

                ylhand[0] = mat.m[0][0] * 0.0f + mat.m[0][1] * 0.5f + mat.m[0][2] * 0.0f;
                ylhand[1] = mat.m[1][0] * 0.0f + mat.m[1][1] * 0.5f + mat.m[1][2] * 0.0f;
                ylhand[2] = mat.m[2][0] * 0.0f + mat.m[2][1] * 0.5f + mat.m[2][2] * 0.0f;

                zlhand[0] = mat.m[0][0] * 0.0f + mat.m[0][1] * 0.0f + mat.m[0][2] * 0.5f;
                zlhand[1] = mat.m[1][0] * 0.0f + mat.m[1][1] * 0.0f + mat.m[1][2] * 0.5f;
                zlhand[2] = mat.m[2][0] * 0.0f + mat.m[2][1] * 0.0f + mat.m[2][2] * 0.5f;
            }

            // Get Right controller pose
            if (poses[vr::k_unTrackedDeviceIndex_Hmd + 2].bPoseIsValid)
            {
                const vr::HmdMatrix34_t& mat = poses[vr::k_unTrackedDeviceIndex_Hmd + 2].mDeviceToAbsoluteTracking;
                xr = mat.m[0][3];
                yr = mat.m[1][3];
                zr = mat.m[2][3];
                xrhand[0] = mat.m[0][0] * 0.5f + mat.m[0][1] * 0.0f + mat.m[0][2] * 0.0f;
                xrhand[1] = mat.m[1][0] * 0.5f + mat.m[1][1] * 0.0f + mat.m[1][2] * 0.0f;
                xrhand[2] = mat.m[2][0] * 0.5f + mat.m[2][1] * 0.0f + mat.m[2][2] * 0.0f;

                yrhand[0] = mat.m[0][0] * 0.0f + mat.m[0][1] * 0.5f + mat.m[0][2] * 0.0f;
                yrhand[1] = mat.m[1][0] * 0.0f + mat.m[1][1] * 0.5f + mat.m[1][2] * 0.0f;
                yrhand[2] = mat.m[2][0] * 0.0f + mat.m[2][1] * 0.5f + mat.m[2][2] * 0.0f;

                zrhand[0] = mat.m[0][0] * 0.0f + mat.m[0][1] * 0.0f + mat.m[0][2] * 0.5f;
                zrhand[1] = mat.m[1][0] * 0.0f + mat.m[1][1] * 0.0f + mat.m[1][2] * 0.5f;
                zrhand[2] = mat.m[2][0] * 0.0f + mat.m[2][1] * 0.0f + mat.m[2][2] * 0.5f;
            }
        }

        // C++: Add this after VR initialization
        vr::IVRChaperone* chaperone = vr::VRChaperone();
        vr::HmdVector3_t boundary[16]; // Max 16 points (usually less)
        uint32_t numPoints = chaperone->GetBounds

        if (numPoints > 1) {
            for (uint32_t i = 0; i < numPoints; ++i) {
                uint32_t next = (i + 1) % numPoints;
                Vector3 p1 = { boundary[i].v[0], boundary[i].v[1], boundary[i].v[2] };
                Vector3 p2 = { boundary[next].v[0], boundary[next].v[1], boundary[next].v[2] };
                DrawLine3D(p1, p2, YELLOW);
            }
        }

        window.BeginDrawing();
        window.ClearBackground(BLACK);


        // Move target with arrow keys taking camera orientation into account
        raylib::Vector3 forward = camTarget - camPos;
        forward.y = 0; // Lock Y movement
        forward = forward.Normalize();
        raylib::Vector3 right = forward.CrossProduct({0, 1, 0}).Normalize();

        if (IsKeyDown(KEY_RIGHT))
        {
            camTarget = camTarget + right * 0.1f;
            camPos = camPos + right * 0.1f;
        }
        if (IsKeyDown(KEY_LEFT))
        {
            camTarget = camTarget - right * 0.1f;
            camPos = camPos - right * 0.1f;
        }
        if (IsKeyDown(KEY_UP))
        {
            camTarget = camTarget + forward * 0.1f;
            camPos = camPos + forward * 0.1f;
        }
        if (IsKeyDown(KEY_DOWN))
        {
            camTarget = camTarget - forward * 0.1f;
            camPos = camPos - forward * 0.1f;
        }

        // Rotate camera around target with mouse
        if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
            Vector2 delta = GetMouseDelta();
            float angleX = delta.x * 0.01f;
            float angleY = delta.y * 0.01f;
            raylib::Vector3 direction = camPos - camTarget;
            float radius = direction.Length();
            float theta = atan2(direction.z, direction.x);
            float phi = acos(direction.y / radius);
            theta -= angleX;
            phi -= angleY;
            if (phi < 0.1f) phi = 0.1f;
            if (phi > 3.13f) phi = 3.13f;
            direction.x = radius * sin(phi) * cos(theta);
            direction.y = radius * cos(phi);
            direction.z = radius * sin(phi) * sin(theta);
            camPos = camTarget + direction;
        }

        // Move camera towards target with mouse wheel
        camPos = camPos + (camTarget - camPos) * (GetMouseWheelMove() * 0.1f);

        camera.SetPosition(camPos);
        camera.SetTarget(camTarget);

        camera.BeginMode();

        // Draw HMD axes
        DrawCubeWires({xhmd, yhmd, zhmd},  0.1f, 0.1f, 0.1f, WHITE); // Small cube at HMD position
        DrawLine3D({xhmd, yhmd, zhmd}, {xhmd + xend[0], yhmd + xend[1], zhmd + xend[2]}, RED); // X axis
        DrawLine3D({xhmd, yhmd, zhmd}, {xhmd + yend[0], yhmd + yend[1], zhmd + yend[2]}, GREEN); // Y axis
        DrawLine3D({xhmd, yhmd, zhmd}, {xhmd + zend[0], yhmd + zend[1], zhmd + zend[2]}, BLUE); // Z axis

        // Draw Left controller axes
        DrawCubeWires({xl, yl, zl}, 0.05f, 0.05f, 0.05f, RED); // Small cube at left controller position
        DrawLine3D({xl, yl, zl}, {xl + xlhand[0], yl + xlhand[1], zl + xlhand[2]}, RED); // X axis
        DrawLine3D({xl, yl, zl}, {xl + ylhand[0], yl + ylhand[1], zl + ylhand[2]}, GREEN); // Y axis
        DrawLine3D({xl, yl, zl}, {xl + zlhand[0], yl + zlhand[1], zl + zlhand[2]}, BLUE); // Z axis

        // Draw Right controller axes
        DrawCubeWires({xr, yr, zr}, 0.05f, 0.05f, 0.05f, BLUE); // Small cube at right controller
        DrawLine3D({xr, yr, zr}, {xr + xrhand[0], yr + xrhand[1], zr + xrhand[2]}, RED); // X axis
        DrawLine3D({xr, yr, zr}, {xr + yrhand[0], yr + yrhand[1], zr + yrhand[2]}, GREEN); // Y axis
        DrawLine3D({xr, yr, zr}, {xr + zrhand[0], yr + zrhand[1], zr + zrhand[2]}, BLUE); // Z axis

        // Draw ground plane
        DrawGrid(10, 1.0f);

        // Draw origin axes
        DrawLine3D({0.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, RED);   // X axis
        DrawLine3D({0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, GREEN); // Y axis
        DrawLine3D({0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, BLUE);  // Z axis

        // Draw camera target axes
        DrawLine3D(camTarget, {camTarget.x + 0.1f, camTarget.y, camTarget.z}, RED);   // X axis
        DrawLine3D(camTarget, {camTarget.x, camTarget.y + 0.1f, camTarget.z}, GREEN); // Y axis
        DrawLine3D(camTarget, {camTarget.x, camTarget.y, camTarget.z + 0.1f}, BLUE);  // Z axis

        camera.EndMode();
        window.EndDrawing();
    }

    vr::VR_Shutdown();
    vr_system = nullptr;
}
