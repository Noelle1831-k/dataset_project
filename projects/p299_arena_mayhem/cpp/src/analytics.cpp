#include "app.hpp"

static std::vector<int> livingHp(const Arena &arena) {
    std::vector<int> hp;
    std::vector<const Fighter *> living = arena.living();
    for (std::size_t i = 0; i < living.size(); i += 1) {
        hp.push_back(living[i]->hp);
    }
    std::sort(hp.begin(), hp.end());
    return hp;
}

static int averageHp(const Arena &arena) {
    std::vector<int> values = livingHp(arena);
    if (values.empty()) {
        return 0;
    }
    int total = 0;
    for (std::size_t i = 0; i < values.size(); i += 1) {
        total += values[i];
    }
    return total / static_cast<int>(values.size());
}

static int medianHp(const Arena &arena) {
    std::vector<int> values = livingHp(arena);
    if (values.empty()) {
        return 0;
    }
    int index = (static_cast<int>(values.size()) - 1) / 2;
    return values[index];
}

std::vector<std::string> doStats(const Arena &arena) {
    int avg = averageHp(arena);
    int med = medianHp(arena);
    std::string leader = weaponLeader(arena);
    std::string text = "OK STATS " + std::to_string(arena.tick) + " " + std::to_string(arena.moves)
        + " " + std::to_string(arena.attacks) + " " + std::to_string(arena.pickups) + " "
        + std::to_string(arena.damage) + " " + std::to_string(arena.kills) + " "
        + std::to_string(avg) + " " + std::to_string(med) + " " + leader;
    std::vector<std::string> out;
    out.push_back(text);
    return out;
}
