#include "app.hpp"

int unit_score(const Unit &unit) {
    int bonus = 0;
    if (unit.role == "TANK") {
        bonus = 10;
    } else if (unit.role == "DPS") {
        bonus = 25;
    } else if (unit.role == "SUPPORT") {
        bonus = 20;
    }
    return 3 * unit.power + 2 * unit.armor + unit.hp / 10 + bonus;
}

static bool rank_compare(Unit *left, Unit *right) {
    int left_score = unit_score(*left);
    int right_score = unit_score(*right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    return left->uid < right->uid;
}

std::vector<Unit *> rank_rows(State &state, int limit, const std::string &role,
                              bool use_role, int min_power) {
    std::vector<Unit *> filtered;
    filtered_units(state, role, use_role, min_power, filtered);
    std::sort(filtered.begin(), filtered.end(), rank_compare);
    std::vector<Unit *> rows;
    for (int i = 0; i < (int)filtered.size(); i += 1) {
        if (i >= limit) {
            break;
        }
        rows.push_back(filtered[i]);
    }
    return rows;
}
