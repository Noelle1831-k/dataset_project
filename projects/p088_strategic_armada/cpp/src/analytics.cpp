#include "app.hpp"

#include <algorithm>

long long medianValue(std::vector<long long> &values) {
    if (values.empty()) {
        return 0;
    }
    std::size_t size = values.size();
    std::size_t middle = size / 2;
    if (size % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

long long meanValue(const std::vector<long long> &values) {
    if (values.empty()) {
        return 0;
    }
    long long total = 0;
    for (std::size_t i = 0; i < values.size(); i += 1) {
        total += values[i];
    }
    return total / static_cast<long long>(values.size());
}

int busiestSector(Armada &state) {
    long long counts[SECTOR_MAX + 1] = {0};
    std::vector<std::string> ids = orderedIds(state);
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        Ship *ship = findShip(state, ids[i]);
        if (ship == nullptr) {
            continue;
        }
        counts[ship->sector] += 1;
    }
    int best = -1;
    long long bestCount = 0;
    for (int sector = SECTOR_MIN; sector <= SECTOR_MAX; sector += 1) {
        if (counts[sector] > bestCount) {
            bestCount = counts[sector];
            best = sector;
        }
    }
    return best;
}

std::vector<long long> collectPowers(Armada &state) {
    std::vector<long long> powers;
    std::vector<std::string> ids = orderedIds(state);
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        Ship *ship = findShip(state, ids[i]);
        if (ship == nullptr) {
            continue;
        }
        powers.push_back(ship->power);
    }
    std::sort(powers.begin(), powers.end());
    return powers;
}

void cmdStats(Armada &state, const std::vector<std::string> &args, std::vector<std::string> &out) {
    if (!args.empty()) {
        out.push_back("ERR SYNTAX");
        return;
    }
    std::vector<long long> powers = collectPowers(state);
    long long hullTotal = 0;
    std::vector<std::string> ids = orderedIds(state);
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        Ship *ship = findShip(state, ids[i]);
        if (ship != nullptr) {
            hullTotal += ship->hull;
        }
    }
    long long powerTotal = 0;
    for (std::size_t i = 0; i < powers.size(); i += 1) {
        powerTotal += powers[i];
    }
    std::string line = "OK STATS ships=" + std::to_string(powers.size());
    line += " credits=" + std::to_string(state.credits);
    line += " fuel=" + std::to_string(state.fuel);
    line += " power_total=" + std::to_string(powerTotal);
    line += " hull_total=" + std::to_string(hullTotal);
    line += " mean_power=" + std::to_string(meanValue(powers));
    line += " median_power=" + std::to_string(medianValue(powers));
    line += " top_sector=" + std::to_string(busiestSector(state));
    line += " destroyed=" + std::to_string(state.destroyed);
    out.push_back(line);
}
