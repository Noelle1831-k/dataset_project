#include "app.hpp"

std::string territory_line(const Region &region) {
    return "T id=" + std::to_string(region.id) + " name=" + region.name + " owner=" + region.owner +
        " terrain=" + region.terrain + " troops=" + std::to_string(region.troops) +
        " defense=" + std::to_string(region.defense) + " income=" + std::to_string(region.income) +
        " neighbors=" + csv_ids(region.neighbors);
}

std::string faction_line(const Faction &faction) {
    return "F name=" + faction.name + " gold=" + std::to_string(faction.gold) +
        " territories=" + std::to_string(faction.territories) + " troops=" + std::to_string(faction.troops) +
        " income=" + std::to_string(faction.income);
}

void report_state(Game &game, const std::string &owner, std::vector<std::string> &lines) {
    lines.push_back("STATE turn=" + std::to_string(game.turn) + " scenario=" +
                    std::to_string(game.scenario) + " max_turns=" + std::to_string(game.maxTurns));
    for (const Faction &faction : game.factions) {
        if (owner.empty() || faction.name == owner) {
            lines.push_back(faction_line(faction));
        }
    }
    for (const Region &region : game.regions) {
        if (owner.empty() || region.owner == owner) {
            lines.push_back(territory_line(region));
        }
    }
}

bool report_territory(Game &game, int regionId, std::vector<std::string> &lines) {
    Region *region = find_region(game, regionId);
    if (region == nullptr) {
        return false;
    }
    lines.push_back("TERRITORY id=" + std::to_string(regionId));
    lines.push_back(territory_line(*region));
    return true;
}

bool report_owner(Game &game, const std::string &owner, std::vector<std::string> &lines) {
    Faction *faction = get_faction(game, owner);
    if (faction == nullptr) {
        return false;
    }
    lines.push_back("OWNER name=" + owner);
    lines.push_back(faction_line(*faction));
    for (const Region &region : game.regions) {
        if (region.owner == owner) {
            lines.push_back(territory_line(region));
        }
    }
    return true;
}

bool report_adjacent(Game &game, int regionId, std::vector<std::string> &lines) {
    Region *region = find_region(game, regionId);
    if (region == nullptr) {
        return false;
    }
    lines.push_back("ADJ id=" + std::to_string(regionId) + " neighbors=" + csv_ids(region->neighbors));
    return true;
}

std::vector<int> shortest_path(Game &game, int startId, int endId) {
    std::vector<int> previous(8, -1);
    previous[startId] = 0;
    std::queue<int> pending;
    pending.push(startId);
    while (!pending.empty()) {
        int current = pending.front();
        pending.pop();
        if (current == endId) {
            break;
        }
        for (int neighbor : neighbor_ids(game, current)) {
            if (previous[neighbor] == -1) {
                previous[neighbor] = current;
                pending.push(neighbor);
            }
        }
    }
    if (previous[endId] == -1) {
        return {};
    }
    std::vector<int> route;
    int cursor = endId;
    while (cursor != 0) {
        route.push_back(cursor);
        cursor = previous[cursor];
    }
    std::reverse(route.begin(), route.end());
    return route;
}

std::string report_path(Game &game, int startId, int endId) {
    if (find_region(game, startId) == nullptr || find_region(game, endId) == nullptr) {
        return "";
    }
    std::vector<int> route = shortest_path(game, startId, endId);
    return "PATH from=" + std::to_string(startId) + " to=" + std::to_string(endId) +
        " hops=" + std::to_string(route.size() - 1) + " route=" + csv_ids(route);
}
