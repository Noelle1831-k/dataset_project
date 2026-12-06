#include "app.hpp"

long long median_points(const std::vector<Skill> &skills) {
    if (skills.empty()) {
        return 0;
    }
    std::vector<long long> values;
    for (std::size_t i = 0; i < skills.size(); ++i) {
        values.push_back(skills[i].total_points);
    }
    std::sort(values.begin(), values.end());
    std::size_t n = values.size();
    return values[(n - 1) / 2];
}

std::string stats_line(const Store &store) {
    int n = store.count();
    int active = 0;
    long long points = 0;
    long long reps = 0;
    for (std::size_t i = 0; i < store.skills.size(); ++i) {
        const Skill &skill = store.skills[i];
        if (skill.status == 0) {
            active += 1;
        }
        points += skill.total_points;
        reps += skill.total_reps;
    }
    long long avg = 0;
    if (n > 0) {
        avg = points / n;
    }
    long long median = median_points(store.skills);
    std::string top = best_id(store);
    return "STATS n=" + std::to_string(n) + " active=" + std::to_string(active) +
           " points=" + std::to_string(points) + " reps=" + std::to_string(reps) +
           " avg=" + std::to_string(avg) + " median=" + std::to_string(median) +
           " top=" + top;
}
