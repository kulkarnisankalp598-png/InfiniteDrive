#include "Game.hpp"
#include "raylib.h"
#include "raymath.h"
#include <cstdlib>
#include <ctime>
#include <string>
#include <algorithm>
#include <cmath>

Game::Game() {
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
    InitWindow(1280, 720, "Infinite Drive");
    SetTargetFPS(60);
    srand((unsigned)time(nullptr));
    m_dayNight.setTime(0.72f);
}

Game::~Game() {
    CloseWindow();
}

void Game::run() {
    while (!WindowShouldClose()) {
        float dt = std::min(GetFrameTime(), 0.05f);
        handleInput();
        update(dt);
        render();
    }
}

void Game::restartGame() {
    m_car.reset();
    m_traffic.reset();
    m_road.update(0.f);
    m_state     = GameState::Playing;
    m_paused    = false;
    m_deathTimer = 0.f;
}

void Game::handleInput() {
    if (m_state == GameState::Dead) {
        if (IsKeyPressed(KEY_R)) restartGame();
        return;
    }
    if (IsKeyPressed(KEY_V)) m_seasons.next();
    if (IsKeyPressed(KEY_P)) m_paused = !m_paused;
    if (IsKeyPressed(KEY_Q)) m_car.nextCameraMode();
    if (IsKeyPressed(KEY_R)) m_effects.setRaining(!m_effects.isRaining());
}

void Game::update(float dt) {
    if (m_state == GameState::Dead) {
        m_deathTimer += dt;
        return;
    }
    if (m_paused) return;

    m_frame++;
    m_car.setAccel(30.f);
    m_car.update(dt, 0.f);
    m_road.update(m_car.position().z);
    m_traffic.update(dt, m_car.position().z, m_car.speed());
    m_dayNight.update(dt, m_car.speed() / Car::MAX_SPEED);
    m_effects.update(dt, m_car.speedPct(), m_car.isBoosting());
    m_effects.drawScreenShake(m_camShakeX, m_camShakeY,
                               m_car.isBoosting(), dt);

    // Collision check
    if (m_traffic.checkCollision(m_car.position().x,
                                  m_car.position().z,
                                  m_car.lane())) {
        m_car.kill();
        m_state = GameState::Dead;
    }
}

void Game::drawHeadlightBeams() {
    if (m_dayNight.brightness() > 0.5f) return;
    float bri = 1.f - m_dayNight.brightness() * 2.f;
    float x   = m_car.position().x;
    float y   = 0.25f;
    float z   = m_car.position().z;
    unsigned char a = (unsigned char)(bri * 55);
    DrawCylinderEx({x-0.72f, y+0.26f, z+2.3f},
                   {x-0.5f,  y-0.05f, z+16.f},
                   0.04f, 2.2f, 6, {180, 220, 255, a});
    DrawCylinderEx({x+0.72f, y+0.26f, z+2.3f},
                   {x+0.5f,  y-0.05f, z+16.f},
                   0.04f, 2.2f, 6, {180, 220, 255, a});
}

void Game::drawBoostBar() {
    int W=GetScreenWidth(), H=GetScreenHeight();
    float bx=W-220.f, by=H-28.f, bw=180.f, bh=12.f;
    float pct = m_car.boostFuel() / Car::BOOST_MAX;

    DrawRectangle((int)bx-2,(int)by-2,(int)bw+4,(int)bh+4,{0,0,0,160});
    DrawRectangle((int)bx,(int)by,(int)bw,(int)bh,{20,0,40,200});
    Color fill = m_car.isBoosting()
        ? Color{255,100,0,255} : Color{180,0,255,255};
    DrawRectangle((int)bx,(int)by,(int)(bw*pct),(int)bh,fill);
    DrawRectangleLinesEx({bx,by,bw,bh},1.f,{120,0,200,200});
    DrawText("BOOST",(int)bx,(int)by-16,12,
             m_car.isBoosting()?Color{255,150,0,255}:Color{160,0,255,255});
    DrawText("[SPC]",(int)(bx+bw-36),(int)by-16,11,{80,0,140,200});
}

