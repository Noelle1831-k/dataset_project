#include "app.hpp"

std::vector<std::string> state_lines(const World &world) {
    std::vector<std::string> lines;
    lines.push_back("STATE " + std::to_string(world.turn) + " " + std::to_string(world.turnLimit)
        + " " + std::to_string(world.gold) + " " + std::to_string(world.supply)
        + " " + std::to_string(world.reserve) + " " + std::to_string(controlled_count(world)));
    for (const Sector &sec : world.sectors) {
        lines.push_back("SECTOR " + std::to_string(sec.id) + " " + std::to_string(sec.enemy)
            + " " + std::to_string(sec.own) + " " + status_of(sec));
    }
    return lines;
}

std::vector<std::string> sector_lines(const World &world, int sid) {
    std::vector<std::string> lines;
    if (!in_range(sid, 1, static_cast<int>(world.sectors.size()))) {
        lines.push_back("ERR SECTOR");
        return lines;
    }
    const Sector &sec = world.sectors[static_cast<std::size_t>(sid - 1)];
    lines.push_back("SECTOR " + std::to_string(sec.id) + " " + std::to_string(sec.enemy)
        + " " + std::to_string(sec.own) + " " + status_of(sec) + " "
        + std::to_string(power_of(sec)) + " " + std::to_string(threat_of(sec)));
    return lines;
}

std::vector<std::string> query_lines(World &world, const std::string &kind, int value) {
    if (kind == "SECTOR") {
        return sector_lines(world, value);
    }
    if (kind == "TOP") {
        if (!in_range(value, 1, static_cast<int>(world.sectors.size()))) {
            return std::vector<std::string>{"ERR RANGE"};
        }
        return top_lines(world, value);
    }
    return std::vector<std::string>{"ERR ARGS"};
}
