#include "app.hpp"
#include <algorithm>

std::vector<const Sector *> ranked_sectors(const World &world) {
    std::vector<const Sector *> ordered;
    for (const Sector &sec : world.sectors) {
        ordered.push_back(&sec);
    }
    std::sort(ordered.begin(), ordered.end(), [](const Sector *left, const Sector *right) {
        int leftPower = power_of(*left);
        int rightPower = power_of(*right);
        if (leftPower != rightPower) {
            return leftPower > rightPower;
        }
        return left->id < right->id;
    });
    return ordered;
}

std::vector<std::string> top_lines(const World &world, int k) {
    std::vector<const Sector *> ordered = ranked_sectors(world);
    int limit = k;
    if (limit > static_cast<int>(ordered.size())) {
        limit = static_cast<int>(ordered.size());
    }
    std::vector<std::string> lines;
    int pos = 1;
    for (const Sector *sec : ordered) {
        if (pos > limit) {
            break;
        }
        lines.push_back("RANK " + std::to_string(pos) + " " + std::to_string(sec->id)
            + " " + std::to_string(power_of(*sec)) + " " + status_of(*sec));
        pos += 1;
    }
    lines.push_back("END RANK " + std::to_string(limit));
    return lines;
}