void Game::drawSpeedometer() {
    int W=GetScreenWidth(), H=GetScreenHeight();
    float cx=W-105.f, cy=H-105.f, r=78.f;

    DrawCircle((int)cx,(int)cy,(int)(r+5),{80,0,160,50});
    DrawCircle((int)cx,(int)cy,(int)r,{0,0,12,220});
    DrawCircleLines((int)cx,(int)cy,r,{150,0,255,200});

    float maxKmh=120.f;
    float kmh   =m_car.speed()*3.6f;
    float pct   =std::min(1.f,kmh/maxKmh);

    // Arc
    int steps=60;
    for(int i=0;i<steps;i++){
        float t0=(float)i/steps;
        float t1=(float)(i+1)/steps;
        if(t0>pct) break;
        float a0=(150.f+t0*240.f)*DEG2RAD;
        float a1=(150.f+t1*240.f)*DEG2RAD;
        Color arc=t0<0.6f
            ?Color{0,(unsigned char)(180+t0*100),255,200}
            :Color{(unsigned char)(255*((t0-0.6f)/0.4f)),0,255,200};
        DrawLineEx({cx+cosf(a0)*r*0.72f,cy+sinf(a0)*r*0.72f},
                   {cx+cosf(a1)*r*0.72f,cy+sinf(a1)*r*0.72f},
                   5.f,arc);
    }

    for(int i=0;i<=12;i++){
        float ang=(150.f+i*20.f)*DEG2RAD;
        bool  maj=i%3==0;
        DrawLineEx(
            {cx+cosf(ang)*(maj?r*0.68f:r*0.80f),
             cy+sinf(ang)*(maj?r*0.68f:r*0.80f)},
            {cx+cosf(ang)*(r-3),cy+sinf(ang)*(r-3)},
            maj?2.f:1.f,
            maj?Color{180,0,255,220}:Color{80,0,140,160});
        if(maj) DrawText(TextFormat("%d",i*10),
            (int)(cx+cosf(ang)*r*0.52f)-8,
            (int)(cy+sinf(ang)*r*0.52f)-6,
            10,{140,0,220,255});
    }

    float na=(150.f+pct*240.f)*DEG2RAD;
    DrawLineEx({cx,cy},{cx+cosf(na)*r*0.74f,cy+sinf(na)*r*0.74f},
               2.5f,{255,0,150,255});
    DrawCircle((int)cx,(int)cy,5,{200,0,255,255});

    Color spdCol=m_car.isBoosting()?Color{255,150,0,255}:Color{255,255,255,255};
    DrawText(TextFormat("%d",(int)kmh),(int)cx-16,(int)cy+16,22,spdCol);
    DrawText("km/h",(int)cx-14,(int)cy+40,10,{140,0,220,255});
}

void Game::drawDeathScreen() {
    int W=GetScreenWidth(), H=GetScreenHeight();
    float alpha = std::min(1.f, m_deathTimer / 0.5f);
    DrawRectangle(0,0,W,H,{0,0,0,(unsigned char)(alpha*180)});

    if (m_deathTimer > 0.4f) {
        DrawText("CRASH!",
                 W/2-120, H/2-60, 72,
                 {255, 0, 80, 255});
        DrawText(TextFormat("Distance: %d km",
                 (int)(m_car.distance()/100.f)),
                 W/2-120, H/2+10, 24,
                 {200, 0, 255, 255});
        DrawText("Press R to restart",
                 W/2-110, H/2+50, 20,
                 {120, 0, 200, 255});
    }
}

