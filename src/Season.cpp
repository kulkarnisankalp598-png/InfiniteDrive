#include "Season.hpp"

SeasonManager::SeasonManager() {
    SeasonData s0;
    s0.name           = "Synthwave";
    s0.skyTop         = {20,  0,  40, 255};
    s0.skyHorizon     = {80,  0, 120, 255};
    s0.groundColor    = {15,  0,  30, 255};
    s0.roadColor      = {30, 30,  35, 255};
    s0.laneLineColor  = {180, 0, 255, 255};
    s0.rumbleColor    = {200, 0,  80, 255};
    s0.grassNear      = {100, 0, 180, 255};
    s0.grassFar       = {20,  0,  40, 255};
    s0.treeLeaf       = {0, 180, 255, 255};
    s0.treeTrunk      = {60, 40,  20, 255};
    s0.hasSnow        = false;
    s0.hasFallingLeaves = false;
    m_seasons[0] = s0;

    SeasonData s1;
    s1.name           = "Neon City";
    s1.skyTop         = {0,  10,  40, 255};
    s1.skyHorizon     = {0,  40, 100, 255};
    s1.groundColor    = {0,  10,  25, 255};
    s1.roadColor      = {25, 25,  32, 255};
    s1.laneLineColor  = {0, 220, 255, 255};
    s1.rumbleColor    = {0, 200, 255, 255};
    s1.grassNear      = {0,  80, 160, 255};
    s1.grassFar       = {0,  20,  50, 255};
    s1.treeLeaf       = {0, 255, 180, 255};
    s1.treeTrunk      = {60, 40,  20, 255};
    s1.hasSnow        = false;
    s1.hasFallingLeaves = false;
    m_seasons[1] = s1;

    SeasonData s2;
    s2.name           = "Purple Haze";
    s2.skyTop         = {30,  0,  60, 255};
    s2.skyHorizon     = {100, 0, 180, 255};
    s2.groundColor    = {20,  0,  40, 255};
    s2.roadColor      = {28, 28,  33, 255};
    s2.laneLineColor  = {220, 0, 255, 255};
    s2.rumbleColor    = {255, 0, 120, 255};
    s2.grassNear      = {120, 0, 200, 255};
    s2.grassFar       = {30,  0,  60, 255};
    s2.treeLeaf       = {255, 0, 200, 255};
    s2.treeTrunk      = {60, 40,  20, 255};
    s2.hasSnow        = false;
    s2.hasFallingLeaves = false;
    m_seasons[2] = s2;

    SeasonData s3;
    s3.name           = "Sunset Strip";
    s3.skyTop         = {40,  5,  20, 255};
    s3.skyHorizon     = {180, 40,  0, 255};
    s3.groundColor    = {30,  5,  10, 255};
    s3.roadColor      = {32, 28,  28, 255};
    s3.laneLineColor  = {255,180,  0, 255};
    s3.rumbleColor    = {255, 80,  0, 255};
    s3.grassNear      = {120, 30,  0, 255};
    s3.grassFar       = {40,  5,  10, 255};
    s3.treeLeaf       = {255,120,  0, 255};
    s3.treeTrunk      = {60, 40,  20, 255};
    s3.hasSnow        = false;
    s3.hasFallingLeaves = false;
    m_seasons[3] = s3;
}

void SeasonManager::next() {
    m_idx = (m_idx + 1) % 4;
}