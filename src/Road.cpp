#include "Road.hpp"
#include "raymath.h"
#include <cmath>
#include <algorithm>

static Color lerpC(Color a, Color b, float t) {
    t = std::max(0.f,std::min(1.f,t));
    return {(unsigned char)(a.r+(b.r-a.r)*t),
            (unsigned char)(a.g+(b.g-a.g)*t),
            (unsigned char)(a.b+(b.b-a.b)*t),255};
}

static Color tintC(Color c, Color tint, float brightness) {
    return {(unsigned char)(c.r*tint.r/255.f*brightness),
            (unsigned char)(c.g*tint.g/255.f*brightness),
            (unsigned char)(c.b*tint.b/255.f*brightness),255};
}

void Road::drawQuad(Vector3 a, Vector3 b, Vector3 c, Vector3 d, Color col) {
    DrawTriangle3D(a, c, b, col);
    DrawTriangle3D(a, d, c, col);
}

Road::Road() {
    // Pre-fill segments ahead
    for (int i = 0; i < 600; i++) {
        RoadSegment s;
        s.z    = i * SEG_LENGTH;
        s.dark = (i / 8) % 2 == 0;
        m_segs.push_back(s);
    }
    m_lastZ = 600 * SEG_LENGTH;
}

void Road::update(float playerZ) {
    // Remove segments far behind player
    while (!m_segs.empty() && m_segs.front().z < playerZ - SEG_LENGTH * 10) {
        m_segs.pop_front();
    }
    // Add new segments ahead
    while (m_segs.empty() || m_segs.back().z < playerZ + DRAW_DIST * SEG_LENGTH + 100.f) {
        int idx = (int)(m_lastZ / SEG_LENGTH);
        RoadSegment s;
        s.z    = m_lastZ;
        s.dark = (idx / 8) % 2 == 0;
        m_segs.push_back(s);
        m_lastZ += SEG_LENGTH;
    }
}

