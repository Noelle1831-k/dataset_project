#include "app.hpp"

#include <algorithm>

Stats::Stats()
    : count(0), total_dist(0), total_dur(0), total_cost(0), mean_cost(0),
      median_cost(0), outliers(0) {
}

Stats compute_stats(const std::vector<Route> &routes) {
    Stats result;
    result.count = static_cast<long long>(routes.size());
    if (result.count == 0) {
        return result;
    }
    std::vector<long long> costs;
    for (std::size_t index = 0; index < routes.size(); ++index) {
        result.total_dist += routes[index].dist;
        result.total_dur += routes[index].dur;
        result.total_cost += routes[index].cost;
        costs.push_back(routes[index].cost);
    }
    result.mean_cost = result.total_cost / result.count;
    std::sort(costs.begin(), costs.end());
    result.median_cost = costs[static_cast<std::size_t>((result.count - 1) / 2)];
    for (std::size_t index = 0; index < costs.size(); ++index) {
        if (costs[index] * result.count > 2 * result.total_cost) {
            result.outliers += 1;
        }
    }
    return result;
}

std::string format_stats(const std::string &mode, const Stats &result) {
    std::string text = "OK STATS " + mode + " " + std::to_string(result.count);
    text += " " + std::to_string(result.total_dist);
    text += " " + std::to_string(result.total_dur);
    text += " " + std::to_string(result.total_cost);
    text += " " + std::to_string(result.mean_cost);
    text += " " + std::to_string(result.median_cost);
    text += " " + std::to_string(result.outliers);
    return text;
}

std::string stats_command(Store &state, const std::string &mode) {
    std::vector<Route> routes = by_mode(state, mode);
    Stats result = compute_stats(routes);
    return format_stats(mode, result);
}
