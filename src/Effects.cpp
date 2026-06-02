#include "Effects.hpp"
#include <cmath>
#include <cstdlib>
#include <algorithm>

static float frand() { return (float)rand()/RAND_MAX; }

Effects::Effects() {
    for (auto& l : m_lines) {
        l.x     = frand() * 1280.f;
        l.y     = frand() * 720.f;
        l.len   = 20.f + frand() * 60.f;
        l.alpha = frand();
        l.speed = 200.f + frand() * 400.f;
    }
    for (auto& d : m_drops) {
        d.x = frand() * 1280.f;
        d.y = frand() * 720.f;
        d.spd = 300.f + frand() * 200.f;
    }
}

void Effects::update(float dt, float speedPct, bool boosting) {
    if (boosting) {
        m_shakeTimer  = 0.15f;
        m_shakeAmount = 6.f;
    }
    if (m_shakeTimer > 0.f) {
        m_shakeTimer -= dt;
        m_shakeAmount *= 0.85f;
    } else {
        m_shakeAmount = 0.f;
    }

    for (auto& l : m_lines) {
        l.x    -= l.speed * speedPct * dt;
        l.alpha = speedPct * 0.7f;
        if (l.x < -l.len) {
            l.x   = 1280.f + frand()*200.f;
            l.y   = frand() * 720.f;
            l.len = 20.f + frand()*80.f;
        }
    }
}

void Effects::drawSpeedLines(int W, int H, float speedPct, bool boosting) {
    if (speedPct < 0.3f) return;
    float intensity = (speedPct - 0.3f) / 0.7f;
    Color lineCol = boosting
        ? Color{180, 0, 255, (unsigned char)(intensity*180)}
        : Color{0, 200, 255, (unsigned char)(intensity*120)};

    for (auto& l : m_lines) {
        if (l.alpha < 0.05f) continue;
        Color c = lineCol;
        c.a = (unsigned char)(l.alpha * intensity * 200);
        DrawLineEx({l.x, l.y}, {l.x + l.len*intensity, l.y}, 1.5f, c);
    }
}

void Effects::drawBoostFlash(int W, int H, bool boosting, float boostFuel) {
    if (!boosting) return;
    static float flashPhase = 0.f;
    flashPhase += 0.3f;
    unsigned char a = (unsigned char)(40 + sinf(flashPhase)*20);
    DrawRectangle(0, 0, W, H, {180, 0, 255, a});
    // Edge glow
    for (int i = 0; i < 8; i++) {
        unsigned char ea = (unsigned char)((8-i)*6);
        DrawRectangleLinesEx({(float)i,(float)i,(float)(W-i*2),(float)(H-i*2)},
                             2.f, {180, 0, 255, ea});
    }
}

void Effects::drawScreenShake(float& offX, float& offY, bool boosting, float dt) {
    if (m_shakeAmount < 0.1f) { offX=0; offY=0; return; }
    offX = (frand()-0.5f)*m_shakeAmount*2.f;
    offY = (frand()-0.5f)*m_shakeAmount*2.f;
}

void Effects::drawRain(int W, int H, float speed) {
    if (!m_raining) return;
    for (auto& d : m_drops) {
        d.y += d.spd * GetFrameTime();
        d.x -= speed * 0.5f * GetFrameTime();
        if (d.y > H) { d.y = 0; d.x = frand()*W; }
        if (d.x < 0) { d.x = W; }
        DrawLineEx({d.x, d.y}, {d.x-4, d.y+12}, 1.f, {150,200,255,120});
    }
}