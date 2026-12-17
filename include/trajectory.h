#ifndef TRAJECTORY_H
#define TRAJECTORY_H

#include <vector>

struct Waypoint {
    double x;
    double y;
};

std::vector<Waypoint> loadTrajectory(const char* filename);

#endif