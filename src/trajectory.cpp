#include "Trajectory.h"

#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>

std::vector<Waypoint> loadTrajectory(const char* filename)
{
    std::ifstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error("Cannot open trajectory file");
    }

    std::string line;
    std::vector<Waypoint> trajectory;

    while (std::getline(file, line))
    {
        // Only process lines containing waypoint objects
        if (line.find("\"x\"") == std::string::npos) {
            continue;
        }

        Waypoint wp{};

        auto extractValue = [&](const std::string& key) -> double {

            std::size_t pos = line.find("\"" + key + "\"");

            if (pos == std::string::npos) {
                throw std::runtime_error("Missing key: " + key);
            }

            pos = line.find(':', pos);

            if (pos == std::string::npos) {
                throw std::runtime_error("Invalid JSON field");
            }

            std::size_t start = line.find_first_not_of(" \t", pos + 1);

            if (start == std::string::npos) {
                throw std::runtime_error("Missing numeric value");
            }

            std::size_t end;
            double value = std::stod(line.substr(start), &end);

            return value;
        };

        wp.x = extractValue("x");
        wp.y = extractValue("y");

        trajectory.push_back(wp);
    }

    return trajectory;
}