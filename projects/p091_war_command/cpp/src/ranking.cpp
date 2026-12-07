#include "app.hpp"

#include <algorithm>

long long unit_power(const Unit &unit)
{
    return unit.count * unit_attack(unit.type);
}

static bool rank_less(const Unit *left, const Unit *right)
{
    long long left_power = unit_power(*left);
    long long right_power = unit_power(*right);
    if (left_power != right_power) {
        return left_power > right_power;
    }
    return left->id < right->id;
}

std::vector<std::string> rank_units(const State &state, long long limit,
                                    bool filtered, const std::string &terr_name)
{
    std::vector<std::string> out;
    if (!state.inited) {
        out.push_back(err_line("NOT_INIT"));
        return out;
    }
    if (filtered && find_terr(state, terr_name) == NULL) {
        out.push_back(err_line("NO_TERR"));
        return out;
    }
    std::vector<const Unit *> pool = filter_units(state, filtered, terr_name);
    std::sort(pool.begin(), pool.end(), rank_less);
    long long size = static_cast<long long>(pool.size());
    long long shown = limit < size ? limit : size;
    out.push_back("RANK " + std::to_string(shown));
    for (long long index = 0; index < shown; index += 1) {
        const Unit *unit = pool[static_cast<size_t>(index)];
        out.push_back(std::to_string(index + 1) + " " + unit->id + " " + unit->type + " " +
                      std::to_string(unit->count) + " " +
                      std::to_string(unit_power(*unit)) + " " + unit->terr);
    }
    return out;
}
