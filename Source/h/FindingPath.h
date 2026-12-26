#pragma once
#include "Includes.h"

struct Node {
    int x;
    int y;
};

std::vector<Node> FindPath(
    int startX,
    int startY,
    int targetX,
    int targetY
);