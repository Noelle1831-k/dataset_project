#include "app.hpp"

// Integer-only aggregate report over the whole trip container.

long long median_of(const std::vector<long long> &values) {
    size_t size = values.size();
    if (size == 0) {
        return 0;
    }
    size_t mid = size / 2;
    if (size % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

int outlier_count(const Store &store, long long median) {
    int total = 0;
    for (size_t i = 0; i < store.trips.size(); i += 1) {
        long long budget = store.trips[i].budget;
        if (budget > 0 && budget > 2 * median) {
            total += 1;
        }
    }
    return total;
}

std::string favorite_activity(const Store &store, long long &count) {
    std::vector<std::string> names;
    for (size_t i = 0; i < store.trips.size(); i += 1) {
        const Trip &trip = store.trips[i];
        for (size_t j = 0; j < trip.acts.size(); j += 1) {
            names.push_back(trip.acts[j]);
        }
    }
    std::sort(names.begin(), names.end());
    std::string best = "-";
    long long best_count = 0;
    size_t i = 0;
    while (i < names.size()) {
        size_t j = i + 1;
        while (j < names.size() && names[j] == names[i]) {
            j += 1;
        }
        long long run = static_cast<long long>(j - i);
        if (run > best_count) {
            best_count = run;
            best = names[i];
        }
        i = j;
    }
    count = best_count;
    return best;
}

std::vector<std::string> build_stats(const Store &store) {
    long long total = static_cast<long long>(store.trips.size());
    long long past = 0;
    long long future = 0;
    long long active = 0;
    std::vector<long long> budgets;
    long long budget_sum = 0;
    long long score_sum = 0;
    long long max_score = 0;
    long long duration = 0;
    long long flagged = 0;
    for (size_t i = 0; i < store.trips.size(); i += 1) {
        const Trip &trip = store.trips[i];
        std::string status = status_of(trip);
        if (status == "PAST") {
            past += 1;
        } else if (status == "FUTURE") {
            future += 1;
        } else {
            active += 1;
        }
        budgets.push_back(trip.budget);
        budget_sum += trip.budget;
        score_sum += trip.score;
        if (trip.score > max_score) {
            max_score = trip.score;
        }
        duration += duration_of(trip);
        if (is_flagged(trip)) {
            flagged += 1;
        }
    }
    std::sort(budgets.begin(), budgets.end());
    long long median = median_of(budgets);
    long long avg_budget = 0;
    long long avg_score = 0;
    if (total > 0) {
        avg_budget = budget_sum / total;
        avg_score = score_sum / total;
    }
    long long fav_count = 0;
    std::string fav_name = favorite_activity(store, fav_count);
    std::vector<std::string> lines;
    lines.push_back("TOTAL " + std::to_string(total));
    lines.push_back("PAST " + std::to_string(past));
    lines.push_back("FUTURE " + std::to_string(future));
    lines.push_back("ACTIVE " + std::to_string(active));
    lines.push_back("BUDGET " + std::to_string(budget_sum));
    lines.push_back("AVGBUDGET " + std::to_string(avg_budget));
    lines.push_back("MEDIANBUDGET " + std::to_string(median));
    lines.push_back("MAXSCORE " + std::to_string(max_score));
    lines.push_back("AVGSCORE " + std::to_string(avg_score));
    lines.push_back("DURATION " + std::to_string(duration));
    lines.push_back("FLAGGED " + std::to_string(flagged));
    lines.push_back("OUTLIERS " + std::to_string(outlier_count(store, median)));
    lines.push_back("FAVACT " + fav_name + " " + std::to_string(fav_count));
    return lines;
}
