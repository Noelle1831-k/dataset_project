#include "app.hpp"

Agg collect(const Store &store) {
    Agg agg;
    agg.n_active = 0;
    agg.n_reserve = 0;
    agg.n_retired = 0;
    agg.sum_power = 0;
    agg.sum_cost = 0;
    agg.active_power = 0;
    for (std::map<std::string, Unit>::const_iterator it = store.units.begin(); it != store.units.end(); ++it) {
        const Unit &unit = it->second;
        if (unit.status == "ACTIVE") {
            agg.n_active += 1;
            agg.active_power += unit.power;
            agg.sum_power += unit.power;
            agg.sum_cost += unit.cost;
        } else if (unit.status == "RESERVE") {
            agg.n_reserve += 1;
            agg.sum_power += unit.power;
            agg.sum_cost += unit.cost;
        } else {
            agg.n_retired += 1;
        }
    }
    return agg;
}

std::vector<std::string> opEval(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (!args.empty()) {
        lines.push_back("ERR ARG");
        return lines;
    }
    Agg agg = collect(store);
    long long score = agg.active_power + 3 * agg.n_active - 2 * agg.n_retired;
    long long denom = agg.n_active;
    if (denom < 1) {
        denom = 1;
    }
    long long avg = agg.active_power / denom;
    std::vector<Unit> rows;
    for (std::map<std::string, Unit>::const_iterator it = store.units.begin(); it != store.units.end(); ++it) {
        rows.push_back(it->second);
    }
    long long best = bestPower(rows);
    lines.push_back("EVAL " + std::to_string(score) + " " + std::to_string(avg) + " " + std::to_string(best));
    return lines;
}

std::vector<std::string> opStats(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (!args.empty()) {
        lines.push_back("ERR ARG");
        return lines;
    }
    Agg agg = collect(store);
    std::string line = "STATS ";
    line += std::to_string(store.tick);
    line += " ";
    line += std::to_string(store.budget);
    line += " ";
    line += std::to_string(agg.n_active);
    line += " ";
    line += std::to_string(agg.n_reserve);
    line += " ";
    line += std::to_string(agg.n_retired);
    line += " ";
    line += std::to_string(agg.sum_power);
    line += " ";
    line += std::to_string(agg.sum_cost);
    lines.push_back(line);
    return lines;
}
