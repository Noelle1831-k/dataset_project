#include "common.hpp"

namespace engine {

i64 integer_mean(const std::vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 lower_median(const std::vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    std::vector<i64> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    std::size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

Metrics evaluate_metrics(const Registry &registry, i64 capacity) {
    std::vector<i64> skills;
    std::vector<i64> salaries;
    for (const Employee &employee : registry.all()) {
        skills.push_back(employee.skill);
        salaries.push_back(employee.salary);
    }
    Metrics metrics;
    metrics.mean_skill = integer_mean(skills);
    metrics.median_salary = lower_median(salaries);
    metrics.capacity = capacity;
    return metrics;
}

std::vector<std::string> report_lines(const State &state, const Registry &registry,
                                      i64 capacity, const std::string &role,
                                      const std::string &sort_key, i64 top) {
    Metrics metrics = evaluate_metrics(registry, capacity);
    i64 profit = state.total_revenue - state.total_cost;
    std::vector<std::string> lines;
    lines.push_back("REPORT turn=" + std::to_string(state.turn) +
                    " capital=" + std::to_string(state.capital) +
                    " revenue=" + std::to_string(state.total_revenue) +
                    " cost=" + std::to_string(state.total_cost) +
                    " profit=" + std::to_string(profit) +
                    " staff=" + std::to_string(registry.count()));
    lines.push_back("METRICS mean_skill=" + std::to_string(metrics.mean_skill) +
                    " median_salary=" + std::to_string(metrics.median_salary) +
                    " capacity=" + std::to_string(metrics.capacity));
    if (!role.empty()) {
        lines.push_back("FILTER role=" + role +
                        " count=" + std::to_string(filter_staff(registry.all(), role).size()));
    }
    std::vector<Employee> chosen = leaderboard(registry.all(), role, sort_key, top);
    if (chosen.empty()) {
        lines.push_back("EMPTY");
        return lines;
    }
    for (std::size_t index = 0; index < chosen.size(); ++index) {
        lines.push_back("EMP rank=" + std::to_string(index + 1) + " " +
                        canonical(chosen[index]));
    }
    return lines;
}

} // namespace engine
