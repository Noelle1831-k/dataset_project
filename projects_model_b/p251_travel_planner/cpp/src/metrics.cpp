#include "common.hpp"

namespace engine {

namespace {

i64 median_of(const std::vector<i64> &ordered) {
    std::size_t count = ordered.size();
    std::size_t middle = count / 2;
    if (count % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 percentile_of(const std::vector<i64> &ordered, i64 percent) {
    i64 count = static_cast<i64>(ordered.size());
    i64 index = (count * percent + 99) / 100 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index > count - 1) {
        index = count - 1;
    }
    return ordered[static_cast<std::size_t>(index)];
}

}  // namespace

Lines apply_report(Engine &engine, const Fields &fields) {
    allow_only(fields, {});
    std::vector<Route> routes = engine.reg.all();
    if (routes.empty()) {
        return Lines{"EMPTY REPORT"};
    }
    std::vector<i64> costs;
    std::array<i64, MODE_COUNT> sums{};
    sums.fill(0);
    i64 total = 0;
    i64 over_budget = 0;
    for (const Route &route : routes) {
        costs.push_back(route.cost);
        total += route.cost;
        over_budget += route.over;
        sums[static_cast<int>(route.mode)] += route.cost;
    }
    std::sort(costs.begin(), costs.end());
    std::array<i64, MODE_COUNT> counts = engine.reg.mode_counts();
    std::string modes;
    for (int index = 0; index < MODE_COUNT; ++index) {
        if (counts[index] == 0) {
            continue;
        }
        if (!modes.empty()) {
            modes += ",";
        }
        modes += std::string(mode_name(static_cast<Mode>(index))) + ":" +
                 std::to_string(counts[index]);
    }
    char buffer[512];
    std::snprintf(buffer, sizeof(buffer),
                  "REPORT count=%lld total_cost=%lld mean_cost=%lld median_cost=%lld "
                  "p90_cost=%lld min_cost=%lld max_cost=%lld over_budget=%lld modes=%s",
                  static_cast<long long>(costs.size()), static_cast<long long>(total),
                  static_cast<long long>(total / static_cast<i64>(costs.size())),
                  static_cast<long long>(median_of(costs)),
                  static_cast<long long>(percentile_of(costs, 90)),
                  static_cast<long long>(costs.front()),
                  static_cast<long long>(costs.back()),
                  static_cast<long long>(over_budget), modes.c_str());
    Lines lines{std::string(buffer)};
    for (int index = 0; index < MODE_COUNT; ++index) {
        if (counts[index] == 0) {
            continue;
        }
        lines.push_back("MODE " + std::string(mode_name(static_cast<Mode>(index))) +
                        " count=" + std::to_string(counts[index]) +
                        " mean_cost=" + std::to_string(sums[index] / counts[index]));
    }
    return lines;
}

}  // namespace engine
