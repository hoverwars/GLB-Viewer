#include "imgui_utils.h"

#include <cmath>

float distance(ImVec2 a, ImVec2 b)
{
    return abs(sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2)));
}