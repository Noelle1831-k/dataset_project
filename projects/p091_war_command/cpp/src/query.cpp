#include "app.hpp"

std::vector<const Unit *> filter_units(const State &state, bool filtered,
                                       const std::string &terr_name)
{
    std::vector<const Unit *> result;
    for (size_t i = 0; i < state.units.size(); i += 1) {
        const Unit &unit = state.units[i];
        if (!filtered || unit.terr == terr_name) {
            result.push_back(&unit);
        }
    }
    return result;
}

const Unit *strongest(const State &state, bool filtered,
                      const std::string &terr_name)
{
    std::vector<const Unit *> units = filter_units(state, filtered, terr_name);
    const Unit *best = NULL;
    for (size_t i = 0; i < units.size(); i += 1) {
        const Unit *unit = units[i];
        if (best == NULL) {
            best = unit;
            continue;
        }
        long long power = unit->count * unit_attack(unit->type);
        long long best_power = best->count * unit_attack(best->type);
        if (power > best_power) {
            best = unit;
        } else if (power == best_power && unit->id < best->id) {
            best = unit;
        }
    }
    return best;
}
