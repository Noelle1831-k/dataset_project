#include "common.hpp"
using namespace std;
namespace engine {

i64 floor_mean(const std::vector<i64>& values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

i64 median(std::vector<i64> values) {
    if (values.empty()) return 0;
    std::sort(values.begin(), values.end());
    std::size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

std::string format_asset(const Asset& asset) {
    return "ASSET id=" + asset.id + " kind=" + asset.kind + " palette=" + to_string(asset.palette) +
        " complexity=" + to_string(asset.complexity) + " score=" + to_string(asset.score) +
        " status=" + asset.status + " rev=" + to_string(asset.rev);
}

std::string format_rank(i64 rank, const Asset& asset) {
    return "RANK rank=" + to_string(rank) + " id=" + asset.id + " score=" + to_string(asset.score) +
        " complexity=" + to_string(asset.complexity);
}

std::string report(const Registry& registry) {
    std::map<std::string, i64> counts = registry.status_counts();
    std::vector<Asset> assets = registry.all_assets();
    std::vector<i64> scores;
    for (const Asset& asset : assets) scores.push_back(asset.score);
    i64 top = 0;
    if (!scores.empty()) top = *std::max_element(scores.begin(), scores.end());
    return "REPORT total=" + to_string(assets.size()) + " draft=" + to_string(counts["DRAFT"]) +
        " review=" + to_string(counts["REVIEW"]) + " approved=" + to_string(counts["APPROVED"]) +
        " archived=" + to_string(counts["ARCHIVED"]) + " avg_score=" + to_string(floor_mean(scores)) +
        " median_score=" + to_string(median(scores)) + " max_score=" + to_string(top) +
        " alerts=" + to_string(registry.alerts);
}

}  // namespace engine