void Game::drawHUD() {
    int W=GetScreenWidth(), H=GetScreenHeight();
    const SeasonData& s=m_seasons.current();

    DrawRectangle(0,0,200,52,{0,0,0,130});
    DrawRectangleLinesEx({0,0,200,52},1,{100,0,180,150});
    DrawText(TextFormat("%d km",(int)(m_car.distance()/100.f)),
             12,10,26,{200,0,255,255});
    DrawText(TextFormat("%.0f km/h",m_car.speed()*3.6f),
             12,38,13,{0,200,255,255});

    DrawRectangle(W-220,10,210,44,{0,0,10,150});
    DrawRectangleLinesEx({(float)W-220,10,210,44},1,{120,0,200,180});
    DrawText((s.name+" | "+m_dayNight.phaseName()).c_str(),
             W-212,18,14,{180,0,255,255});

    float t=m_dayNight.timeOfDay();
    float sx=W-115.f+cosf(t*6.2831f-1.5708f)*55.f;
    float sy=32.f   -sinf(t*6.2831f-1.5708f)*9.f;
    bool  day=t>0.2f&&t<0.8f;
    Color sc2={day?(unsigned char)255:(unsigned char)180,
               day?(unsigned char)150:(unsigned char)0,
               day?(unsigned char)0:(unsigned char)255,255};
    DrawCircle((int)sx,(int)sy,day?8:6,sc2);
    DrawCircleLines((int)sx,(int)sy,day?13:10,{sc2.r,sc2.g,sc2.b,70});

    DrawRectangle(0,H-48,500,48,{0,0,0,120});
    DrawText("[^][v] Speed  [<][>] Lane  [SPC] Boost  [Q] Cam  [V] Vibe  [R] Rain  [P] Pause",
             10,H-38,11,{80,0,160,220});
    const char* cn=m_car.camMode()==ViewMode::ThirdPerson?"Third Person":
                   m_car.camMode()==ViewMode::FirstPerson?"First Person":"Hood";
    DrawText(TextFormat("[ %s ]",cn),10,H-22,11,{120,0,200,200});

    drawBoostBar();
    drawSpeedometer();

    if (m_paused) {
        DrawRectangle(0,0,W,H,{0,0,0,165});
        DrawText("PAUSED",W/2-95,H/2-32,58,{200,0,255,255});
        DrawText("Press P to resume",W/2-108,H/2+32,20,{100,0,180,255});
    }
}

void Game::render() {
    Color tint  =m_dayNight.ambientTint();
    float bright=m_dayNight.brightness();
    Color skyT  =m_dayNight.skyTop();
    Color skyH  =m_dayNight.skyHorizon();

    int W=GetScreenWidth(), H=GetScreenHeight();
    int horizon=(int)(H*0.46f);

    Camera3D cam=m_car.getCamera();
    cam.position.x+=m_camShakeX;
    cam.position.y+=m_camShakeY;

    BeginDrawing();
    ClearBackground(skyT);

    DrawRectangleGradientV(0,0,W,horizon,skyT,skyH);

    // Sun
    float t=m_dayNight.timeOfDay();
    float sp=sinf(t*3.14159f);
    int sy2=(int)(horizon*(1.f-sp*0.62f));
    if(bright>0.05f){
        DrawCircle(W/2,sy2,72,{60,0,20,(unsigned char)(sp*70)});
        DrawCircle(W/2,sy2,48,{200,60,0,(unsigned char)(sp*65)});
        DrawCircle(W/2,sy2,30,{255,120,0,(unsigned char)(160+sp*90)});
        DrawCircle(W/2,sy2,16,{255,200,80,255});
        for(int l=sy2-16;l<sy2+16;l+=3)
            DrawLine(W/2-16,l,W/2+16,l,{0,0,0,50});
    }

    Color gc=m_seasons.current().groundColor;
    DrawRectangleGradientV(0,horizon,W,H-horizon,
        {(unsigned char)(gc.r*bright),(unsigned char)(gc.g*bright),(unsigned char)(gc.b*bright),255},
        {(unsigned char)(gc.r*bright*0.35f),(unsigned char)(gc.g*bright*0.35f),(unsigned char)(gc.b*bright*0.35f),255});

    if(bright<0.55f){
        float sa=std::min(1.f,(0.55f-bright)/0.55f);
        srand(77);
        for(int i=0;i<180;i++){
            int px=rand()%W,py=rand()%horizon;
            Color pc=(i%3==0)?Color{180,0,255,255}:
                     (i%3==1)?Color{0,220,255,255}:
                              Color{255,255,255,255};
            pc.a=(unsigned char)(sa*210);
            DrawPixel(px,py,pc);
        }
    }

    bool wet=m_effects.isRaining();

    BeginMode3D(cam);
    m_road.draw(m_car.position().z, m_seasons.current(), bright, tint, wet);
    drawHeadlightBeams();
    if(m_car.camMode()!=ViewMode::FirstPerson)
        m_car.draw(bright);
    m_traffic.draw(bright);
    EndMode3D();

    m_effects.drawSpeedLines(W,H,m_car.speedPct(),m_car.isBoosting());
    m_effects.drawBoostFlash(W,H,m_car.isBoosting(),m_car.boostFuel());
    m_effects.drawRain(W,H,m_car.speed());

    if(m_state==GameState::Dead)
        drawDeathScreen();
    else
        drawHUD();

    EndDrawing();
}