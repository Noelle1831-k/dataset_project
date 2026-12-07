#include "app.hpp"

long long ratio_percent(long long part, long long whole) {
    if (whole <= 0) {
        return 0;
    }
    return (part * 100) / whole;
}

long long score_value(const Empire &emp) {
    long long base = emp.gold / 2 + emp.food / 3 + emp.wood / 4;
    base += attack_power(emp) * 10;
    base += defense_value(emp) * 5;
    base += emp.turn;
    return base;
}

std::vector<std::string> stats_lines(const Empire &emp, int depth) {
    std::vector<std::string> lines;
    lines.push_back("STAT gold " + std::to_string(emp.gold));
    lines.push_back("STAT food " + std::to_string(emp.food));
    lines.push_back("STAT wood " + std::to_string(emp.wood));
    lines.push_back("STAT turn " + std::to_string(emp.turn));
    lines.push_back("STAT power " + std::to_string(attack_power(emp)));
    lines.push_back("STAT defense " + std::to_string(defense_value(emp)));
    lines.push_back("STAT upkeep " + std::to_string(upkeep_value(emp)));
    lines.push_back("STAT buildings " + std::to_string(total_buildings(emp)));
    lines.push_back("STAT units " + std::to_string(total_units(emp)));
    lines.push_back("STAT score " + std::to_string(score_value(emp)));
    lines.push_back("STAT raids " + std::to_string(emp.raids));
    lines.push_back("STAT wins " + std::to_string(emp.wins));
    lines.push_back("STAT deserters " + std::to_string(emp.deserters));
    lines.push_back("STAT winrate " + std::to_string(ratio_percent(emp.wins, emp.raids)));
    if (depth >= 0) {
        lines.push_back("STAT depth " + std::to_string(depth));
    }
    return lines;
}
