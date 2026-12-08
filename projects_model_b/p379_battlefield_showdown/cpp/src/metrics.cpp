#include "common.hpp"

namespace engine {

i64 met_mean(const vector<i64> &values) {
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 met_median(const vector<i64> &values) {
    vector<i64> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    size_t mid = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

i64 met_percentile(const vector<i64> &values, i64 pct) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    i64 rank = (pct * static_cast<i64>(ordered.size()) + 99) / 100;
    i64 index = rank - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= static_cast<i64>(ordered.size())) {
        index = static_cast<i64>(ordered.size()) - 1;
    }
    return ordered[static_cast<size_t>(index)];
}

i64 met_outliers(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 center = met_mean(values);
    i64 low = center / 2;
    i64 high = center * 2;
    i64 count = 0;
    for (i64 value : values) {
        if (value < low || value > high) {
            count += 1;
        }
    }
    return count;
}

i64 met_holder_count(const Registry &registry, Team team) {
    i64 total = 0;
    string wanted = team_name(team);
    for (const auto &entry : registry.zones) {
        if (entry.second.holder == wanted) {
            total += 1;
        }
    }
    return total;
}

i64 met_team_score(const Registry &registry, Team team) {
    vector<Unit> roster = registry.team_units(team);
    i64 active = 0;
    i64 total_damage = 0;
    i64 kills = 0;
    for (const Unit &unit : roster) {
        total_damage += unit.damage;
        kills += unit.kills;
        if (unit.status == UnitStatus::Active) {
            active += 1;
        }
    }
    return active * 100 + kills * 50 + met_holder_count(registry, team) * 300
        + total_damage / 10;
}

string met_format_unit(const Unit &unit) {
    return "UNIT id=" + unit.callsign + " team=" + team_name(unit.team)
        + " weapon=" + weapon_name(unit.weapon) + " hp="
        + std::to_string(unit.hp) + "/" + std::to_string(unit.max_hp)
        + " armor=" + std::to_string(unit.armor) + " damage="
        + std::to_string(unit.damage) + " kills="
        + std::to_string(unit.kills) + " status="
        + unit_status_name(unit.status) + " zone=" + unit.last_zone;
}

string met_format_team(const Registry &registry, Team team) {
    vector<Unit> roster = registry.team_units(team);
    i64 hp = 0;
    i64 max_hp = 0;
    i64 damage = 0;
    i64 kills = 0;
    i64 active = 0;
    for (const Unit &unit : roster) {
        hp += unit.hp;
        max_hp += unit.max_hp;
        damage += unit.damage;
        kills += unit.kills;
        if (unit.status == UnitStatus::Active) {
            active += 1;
        }
    }
    return "TEAM name=" + team_name(team) + " units="
        + std::to_string(roster.size()) + " active=" + std::to_string(active)
        + " hp=" + std::to_string(hp) + "/" + std::to_string(max_hp)
        + " damage=" + std::to_string(damage) + " kills="
        + std::to_string(kills) + " zones="
        + std::to_string(met_holder_count(registry, team)) + " score="
        + std::to_string(met_team_score(registry, team));
}

string met_summary(const Registry &registry) {
    vector<Unit> roster = registry.all_units();
    if (roster.empty()) {
        return "SUMMARY count=0 damage=0 kills=0 hp_mean=0 hp_median=0 "
               "hp_p90=0 outliers=0 history=0";
    }
    vector<i64> hp_values;
    i64 damage = 0;
    i64 kills = 0;
    for (const Unit &unit : roster) {
        hp_values.push_back(unit.hp);
        damage += unit.damage;
        kills += unit.kills;
    }
    return "SUMMARY count=" + std::to_string(roster.size()) + " damage="
        + std::to_string(damage) + " kills=" + std::to_string(kills)
        + " hp_mean=" + std::to_string(met_mean(hp_values)) + " hp_median="
        + std::to_string(met_median(hp_values)) + " hp_p90="
        + std::to_string(met_percentile(hp_values, 90)) + " outliers="
        + std::to_string(met_outliers(hp_values)) + " history="
        + std::to_string(roster.size());
}

vector<string> met_report(const Registry &registry, const string &metric,
                          i64 limit) {
    vector<Unit> ranked = search_rank(registry.all_units(), metric, limit);
    vector<string> lines;
    i64 position = 1;
    for (const Unit &unit : ranked) {
        lines.push_back("RANK n=" + std::to_string(position) + " id="
                        + unit.callsign + " team=" + team_name(unit.team)
                        + " metric=" + metric + " value="
                        + std::to_string(search_metric_value(unit, metric)));
        position += 1;
    }
    lines.push_back(met_summary(registry));
    return lines;
}

}  // namespace engine
