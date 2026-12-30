#include "raylib.h"
#include <algorithm>
#include <cmath>
#include <vector>

struct Car {
    Vector3 position{};
    float yaw = 0.0f;
    float speed = 0.0f;
    float steer = 0.0f;
    Color color = RED;
};

static float ClampF(float v, float lo, float hi) {
    return std::max(lo, std::min(v, hi));
}

int main() {
    const int screenW = 1440, screenH = 900;
    InitWindow(screenW, screenH, "NEON RUN - Native Circuit");
    SetTargetFPS(120);

    Camera3D camera{};
    camera.position = {0.0f, 9.0f, 15.0f};
    camera.target = {0.0f, 0.0f, 0.0f};
    camera.up = {0.0f, 1.0f, 0.0f};
    camera.fovy = 58.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    Car player;
    player.position = {0.0f, 0.55f, 0.0f};
    player.color = SKYBLUE;

    std::vector<Car> rivals;
    for (int i = 0; i < 5; ++i) {
        Car c;
        c.position = {-5.0f + i * 2.5f, 0.55f, -24.0f - i * 17.0f};
        c.yaw = PI;
        c.speed = 28.0f + i * 1.8f;
        c.color = (i % 2) ? ORANGE : MAROON;
        rivals.push_back(c);
    }

    std::vector<Vector3> cones;
    for (int i = 0; i < 12; ++i) {
        float z = -45.0f - i * 34.0f;
        float x = (i % 2 == 0) ? -10.0f : 10.0f;
        cones.push_back({x, 0.0f, z});
    }

    float cameraYaw = 0.0f;
    float bestSpeed = 0.0f;

    auto drawCar = [](const Car& c, bool isPlayer) {
        Vector3 p = c.position;
        DrawCube({p.x, p.y, p.z}, 2.0f, 0.75f, 4.1f, c.color);
        DrawCube({p.x, p.y + 0.52f, p.z - 0.25f}, 1.45f, 0.62f, 1.9f,
                 isPlayer ? Color{25, 45, 65, 255} : DARKGRAY);
        for (int side : {-1, 1}) for (int axle : {-1, 1}) {
            DrawCylinder({p.x + side * 1.02f, p.y - 0.12f, p.z + axle * 1.25f},
                         0.38f, 0.38f, 0.28f, 12, BLACK);
        }
        DrawCube({p.x, p.y + 0.08f, p.z - 2.08f}, 1.25f, 0.18f, 0.08f, YELLOW);
    };

    while (!WindowShouldClose()) {
        float dt = std::min(GetFrameTime(), 1.0f / 30.0f);
        bool left = IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT);
        bool right = IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT);
        bool throttle = IsKeyDown(KEY_W) || IsKeyDown(KEY_UP);
        bool brake = IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN);

        float steerInput = (right ? 1.0f : 0.0f) - (left ? 1.0f : 0.0f);
        float steerTarget = steerInput * 0.48f;
        player.steer += (steerTarget - player.steer) * (1.0f - std::exp(-2.2f * dt));

        if (throttle) player.speed += 23.0f * dt;
        else player.speed -= 3.0f * dt;
        if (brake) player.speed -= 42.0f * dt;
        player.speed = ClampF(player.speed, 0.0f, 82.0f);

        float speedFactor = player.speed / 82.0f;
        player.yaw += player.steer * (0.28f + speedFactor * 0.62f) * dt;
        Vector3 forward = {std::sin(player.yaw), 0.0f, -std::cos(player.yaw)};
        player.position.x = ClampF(player.position.x + forward.x * player.speed * dt, -11.0f, 11.0f);
        player.position.z += forward.z * player.speed * dt;

        for (size_t i = 0; i < rivals.size(); ++i) {
            Car& r = rivals[i];
            r.position.z += (player.speed - r.speed) * dt * 0.55f;
            r.position.x += std::sin(GetTime() * 0.65 + i * 1.7) * 0.55f * dt;
            if (r.position.z > 30.0f) r.position.z -= 260.0f;
            if (r.position.z < -260.0f) r.position.z += 260.0f;
        }

        for (const Vector3& cone : cones) {
            if (std::abs(player.position.x - cone.x) < 1.5f &&
                std::abs(player.position.z - cone.z) < 2.2f) player.speed *= 0.985f;
        }

        bestSpeed = std::max(bestSpeed, player.speed);
        cameraYaw += (player.yaw - cameraYaw) * (1.0f - std::exp(-2.0f * dt));
        camera.position = {player.position.x - std::sin(cameraYaw) * 8.0f, 6.5f,
                           player.position.z + std::cos(cameraYaw) * 12.0f};
        camera.target = {player.position.x, 0.6f, player.position.z - 8.0f};

        BeginDrawing();
        ClearBackground({10, 14, 23, 255});
        BeginMode3D(camera);

        DrawCube({0.0f, -0.18f, -110.0f}, 25.0f, 0.3f, 300.0f, DARKGRAY);
        DrawCube({-13.0f, -0.12f, -110.0f}, 1.2f, 0.25f, 300.0f, RED);
        DrawCube({13.0f, -0.12f, -110.0f}, 1.2f, 0.25f, 300.0f, RED);
        for (int z = -250; z < 30; z += 12)
            DrawCube({0.0f, 0.0f, (float)z}, 0.18f, 0.025f, 5.5f, RAYWHITE);

        for (int z = -250; z < 30; z += 18) {
            DrawCube({-14.2f, 0.65f, (float)z}, 0.45f, 1.3f, 15.0f, LIGHTGRAY);
            DrawCube({14.2f, 0.65f, (float)z}, 0.45f, 1.3f, 15.0f, LIGHTGRAY);
        }
        for (const Vector3& cone : cones) {
            DrawCylinder({cone.x, 0.38f, cone.z}, 0.48f, 0.10f, 0.76f, 16, ORANGE);
            DrawCylinder({cone.x, 0.82f, cone.z}, 0.10f, 0.48f, 0.18f, 16, ORANGE);
            DrawCylinder({cone.x, 0.72f, cone.z}, 0.28f, 0.20f, 0.13f, 16, RAYWHITE);
        }

        for (const Car& r : rivals) drawCar(r, false);
        drawCar(player, true);
        EndMode3D();

        DrawRectangle(18, 18, 330, 104, Fade(BLACK, 0.65f));
        DrawText("NEON RUN | NATIVE CIRCUIT", 32, 30, 18, SKYBLUE);
        DrawText(TextFormat("SPEED  %03.0f km/h", player.speed * 3.6f), 32, 60, 23, RAYWHITE);
        DrawText("WASD / ARROWS: DRIVE   ESC: QUIT", 32, 94, 13, LIGHTGRAY);
        DrawFPS(screenW - 85, 18);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
