#pragma once
#include "raylib.h"

class AudioManager {
public:
    AudioManager();
    ~AudioManager();
    void update(float speed, float maxSpeed,
                bool braking, bool boosting);
private:
    bool m_ready = false;
};