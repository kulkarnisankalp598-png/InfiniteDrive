#include "Car.hpp"
#include "raymath.h"
#include <cmath>
#include <algorithm>

static constexpr float LANE_W = 4.f;

Car::Car() { reset(); }

void Car::reset() {
    m_pos         = {0.f, 0.25f, 2.f};
    m_speed       = 0.f;
    m_topSpeed    = 0.f;
    m_lean        = 0.f;
    m_lane        = 1;
    m_targetLane  = 0.f;
    m_distance    = 0.0;
    m_boostFuel   = BOOST_MAX;
    m_boosting    = false;
    m_braking     = false;
    m_switchLeft  = m_switchRight = false;
    m_dead        = false;
}

void Car::nextCameraMode() {
    m_camMode = (ViewMode)(((int)m_camMode + 1) % 3);
}

void Car::update(float dt, float roadCurve) {
    if (m_dead) return;

    // Lane switching
    if (IsKeyPressed(KEY_RIGHT) && !m_switchLeft && m_lane > 0) {
        m_lane--; m_switchLeft = true;
    } else if (!IsKeyDown(KEY_RIGHT)) m_switchLeft = false;

    if (IsKeyPressed(KEY_LEFT) && !m_switchRight && m_lane < 2) {
        m_lane++; m_switchRight = true;
    } else if (!IsKeyDown(KEY_LEFT)) m_switchRight = false;

    float laneX[3] = {-LANE_W, 0.f, LANE_W};
    m_targetLane   = laneX[m_lane];
    m_pos.x       += (m_targetLane - m_pos.x) * 6.f * dt;

    // Speed
    m_braking = false;
    if (IsKeyDown(KEY_UP))
        m_topSpeed = std::min(m_topSpeed + 18.f*dt, MAX_SPEED);
    if (IsKeyDown(KEY_DOWN)) {
        m_topSpeed = std::max(m_topSpeed - 28.f*dt, 0.f);
        m_braking  = m_speed > 2.f;
    }

    // Boost — only affects speed, NOT position
    m_boosting = false;
    if (IsKeyDown(KEY_SPACE) && m_boostFuel > 0.f && m_topSpeed > 5.f) {
        m_boosting  = true;
        m_boostFuel = std::max(0.f, m_boostFuel - dt);
    } else {
        m_boostFuel = std::min(BOOST_MAX, m_boostFuel + dt * BOOST_REGEN * 0.5f);
    }

    float target    = m_boosting
        ? std::min(BOOST_SPEED, m_topSpeed * 1.5f)
        : m_topSpeed;
    float accelRate = m_braking ? 4.5f : 2.f;
    m_speed += (target - m_speed) * accelRate * dt;
    m_speed  = std::max(0.f, std::min(m_speed,
               m_boosting ? BOOST_SPEED : MAX_SPEED));

    // ALWAYS lock Y to ground — no exceptions
    m_pos.y = 0.25f;
    m_pos.z += m_speed * dt;
    m_distance += m_speed * dt;

    // Lean
    float leanTarget = (m_targetLane - m_pos.x) * 9.f;
    m_lean += (leanTarget - m_lean) * 6.f * dt;
}

Camera3D Car::getCamera() const {
    // Camera never changes Y based on boost — always fixed relative to car
    Camera3D cam;
    float x = m_pos.x, y = 0.25f, z = m_pos.z; // use fixed Y
    switch (m_camMode) {
        case ViewMode::ThirdPerson:
            cam.position = {x*0.45f, y+2.0f,  z-5.5f};
            cam.target   = {x*0.2f,  y+0.4f,  z+22.f};
            break;
        case ViewMode::FirstPerson:
            cam.position = {x,       y+1.05f, z+0.4f};
            cam.target   = {x,       y+0.95f, z+28.f};
            break;
        case ViewMode::Hood:
            cam.position = {x,       y+0.48f, z-0.2f};
            cam.target   = {x,       y+0.44f, z+28.f};
            break;
    }
    cam.up         = {0.f, 1.f, 0.f};
    cam.fovy       = 70.f;
    cam.projection = CAMERA_PERSPECTIVE;
    return cam;
}

