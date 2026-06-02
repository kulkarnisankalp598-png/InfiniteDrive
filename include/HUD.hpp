#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "Season.hpp"

class Car;
class DayNight;

class HUD {
public:
    HUD();
    void draw(sf::RenderWindow& w, const Car& car,
              const SeasonData& s, const DayNight& dn,
              bool paused, float spdSlider, float accSlider);
    void handleMouseMove(sf::Vector2i mouse, bool pressed, float winH);

    float speedSlider() const { return m_spdSlider; }
    float accelSlider() const { return m_accSlider; }

private:
    sf::Font m_font;
    bool     m_fontLoaded = false;
    float    m_spdSlider  = 0.4f;
    float    m_accSlider  = 0.35f;
    bool     m_dragSpd = false, m_dragAcc = false;

    void drawText(sf::RenderWindow& w, const std::string& s,
                  sf::Vector2f pos, unsigned sz, sf::Color c, bool centered=false);
    void drawSlider(sf::RenderWindow& w, sf::Vector2f pos, float width,
                    float val, const std::string& label, sf::Color accent);
};