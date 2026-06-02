#pragma once
#include "raylib.h"
#include <string>
#include <array>

struct SeasonData {
    std::string name;
    Color skyTop;
    Color skyHorizon;
    Color groundColor;
    Color roadColor;
    Color laneLineColor;
    Color rumbleColor;
    Color grassNear;
    Color grassFar;
    Color treeLeaf;
    Color treeTrunk;
    bool  hasSnow;
    bool  hasFallingLeaves;
};

class SeasonManager {
public:
    SeasonManager();
    void next();
    const SeasonData& current() const { return m_seasons[m_idx]; }
    int index() const { return m_idx; }
private:
    int m_idx = 0;
    std::array<SeasonData, 4> m_seasons;
};