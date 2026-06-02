#pragma once
#include "raylib.h"
#include "Season.hpp"
#include <vector>
#include <deque>

struct RoadSegment {
    float z    = 0.f;
    bool  dark = false;
};

class Road {
public:
    static constexpr float ROAD_WIDTH = 12.f;
    static constexpr float LANE_WIDTH = ROAD_WIDTH / 3.f;
    static constexpr int   LANES      = 3;
    static constexpr float SEG_LENGTH = 8.f;
    static constexpr int   DRAW_DIST  = 100;

    Road();
    void update(float playerZ);
    void draw(float playerZ, const SeasonData& s,
              float brightness, Color tint, bool wetRoad);

    float getCurveAt(float z) const { return 0.f; }

private:
    std::deque<RoadSegment> m_segs;
    float m_lastZ = 0.f;
    void  ensureSegments(float playerZ);

    static void drawQuad(Vector3 a, Vector3 b,
                         Vector3 c, Vector3 d, Color col);
};