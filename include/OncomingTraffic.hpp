#pragma once
#include "raylib.h"
#include <vector>

struct OncomingCar {
    float x;
    float z;
    float speed;
    Color bodyColor;
    bool  active = true;
};

class OncomingTraffic {
public:
    static constexpr float SPAWN_INTERVAL = 4.f;
    static constexpr float LANE_W         = 4.f;

    OncomingTraffic();
    void update(float dt, float playerZ, float playerSpeed);
    void draw(float brightness);
    bool checkCollision(float playerX, float playerZ, int playerLane);
    void reset();

private:
    std::vector<OncomingCar> m_cars;
    float m_spawnTimer = 0.f;
    void  spawnCar(float playerZ, float playerSpeed);

    static void drawCar(const OncomingCar& c, float brightness);
};