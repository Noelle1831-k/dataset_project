#include "common.hpp"
using namespace std;
using namespace engine;

Stats engine::met_compute(const Registry &registry) {
    Stats stats;
    vector<i64> levels;
    for (const auto &entry : registry.buildings) levels.push_back(entry.second.level);
    sort(levels.begin(), levels.end());
    stats.count = static_cast<int>(levels.size());
    i64 total = 0;
    for (i64 level : levels) total += level;
    stats.mean = stats.count ? total / stats.count : 0;
    if (stats.count == 1 || stats.count % 2 == 1) {
        stats.median = stats.count ? levels[static_cast<size_t>(stats.count / 2)] : 0;
    } else if (stats.count > 0) {
        stats.median = (levels[static_cast<size_t>(stats.count / 2 - 1)]
                        + levels[static_cast<size_t>(stats.count / 2)]) / 2;
    }
    if (stats.count > 0) {
        int rank = (9 * stats.count + 9) / 10;
        stats.p90 = levels[static_cast<size_t>(max(0, rank - 1))];
    }
    i64 construction = 0;
    for (const auto &entry : registry.buildings) construction += dom_building_score(entry.second);
    stats.score = registry.gold / 10 + registry.food / 20 + registry.army * 2 + construction;
    stats.power = registry.army + static_cast<i64>(registry.barracks_count()) * 20
                  + static_cast<i64>(registry.total_levels()) * 5;
    for (i64 level : levels) {
        if (level >= 3) stats.high++;
    }
    return stats;
}

string engine::met_state(const Registry &registry) {
    ostringstream out;
    out << "STATE turn=" << registry.turn << " gold=" << registry.gold
        << " food=" << registry.food << " army=" << registry.army
        << " buildings=" << registry.count() << " raids=" << registry.raids
        << " wins=" << registry.wins << " losses=" << registry.losses
        << " alert=" << registry.alerts;
    return out.str();
}

string engine::met_stats(const Registry &registry) {
    Stats stats = met_compute(registry);
    ostringstream out;
    out << "STATS score=" << stats.score << " buildings=" << stats.count
        << " farms=" << registry.type_count("farm") << " mines=" << registry.type_count("mine")
        << " barracks=" << registry.barracks_count() << " power=" << stats.power
        << " mean_level=" << stats.mean << " median_level=" << stats.median
        << " p90_level=" << stats.p90 << " high_level=" << stats.high
        << " raids=" << registry.raids << " wins=" << registry.wins
        << " losses=" << registry.losses << " alert=" << registry.alerts;
    return out.str();
}

vector<string> engine::met_filter(const Registry &registry, const string *kind, int min_level) {
    vector<string> lines;
    vector<Building> matches = srch_filter(registry, kind, min_level);
    lines.push_back("FILTER count=" + to_string(matches.size()));
    for (const Building &item : matches) {
        ostringstream out;
        out << "ITEM id=" << item.id << " type=" << item.type << " level=" << item.level
            << " score=" << dom_building_score(item);
        lines.push_back(out.str());
    }
    return lines;
}

vector<string> engine::met_rank(const Registry &registry, int top) {
    vector<string> lines;
    vector<Building> items = srch_rank(registry, top);
    if (items.empty()) {
        lines.push_back("RANK none");
        return lines;
    }
    for (size_t index = 0; index < items.size(); index++) {
        ostringstream out;
        out << "RANK rank=" << index + 1 << " id=" << items[index].id << " type=" << items[index].type
            << " level=" << items[index].level << " score=" << dom_building_score(items[index]);
        lines.push_back(out.str());
    }
    return lines;
}
