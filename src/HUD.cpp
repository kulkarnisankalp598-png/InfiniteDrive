#include "HUD.hpp"
#include "Car.hpp"
#include "DayNight.hpp"
#include <string>
#include <algorithm>
#include <cmath>

HUD::HUD() {
    m_fontLoaded = m_font.openFromFile("C:/Windows/Fonts/arial.ttf");
    if (!m_fontLoaded) m_fontLoaded = m_font.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf");
}

void HUD::drawText(sf::RenderWindow& w, const std::string& s, sf::Vector2f pos,
                   unsigned sz, sf::Color c, bool centered) {
    if (!m_fontLoaded) return;
    sf::Text t(m_font, s, sz);
    t.setFillColor(c);
    if (centered) { auto b=t.getLocalBounds(); t.setOrigin({b.size.x/2.f,b.size.y/2.f}); }
    t.setPosition(pos);
    w.draw(t);
}

void HUD::drawSlider(sf::RenderWindow& w, sf::Vector2f pos, float width,
                     float val, const std::string& label, sf::Color accent) {
    sf::RectangleShape track({width,4.f});
    track.setFillColor({80,80,80,160});
    track.setPosition(pos); track.setOrigin({0.f,2.f}); w.draw(track);

    if (val > 0.001f) {
        sf::RectangleShape fill({width*val,4.f});
        fill.setFillColor(accent);
        fill.setPosition(pos); fill.setOrigin({0.f,2.f}); w.draw(fill);
    }

    sf::CircleShape thumb(7.f);
    thumb.setFillColor(sf::Color::White);
    thumb.setOrigin({7.f,7.f});
    thumb.setPosition({pos.x+width*val, pos.y}); w.draw(thumb);

    drawText(w, label, {pos.x-88.f,pos.y-8.f}, 12, {200,200,200});
    drawText(w, std::to_string((int)(val*100))+"%", {pos.x+width+8.f,pos.y-8.f}, 12, sf::Color::White);
}

void HUD::draw(sf::RenderWindow& w, const Car& car, const SeasonData& s,
               const DayNight& dn, bool paused, float spdSlider, float accSlider) {
    sf::Vector2u ws=w.getSize();
    float W=(float)ws.x, H=(float)ws.y;

    // Bottom panel
    float pH=68.f;
    sf::RectangleShape panel({W,pH});
    panel.setFillColor({0,0,0,140});
    panel.setPosition({0.f,H-pH}); w.draw(panel);

    drawSlider(w, {110.f,H-pH+20.f}, 140.f, spdSlider, "Top Speed",    {80,160,255});
    drawSlider(w, {110.f,H-pH+50.f}, 140.f, accSlider, "Acceleration", {80,220,120});

    drawText(w, "[< >] Steer  [V] Season  [P] Pause",
             {W/2.f, H-pH+12.f}, 12, {160,160,160}, true);
    drawText(w, "Arrow keys or WASD to steer",
             {W/2.f, H-pH+34.f}, 12, {120,120,120}, true);

    // Top left info
    int dist = (int)(car.distance()/100);
    drawText(w, std::to_string(dist)+" km", {18.f,14.f}, 28, sf::Color::White);
    int kmh = (int)(car.speed()*0.055f);
    drawText(w, std::to_string(kmh)+" km/h", {18.f,48.f}, 16, {200,220,255});

    // Season + time badge top right
    sf::RectangleShape badge({190.f,42.f});
    badge.setFillColor({0,0,0,120});
    badge.setPosition({W-200.f,10.f}); w.draw(badge);
    drawText(w, s.name+" - "+dn.phaseName(), {W-105.f,16.f}, 14, sf::Color::White, true);

    // Sun/moon indicator
    float sunX = W - 105.f + std::cos(dn.timeOfDay()*6.2831f - 1.5708f)*55.f;
    float sunY = 31.f - std::sin(dn.timeOfDay()*6.2831f - 1.5708f)*10.f;
    bool isDay = dn.timeOfDay() > 0.2f && dn.timeOfDay() < 0.8f;
    sf::CircleShape sunMoon(isDay ? 7.f : 6.f);
    sunMoon.setFillColor(isDay ? sf::Color(255,230,80) : sf::Color(220,220,240));
    sunMoon.setOrigin({sunMoon.getRadius(),sunMoon.getRadius()});
    sunMoon.setPosition({sunX,sunY}); w.draw(sunMoon);

    if (paused) {
        sf::RectangleShape ov({W,H});
        ov.setFillColor({0,0,0,150}); w.draw(ov);
        drawText(w,"PAUSED",{W/2.f,H*0.42f},54,sf::Color::White,true);
        drawText(w,"Press P to resume",{W/2.f,H*0.54f},20,{180,180,180},true);
    }
}

void HUD::handleMouseMove(sf::Vector2i mouse, bool pressed, float winH) {
    if (!pressed) { m_dragSpd=m_dragAcc=false; return; }
    float pH=68.f, slW=140.f, ox=110.f;
    auto clamp=[](float v){ return std::max(0.f,std::min(1.f,v)); };
    float y1=winH-pH+20.f, y2=winH-pH+50.f;
    if (m_dragSpd || (std::abs(mouse.y-y1)<14 && mouse.x>=(int)ox-10 && mouse.x<=(int)(ox+slW+10)))
        { m_dragSpd=true; m_spdSlider=clamp(((float)mouse.x-ox)/slW); }
    else if (m_dragAcc || (std::abs(mouse.y-y2)<14 && mouse.x>=(int)ox-10 && mouse.x<=(int)(ox+slW+10)))
        { m_dragAcc=true; m_accSlider=clamp(((float)mouse.x-ox)/slW); }
}