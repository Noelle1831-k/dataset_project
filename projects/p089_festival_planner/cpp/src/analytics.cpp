#include "app.hpp"

ll integer_mean(const std::vector<ll> &values) {
    if (values.empty()) {
        return 0;
    }
    ll total = 0;
    for (size_t i = 0; i < values.size(); ++i) {
        total += values[i];
    }
    return total / static_cast<ll>(values.size());
}

ll median_value(const std::vector<ll> &values) {
    if (values.empty()) {
        return 0;
    }
    std::vector<ll> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

std::string top_genre(const std::map<std::string, int> &counts) {
    std::string best = "";
    int best_count = 0;
    for (std::map<std::string, int>::const_iterator it = counts.begin(); it != counts.end(); ++it) {
        int current = it->second;
        if (current > best_count || (current == best_count && best.empty())) {
            best = it->first;
            best_count = current;
        }
    }
    return best;
}

std::string format_day(const DayMetrics &metrics) {
    const char *name = WEATHER_NAMES[metrics.weather];
    return "DAY " + std::to_string(metrics.day)
           + " weather=" + name
           + " tickets=" + std::to_string(metrics.tickets)
           + " revenue_cents=" + std::to_string(metrics.revenue)
           + " delta=" + std::to_string(metrics.delta);
}

std::vector<std::string> stats_lines(Festival &state) {
    std::vector<std::string> lines;
    if (!state.initialized) {
        lines.push_back("ERR E_STATE");
        return lines;
    }
    std::vector<ll> draws;
    for (size_t i = 0; i < state.bookings.size(); ++i) {
        draws.push_back(state.bookings[i].draw);
    }
    std::map<std::string, int> counts = state.genre_summary();
    ll average = integer_mean(draws);
    ll median = median_value(draws);
    ll minimum = draws.empty() ? 0 : *std::min_element(draws.begin(), draws.end());
    ll maximum = draws.empty() ? 0 : *std::max_element(draws.begin(), draws.end());
    std::string genre = counts.empty() ? "none" : top_genre(counts);
    lines.push_back("STATS bookings=" + std::to_string(state.count())
                    + " budget=" + std::to_string(state.budget)
                    + " spent=" + std::to_string(state.spent)
                    + " revenue_cents=" + std::to_string(state.revenue_cents)
                    + " tickets=" + std::to_string(state.tickets)
                    + " rep=" + std::to_string(state.reputation)
                    + " day=" + std::to_string(state.day)
                    + " price_cents=" + std::to_string(state.price_cents)
                    + " avg_draw=" + std::to_string(average)
                    + " median_draw=" + std::to_string(median)
                    + " min_draw=" + std::to_string(minimum)
                    + " max_draw=" + std::to_string(maximum)
                    + " genres=" + std::to_string(counts.size())
                    + " top_genre=" + genre);
    return lines;
}

std::string mode_state(Festival &state) {
    if (state.count() == 0) {
        return "empty";
    }
    if (state.budget < 0) {
        return "debt";
    }
    return "active";
}
