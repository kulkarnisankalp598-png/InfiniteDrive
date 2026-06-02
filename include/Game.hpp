#pragma once
#include "raylib.h"
#include "Road.hpp"
#include "Car.hpp"
#include "Season.hpp"
#include "DayNight.hpp"
#include "Effects.hpp"
#include "OncomingTraffic.hpp"

enum class GameState { Playing, Dead };

class Game {
public:
    Game();
    ~Game();
    void run();

private:
    void handleInput();
    void update(float dt);
    void render();
    void drawHUD();
    void drawSpeedometer();
    void drawBoostBar();
    void drawHeadlightBeams();
    void drawDeathScreen();
    void restartGame();

    Road             m_road;
    Car              m_car;
    SeasonManager    m_seasons;
    DayNight         m_dayNight;
    Effects          m_effects;
    OncomingTraffic  m_traffic;

    GameState m_state     = GameState::Playing;
    bool      m_paused    = false;
    int       m_frame     = 0;
    float     m_camShakeX = 0.f;
    float     m_camShakeY = 0.f;
    float     m_deathTimer = 0.f;
};