#include "OncomingTraffic.hpp"
#include <cmath>
#include <cstdlib>
#include <algorithm>

static float frand() { return (float)rand()/RAND_MAX; }

static Color randomCarColor() {
    Color colors[] = {
        {0,   200, 255, 255},  // cyan
        {255, 50,  150, 255},  // pink
        {255, 150, 0,   255},  // orange
        {100, 255, 80,  255},  // green
        {255, 255, 80,  255},  // yellow
        {200, 80,  255, 255},  // purple
    };
    return colors[rand() % 6];
}

OncomingTraffic::OncomingTraffic() {
    reset();
}

void OncomingTraffic::reset() {
    m_cars.clear();
    m_spawnTimer = SPAWN_INTERVAL;
}

void OncomingTraffic::spawnCar(float playerZ, float playerSpeed) {
    // Oncoming cars spawn ahead in the OPPOSITE lane (left side)
    // Player drives on right side, oncoming on left
    OncomingCar c;
    // Random left lane: -LANE_W or 0 (oncoming side)
    int lane = rand() % 2; // 0 or 1 (left two lanes)
    c.x = -LANE_W + lane * LANE_W;
    c.z = playerZ + 120.f + frand() * 60.f; // spawn ahead
    c.speed = 15.f + frand() * 20.f + playerSpeed * 0.3f;
    c.bodyColor = randomCarColor();
    c.active = true;
    m_cars.push_back(c);
}

void OncomingTraffic::update(float dt, float playerZ, float playerSpeed) {
    m_spawnTimer -= dt;
    if (m_spawnTimer <= 0.f) {
        spawnCar(playerZ, playerSpeed);
        // Vary interval based on speed
        m_spawnTimer = std::max(1.5f, SPAWN_INTERVAL - playerSpeed * 0.05f);
    }

    for (auto& c : m_cars) {
        if (!c.active) continue;
        c.z -= c.speed * dt; // moves toward player (negative Z)
    }

    // Remove cars far behind player
    m_cars.erase(
        std::remove_if(m_cars.begin(), m_cars.end(),
            [playerZ](const OncomingCar& c) {
                return c.z < playerZ - 30.f;
            }),
        m_cars.end());
}

void OncomingTraffic::drawCar(const OncomingCar& c, float brightness) {
    float b  = brightness;
    float x  = c.x;
    float y  = 0.25f;
    float z  = c.z;
    Color col = {
        (unsigned char)(c.bodyColor.r * b),
        (unsigned char)(c.bodyColor.g * b),
        (unsigned char)(c.bodyColor.b * b),
        255
    };

    // Body
    DrawCube({x, y+0.22f, z},       1.9f,  0.30f, 4.0f,  col);
    DrawCube({x, y+0.48f, z-0.2f},  1.65f, 0.24f, 1.9f,  col);

    // Windshield (facing player = rear of oncoming car faces player)
    DrawCube({x, y+0.48f, z-1.15f}, 1.58f, 0.20f, 0.04f,
             Color{60, 140, 200, 160});

    // Headlights (front = away from player)
    DrawCube({x-0.65f, y+0.26f, z+2.0f}, 0.30f, 0.07f, 0.04f,
             Color{255, 240, 180, 240});
    DrawCube({x+0.65f, y+0.26f, z+2.0f}, 0.30f, 0.07f, 0.04f,
             Color{255, 240, 180, 240});

    // Tail lights (rear = facing player)
    DrawCube({x-0.62f, y+0.26f, z-2.0f}, 0.28f, 0.07f, 0.04f,
             Color{255, 0, 60, 230});
    DrawCube({x+0.62f, y+0.26f, z-2.0f}, 0.28f, 0.07f, 0.04f,
             Color{255, 0, 60, 230});

    // Wheels
    Color tire = {15, 15, 15, 255};
    Color rim  = {140, 140, 150, 255};
    DrawCylinderEx({x-0.95f,y,z+1.2f},{x+0.95f,y,z+1.2f},0.34f,0.34f,14,tire);
    DrawCylinderEx({x-0.95f,y,z-1.2f},{x+0.95f,y,z-1.2f},0.34f,0.34f,14,tire);
    DrawCylinder({x-0.96f,y,z+1.2f},0.20f,0.20f,0.22f,8,rim);
    DrawCylinder({x+0.96f,y,z+1.2f},0.20f,0.20f,0.22f,8,rim);
    DrawCylinder({x-0.96f,y,z-1.2f},0.20f,0.20f,0.22f,8,rim);
    DrawCylinder({x+0.96f,y,z-1.2f},0.20f,0.20f,0.22f,8,rim);
}

void OncomingTraffic::draw(float brightness) {
    for (const auto& c : m_cars) {
        if (c.active) drawCar(c, brightness);
    }
}

bool OncomingTraffic::checkCollision(float playerX, float playerZ, int playerLane) {
    for (auto& c : m_cars) {
        if (!c.active) continue;
        float dx = fabsf(c.x - playerX);
        float dz = fabsf(c.z - playerZ);
        if (dx < 2.0f && dz < 3.5f) {
            c.active = false;
            return true;
        }
    }
    return false;
}