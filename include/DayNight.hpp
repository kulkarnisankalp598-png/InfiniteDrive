#pragma once
#include "raylib.h"
#include <string>

class DayNight {
public:
    DayNight();
    void update(float dt, float speedFactor);
    void setTime(float t) { m_time = t; }

    Color       skyTop()      const;
    Color       skyHorizon()  const;
    Color       ambientTint() const;
    float       brightness()  const { return m_brightness; }
    std::string phaseName()   const;
    float       timeOfDay()   const { return m_time; }

private:
    float m_time       = 0.28f;
    float m_brightness = 1.f;
    Color lerpColor(Color a, Color b, float t) const;
};