void Road::draw(float playerZ, const SeasonData& sd,
                float brightness, Color tint, bool wetRoad) {
    if (m_segs.empty()) return;

    // Precompute colors
    Color fogC    = {15, 0, 30, 255};
    Color roadC   = tintC(sd.roadColor, tint, brightness);
    Color grassNC = tintC(sd.grassNear, tint, brightness);
    Color grassFC = tintC(sd.grassFar,  tint, brightness);
    Color neonY   = tintC(sd.laneLineColor, tint, brightness);
    Color neonW   = tintC({0, 220, 255, 255}, tint, brightness);
    Color rumbleA = tintC(sd.rumbleColor, tint, brightness);
    Color rumbleB = tintC({200,200,200,255}, tint, brightness);

    int drawn = 0;
    for (const auto& seg : m_segs) {
        float relZ = seg.z - playerZ;
        if (relZ < -SEG_LENGTH) continue;
        if (relZ > DRAW_DIST * SEG_LENGTH) break;
        if (drawn++ > DRAW_DIST) break;

        float z0 = relZ;
        float z1 = z0 + SEG_LENGTH;
        float fog = std::min(1.f, relZ / (DRAW_DIST * SEG_LENGTH) * 1.8f);

        Color road   = lerpC(roadC,   fogC, fog*0.45f);
        Color grassN = lerpC(grassNC, fogC, fog*0.55f);
        Color grassF = lerpC(grassFC, fogC, fog*0.55f);
        Color grass  = seg.dark ? grassN : grassF;
        Color rumble = lerpC(seg.dark ? rumbleA : rumbleB, fogC, fog*0.5f);

        // Wet road reflection — brighten road near camera
        if (wetRoad && fog < 0.3f) {
            float wet = (0.3f-fog)/0.3f * 0.4f;
            road.r = (unsigned char)std::min(255, (int)(road.r*(1+wet)));
            road.g = (unsigned char)std::min(255, (int)(road.g*(1+wet)));
            road.b = (unsigned char)std::min(255, (int)(road.b*(1+wet*2)));
        }

        float gw = 35.f, rw = ROAD_WIDTH*0.05f;

        // Grass
        drawQuad({-ROAD_WIDTH/2.f-gw,0,z0},{-ROAD_WIDTH/2.f,0,z0},
                 {-ROAD_WIDTH/2.f,0,z1},{-ROAD_WIDTH/2.f-gw,0,z1}, grass);
        drawQuad({ ROAD_WIDTH/2.f,0,z0},{ ROAD_WIDTH/2.f+gw,0,z0},
                 { ROAD_WIDTH/2.f+gw,0,z1},{ ROAD_WIDTH/2.f,0,z1}, grass);

        // Rumble
        drawQuad({-ROAD_WIDTH/2.f,0.005f,z0},{-ROAD_WIDTH/2.f+rw,0.005f,z0},
                 {-ROAD_WIDTH/2.f+rw,0.005f,z1},{-ROAD_WIDTH/2.f,0.005f,z1}, rumble);
        drawQuad({ ROAD_WIDTH/2.f-rw,0.005f,z0},{ ROAD_WIDTH/2.f,0.005f,z0},
                 { ROAD_WIDTH/2.f,0.005f,z1},{ ROAD_WIDTH/2.f-rw,0.005f,z1}, rumble);

        // Road
        drawQuad({-ROAD_WIDTH/2.f,0,z0},{ ROAD_WIDTH/2.f,0,z0},
                 { ROAD_WIDTH/2.f,0,z1},{-ROAD_WIDTH/2.f,0,z1}, road);

        // Center double line
        float yw = 0.12f;
        Color yc = lerpC(neonY, fogC, fog*0.6f);
        drawQuad({-yw*1.5f,0.01f,z0},{-yw*0.5f,0.01f,z0},
                 {-yw*0.5f,0.01f,z1},{-yw*1.5f,0.01f,z1}, yc);
        drawQuad({ yw*0.5f,0.01f,z0},{ yw*1.5f,0.01f,z0},
                 { yw*1.5f,0.01f,z1},{ yw*0.5f,0.01f,z1}, yc);

        // Dashed lane lines
        if (seg.dark) {
            Color lc = lerpC(neonW, fogC, fog*0.6f);
            float lw = 0.09f;
            float lx1 = -ROAD_WIDTH/2.f + LANE_WIDTH;
            float lx2 =  ROAD_WIDTH/2.f - LANE_WIDTH;
            drawQuad({lx1-lw,0.01f,z0},{lx1+lw,0.01f,z0},
                     {lx1+lw,0.01f,z1},{lx1-lw,0.01f,z1}, lc);
            drawQuad({lx2-lw,0.01f,z0},{lx2+lw,0.01f,z0},
                     {lx2+lw,0.01f,z1},{lx2-lw,0.01f,z1}, lc);
        }

        // Neon grid on ground
        if (seg.dark && fog < 0.65f) {
            Color grid = lerpC({60,0,140,160}, fogC, fog);
            float gx = ROAD_WIDTH/2.f + gw;
            DrawLine3D({-gx, 0.003f, z0}, {-ROAD_WIDTH/2.f, 0.003f, z0}, grid);
            DrawLine3D({ gx, 0.003f, z0}, { ROAD_WIDTH/2.f, 0.003f, z0}, grid);
        }

        // Street lamps every 24 segs
        int segIdx = (int)(seg.z / SEG_LENGTH);
        if (segIdx % 24 == 0 && fog < 0.72f) {
            float lh   = 4.5f;
            float lx   = ROAD_WIDTH/2.f + 1.8f;
            Color pole = {70, 70, 90, 255};
            Color glow = {180, 0, 255, brightness>0.5f?(unsigned char)160:(unsigned char)255};
            DrawCylinder({-lx, 0.f, z0}, 0.07f, 0.07f, lh, 5, pole);
            DrawSphere(  {-lx, lh,  z0}, 0.20f, glow);
            DrawCylinder({ lx, 0.f, z0}, 0.07f, 0.07f, lh, 5, pole);
            DrawSphere(  { lx, lh,  z0}, 0.20f, glow);
        }

        // Palm trees every 36 segs
        if (segIdx % 36 == 0 && fog < 0.60f) {
            float tx   = ROAD_WIDTH/2.f + 5.f + (segIdx%3)*1.5f;
            Color trunk = tintC({55,38,18,255}, tint, brightness);
            Color leaf  = tintC(sd.treeLeaf,   tint, brightness);
            DrawCylinder({-tx,0,z0},0.18f,0.12f,4.f,6,trunk);
            DrawSphere(  {-tx,5.f,z0},1.1f,leaf);
            DrawCylinder({ tx,0,z0},0.18f,0.12f,4.f,6,trunk);
            DrawSphere(  { tx,5.f,z0},1.1f,leaf);
        }
    }
}