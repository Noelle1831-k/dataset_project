#include "app.hpp"

void terrain_histogram(const Game &game, int counts[5], int troop_sums[5]) {
    for (int i = 0; i < 5; ++i) {
        counts[i] = 0;
        troop_sums[i] = 0;
    }
    for (std::size_t i = 0; i < game.territories.size(); ++i) {
        const Territory &terr = game.territories[i];
        int code = terr.terrain;
        if (code < 0 || code > 4) {
            code = 0;
        }
        counts[code] += 1;
        troop_sums[code] += terr.troops;
    }
}

int median_of(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    return values[(values.size() - 1) / 2];
}

std::vector<std::string> stats_command(Game &game, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return {"ERR SYNTAX"};
    }
    if (!game.ready) {
        return {"ERR INIT"};
    }
    Census info = census(game);
    std::vector<int> values;
    for (std::size_t i = 0; i < game.territories.size(); ++i) {
        values.push_back(game.territories[i].troops);
    }
    int total = 0;
    int low = values[0];
    int high = values[0];
    for (std::size_t i = 0; i < values.size(); ++i) {
        int value = values[i];
        total += value;
        if (value < low) {
            low = value;
        }
        if (value > high) {
            high = value;
        }
    }
    int average = total / static_cast<int>(values.size());
    int median = median_of(values);
    long long gold = 0;
    for (std::size_t i = 0; i < game.empires.size(); ++i) {
        gold += game.empires[i].gold;
    }
    int counts[5];
    int troop_sums[5];
    terrain_histogram(game, counts, troop_sums);
    std::string line = "STATS terr=" + std::to_string(game.count) + " owned=" +
        std::to_string(info.owned) + " neutral=" + std::to_string(info.neutral) +
        " water=" + std::to_string(info.water) + " troops=" + std::to_string(total) +
        " avg=" + std::to_string(average) + " median=" + std::to_string(median) +
        " min=" + std::to_string(low) + " max=" + std::to_string(high) +
        " gold=" + std::to_string(gold);
    std::vector<std::string> lines;
    lines.push_back(line);
    for (int code = 0; code < 5; ++code) {
        lines.push_back("TERRAIN " + terrain_name(code) + " " + std::to_string(counts[code]) +
                        " " + std::to_string(troop_sums[code]));
    }
    return lines;
}
