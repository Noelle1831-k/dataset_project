#include "app.hpp"

#include <algorithm>

static long long power_sum(const State &state)
{
    long long total = 0;
    for (size_t i = 0; i < state.units.size(); i += 1) {
        total += unit_power(state.units[i]);
    }
    return total;
}

static long long median_power(const State &state)
{
    std::vector<long long> powers;
    for (size_t i = 0; i < state.units.size(); i += 1) {
        powers.push_back(unit_power(state.units[i]));
    }
    std::sort(powers.begin(), powers.end());
    size_t size = powers.size();
    if (size == 0) {
        return 0;
    }
    size_t middle = size / 2;
    if (size % 2 == 1) {
        return powers[middle];
    }
    return (powers[middle - 1] + powers[middle]) / 2;
}

std::vector<std::string> stats_report(const State &state)
{
    std::vector<std::string> out;
    if (!state.inited) {
        out.push_back(err_line("NOT_INIT"));
        return out;
    }
    const Unit *best = strongest(state, false, "");
    std::string top_id = best == NULL ? "-" : best->id;
    out.push_back("UNITS " + std::to_string(static_cast<long long>(state.units.size())));
    out.push_back("GOLD " + std::to_string(state.gold));
    out.push_back("SUPPLY " + std::to_string(supply_used(state)) + " " +
                  std::to_string(state.cap));
    out.push_back("TERR " + std::to_string(owned_count(state)) + " " +
                  std::to_string(static_cast<long long>(state.terrs.size())));
    out.push_back("POWER " + std::to_string(power_sum(state)));
    out.push_back("TOP " + top_id);
    out.push_back("MEDIAN " + std::to_string(median_power(state)));
    return out;
}
