#pragma once
#include "raylib.h"

struct SpeedLine {
    float x, y, len, alpha, speed;
};

class Effects {
public:
    Effects();
    void update(float dt, float speedPct, bool boosting);
    void drawSpeedLines(int W, int H, float speedPct, bool boosting);
    void drawBoostFlash(int W, int H, bool boosting, float boostFuel);
    void drawScreenShake(float& camOffX, float& camOffY,
                         bool boosting, float dt);
    bool isRaining() const { return m_raining; }
    void setRaining(bool r) { m_raining = r; }
    void drawRain(int W, int H, float speed);

private:
    SpeedLine m_lines[40];
    float     m_shakeTimer  = 0.f;
    float     m_shakeAmount = 0.f;
    bool      m_raining     = false;
    struct RainDrop { float x,y,spd; };
    RainDrop  m_drops[200];
};