void Car::draw(float brightness) {
    float b = brightness;
    auto dim = [b](Color c) -> Color {
        return {(unsigned char)(c.r*b),
                (unsigned char)(c.g*b),
                (unsigned char)(c.b*b), 255};
    };

    float x = m_pos.x;
    float y = 0.25f; // always draw at ground level
    float z = m_pos.z;

    // Underglow
    Color glowCol = m_boosting
        ? Color{180, 0, 255, 70}
        : Color{100, 0, 200, 40};
    DrawSphere({x, y-0.18f, z}, 1.6f, glowCol);

    // Body
    DrawCube({x,       y+0.22f, z},       2.1f,  0.32f, 4.6f,  dim({135, 0, 195}));
    DrawCube({x,       y+0.50f, z-0.25f}, 1.82f, 0.26f, 2.1f,  dim({115, 0, 175}));
    DrawCube({x,       y+0.14f, z+1.85f}, 2.1f,  0.09f, 0.85f, dim({125, 0, 185}));
    DrawCube({x,       y+0.14f, z-1.95f}, 2.1f,  0.09f, 0.75f, dim({125, 0, 185}));

    // Side sills
    DrawCube({x-1.08f, y+0.08f, z},       0.05f, 0.10f, 4.1f,  dim({90,  0, 140}));
    DrawCube({x+1.08f, y+0.08f, z},       0.05f, 0.10f, 4.1f,  dim({90,  0, 140}));

    // Front splitter
    DrawCube({x,       y+0.04f, z+2.3f},  2.1f,  0.04f, 0.18f, dim({80,  0, 120}));

    // Windshield
    DrawCube({x,       y+0.50f, z+0.92f}, 1.76f, 0.21f, 0.05f,
             Color{60, 140, 200, 190});
    // Rear window
    DrawCube({x,       y+0.50f, z-1.22f}, 1.76f, 0.21f, 0.05f,
             Color{60, 140, 200, 150});
    // Side windows
    DrawCube({x-1.0f,  y+0.50f, z-0.25f}, 0.04f, 0.18f, 1.6f,
             Color{60, 140, 200, 120});
    DrawCube({x+1.0f,  y+0.50f, z-0.25f}, 0.04f, 0.18f, 1.6f,
             Color{60, 140, 200, 120});

    // Headlights
    DrawCube({x-0.72f, y+0.26f, z+2.28f}, 0.35f, 0.08f, 0.04f,
             Color{0, 220, 255, 255});
    DrawCube({x+0.72f, y+0.26f, z+2.28f}, 0.35f, 0.08f, 0.04f,
             Color{0, 220, 255, 255});
    DrawCube({x,       y+0.20f, z+2.30f}, 1.6f,  0.03f, 0.03f,
             Color{0, 180, 255, 180});

    // Tail lights
    unsigned char tlR = m_braking ? 255 : 180;
    Color tlCol = {tlR, 0, (unsigned char)(m_braking ? 60 : 120), 220};
    DrawCube({x-0.70f, y+0.26f, z-2.28f}, 0.35f, 0.08f, 0.04f, tlCol);
    DrawCube({x+0.70f, y+0.26f, z-2.28f}, 0.35f, 0.08f, 0.04f, tlCol);
    if (m_braking) {
        DrawCube({x, y+0.22f, z-2.30f},   1.8f,  0.03f, 0.03f,
                 Color{255, 0, 80, 200});
    }

    // Rear wing
    DrawCube({x,       y+0.72f, z-1.98f}, 2.3f,  0.055f, 0.32f, dim({75, 0, 115}));
    DrawCube({x-1.05f, y+0.56f, z-1.98f}, 0.055f,0.28f,  0.20f, dim({75, 0, 115}));
    DrawCube({x+1.05f, y+0.56f, z-1.98f}, 0.055f,0.28f,  0.20f, dim({75, 0, 115}));

    // Wheels
    Color tireCol   = dim({12, 12, 12});
    Color rimCol    = m_boosting
        ? Color{(unsigned char)(180*b), 0, (unsigned char)(255*b), 255}
        : dim({160, 160, 170});
    Color brakeDisc = dim({160, 30, 30});

    auto drawWheel = [&](float wx, float wz) {
        DrawCylinderEx({wx-0.13f, y, wz}, {wx+0.13f, y, wz},
                       0.38f, 0.38f, 20, tireCol);
        DrawCylinder({wx, y, wz}, 0.24f, 0.24f, 0.27f, 10, rimCol);
        DrawCylinder({wx, y, wz}, 0.14f, 0.14f, 0.28f, 8,  brakeDisc);
    };

    drawWheel(x-1.04f, z+1.42f);
    drawWheel(x+1.04f, z+1.42f);
    drawWheel(x-1.04f, z-1.42f);
    drawWheel(x+1.04f, z-1.42f);

    // Exhausts
    Color exhBase = dim({55, 55, 60});
    DrawCylinder({x-0.38f, y+0.07f, z-2.28f}, 0.09f, 0.09f, 0.12f, 7, exhBase);
    DrawCylinder({x+0.38f, y+0.07f, z-2.28f}, 0.09f, 0.09f, 0.12f, 7, exhBase);

    if (m_boosting) {
        unsigned char fa = (unsigned char)(150 + sinf(GetTime()*20)*80);
        DrawSphere({x-0.38f, y+0.07f, z-2.34f}, 0.14f, {255, 120, 0, fa});
        DrawSphere({x+0.38f, y+0.07f, z-2.34f}, 0.14f, {255, 120, 0, fa});
    }
}