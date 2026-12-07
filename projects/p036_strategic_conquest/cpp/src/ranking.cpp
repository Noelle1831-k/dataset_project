#include "app.hpp"

struct RankEntry {
    int idx;
    int terr;
    int troops;
    long long gold;
    std::string name;
};

static bool rank_less(const RankEntry &a, const RankEntry &b) {
    if (a.terr != b.terr) {
        return a.terr > b.terr;
    }
    if (a.troops != b.troops) {
        return a.troops > b.troops;
    }
    if (a.gold != b.gold) {
        return a.gold > b.gold;
    }
    return a.name < b.name;
}

std::vector<std::string> rank_command(Game &game, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return {"ERR SYNTAX"};
    }
    if (!game.ready) {
        return {"ERR INIT"};
    }
    std::vector<RankEntry> entries;
    for (std::size_t i = 0; i < game.empires.size(); ++i) {
        int owner = static_cast<int>(i);
        RankEntry entry;
        entry.idx = owner;
        entry.terr = game.owned_count(owner);
        entry.troops = game.owned_troops(owner);
        entry.gold = game.empires[i].gold;
        entry.name = game.empires[i].name;
        entries.push_back(entry);
    }
    std::sort(entries.begin(), entries.end(), rank_less);
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(entries.size()));
    for (std::size_t i = 0; i < entries.size(); ++i) {
        const RankEntry &entry = entries[i];
        lines.push_back("R " + std::to_string(i + 1) + " " + entry.name + " " +
                        std::to_string(entry.terr) + " " + std::to_string(entry.troops) + " " +
                        std::to_string(entry.gold));
    }
    return lines;
}
