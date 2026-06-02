#pragma once
#include "raylib.h"

enum class ViewMode { ThirdPerson, FirstPerson, Hood };

class Car {
public:
    static constexpr float MAX_SPEED   = 33.3f;
    static constexpr float BOOST_SPEED = 47.0f;
    static constexpr float BOOST_MAX   = 3.0f;
    static constexpr float BOOST_REGEN = 0.5f;

    Car();
    void reset();
    void update(float dt, float roadCurve);
    void draw(float brightness);
    Camera3D getCamera() const;
    void     nextCameraMode();
    void     kill() { m_dead = true; }

    Vector3  position()    const { return m_pos; }
    float    speed()       const { return m_speed; }
    float    topSpeed()    const { return m_topSpeed; }
    double   distance()    const { return m_distance; }
    ViewMode camMode()     const { return m_camMode; }
    bool     isBraking()   const { return m_braking; }
    bool     isBoosting()  const { return m_boosting; }
    float    boostFuel()   const { return m_boostFuel; }
    float    lean()        const { return m_lean; }
    int      lane()        const { return m_lane; }
    float    speedPct()    const { return m_speed / MAX_SPEED; }
    bool     isDead()      const { return m_dead; }

    void setAccel(float a) { m_accel = a; }

private:
    Vector3  m_pos         = {0.f, 0.25f, 2.f};
    float    m_speed       = 0.f;
    float    m_topSpeed    = 0.f;
    float    m_accel       = 30.f;
    float    m_lean        = 0.f;
    float    m_targetLane  = 0.f;
    int      m_lane        = 1;
    double   m_distance    = 0.0;
    ViewMode m_camMode     = ViewMode::ThirdPerson;
    bool     m_switchLeft  = false;
    bool     m_switchRight = false;
    bool     m_braking     = false;
    bool     m_boosting    = false;
    float    m_boostFuel   = BOOST_MAX;
    bool     m_dead        = false;
    float    m_yaw         = 0.f;
};