#include "common.hpp"

using namespace std;
using namespace engine;

string Metrics::summary(const Registry& registry, const TownState& state) {
    ostringstream text;
    text << "SUMMARY tick=" << state.tick << " buildings=" << registry.count()
         << " gold=" << state.gold << " mana=" << state.mana << " wood=" << state.wood
         << " pop=" << state.population << " happy=" << state.happiness
         << " prosperity=" << dom_prosperity(state, registry.all());
    return text.str();
}

string Metrics::inspect(const Building& item) {
    const pair<i64, i64> upkeep = dom_upkeep(item);
    ostringstream text;
    text << "BUILDING id=" << item.id << " type=" << item.type << " tier=" << item.tier
         << " x=" << item.x << " y=" << item.y << " value=" << dom_value(item)
         << " upkeep_gold=" << upkeep.first << " upkeep_mana=" << upkeep.second
         << " invested_gold=" << item.invested_gold;
    return text.str();
}

string Metrics::list_row(i64 position, const Building& item) {
    ostringstream text;
    text << "ROW rank=" << position << " id=" << item.id << " type=" << item.type
         << " tier=" << item.tier << " value=" << dom_value(item)
         << " x=" << item.x << " y=" << item.y;
    return text.str();
}

string Metrics::rank_row(i64 position, const Building& item) {
    ostringstream text;
    text << "RANK pos=" << position << " id=" << item.id << " value=" << dom_value(item)
         << " tier=" << item.tier << " type=" << item.type;
    return text.str();
}

string Metrics::statistics(const vector<Building>& rows) {
    vector<i64> values;
    for (const Building& item : rows) {
        values.push_back(dom_value(item));
    }
    sort(values.begin(), values.end());
    const size_t count = values.size();
    if (count == 0) {
        return "STATS n=0 total=0 mean_x100=0 median=0 p90=0 min=0 max=0";
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    const i64 mean = total * 100 / static_cast<i64>(count);
    i64 median = values[count / 2];
    if (count % 2 == 0) {
        median = (values[count / 2 - 1] + values[count / 2]) / 2;
    }
    const i64 p90 = values[(count - 1) * 90 / 100];
    ostringstream text;
    text << "STATS n=" << count << " total=" << total << " mean_x100=" << mean
         << " median=" << median << " p90=" << p90 << " min=" << values.front()
         << " max=" << values.back();
    return text.str();
}
