#include "common.hpp"
using namespace std;
using namespace engine;

Metrics engine::evaluateMetrics(const Registry& repo) {
    Metrics stats;
    vector<i64> areas;
    for (const Shape& shape : repo.allShapes()) {
        areas.push_back(areaOf(shape));
        stats.totalFill += shape.fill;
    }
    stats.count = static_cast<i64>(areas.size());
    if (stats.count == 0) return stats;
    sort(areas.begin(), areas.end());
    for (i64 area : areas) stats.totalArea += area;
    stats.meanArea = stats.totalArea / stats.count;
    stats.medianArea = areas[static_cast<size_t>((stats.count - 1) / 2)];
    stats.maxArea = areas.back();
    stats.minArea = areas.front();
    return stats;
}

string engine::renderReport(const Registry& repo) {
    Metrics stats = evaluateMetrics(repo);
    return "REPORT count=" + to_string(stats.count) +
        " total_area=" + to_string(stats.totalArea) +
        " mean_area=" + to_string(stats.meanArea) +
        " median_area=" + to_string(stats.medianArea) +
        " max_area=" + to_string(stats.maxArea) +
        " min_area=" + to_string(stats.minArea) +
        " total_fill=" + to_string(stats.totalFill);
}
