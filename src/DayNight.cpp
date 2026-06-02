#include "DayNight.hpp"
#include <cmath>
#include <algorithm>

Color DayNight::lerpColor(Color a, Color b, float t) const {
    t = std::max(0.f,std::min(1.f,t));
    return {(unsigned char)(a.r+(b.r-a.r)*t),
            (unsigned char)(a.g+(b.g-a.g)*t),
            (unsigned char)(a.b+(b.b-a.b)*t),255};
}

DayNight::DayNight() {}

void DayNight::update(float dt, float speedFactor) {
    m_time += dt * 0.002f * (0.3f + speedFactor*0.7f);
    if (m_time > 1.f) m_time -= 1.f;
    float angle  = m_time * 6.2831f;
    m_brightness = 0.5f + 0.5f*sinf(angle - 1.5708f);
    m_brightness = 0.08f + m_brightness*0.92f;
}

Color DayNight::skyTop() const {
    Color midnight = {5,   0,  20, 255};
    Color dawn     = {120, 20,  60, 255};
    Color noon     = {20,  0,  60, 255};
    Color dusk     = {140, 30,  10, 255};
    float t = m_time;
    if      (t < 0.25f) return lerpColor(midnight, dawn, t/0.25f);
    else if (t < 0.5f)  return lerpColor(dawn,     noon, (t-0.25f)/0.25f);
    else if (t < 0.75f) return lerpColor(noon,     dusk, (t-0.5f) /0.25f);
    else                return lerpColor(dusk, midnight,  (t-0.75f)/0.25f);
}

Color DayNight::skyHorizon() const {
    Color midnight = {20,  0,  60, 255};
    Color dawn     = {200, 60,  20, 255};
    Color noon     = {80,  0, 160, 255};
    Color dusk     = {220, 80,  10, 255};
    float t = m_time;
    if      (t < 0.25f) return lerpColor(midnight, dawn, t/0.25f);
    else if (t < 0.5f)  return lerpColor(dawn,     noon, (t-0.25f)/0.25f);
    else if (t < 0.75f) return lerpColor(noon,     dusk, (t-0.5f) /0.25f);
    else                return lerpColor(dusk, midnight,  (t-0.75f)/0.25f);
}

Color DayNight::ambientTint() const {
    Color night = {60,  0, 120, 255};
    Color day   = {180, 80, 255, 255};
    return lerpColor(night, day, m_brightness);
}

std::string DayNight::phaseName() const {
    if (m_time < 0.15f || m_time > 0.9f) return "Night";
    if (m_time < 0.3f)  return "Dawn";
    if (m_time < 0.7f)  return "Day";
    return "Dusk";
}