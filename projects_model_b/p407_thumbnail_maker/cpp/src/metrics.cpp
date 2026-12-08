#include "common.hpp"

using namespace std;
using namespace engine;

MetricsCalculator::MetricsCalculator(const Registry &registry) : registry_(registry) {}

string MetricsCalculator::project_line(const string &ident) const {
    const Entity *item = registry_.find(ident);
    if (item == nullptr) {
        return "";
    }
    return "PROJECT id=" + item->ident + " title=" + item->title + " width="
        + to_string(item->width) + " height=" + to_string(item->height)
        + " style=" + item->style + " filter=" + item->filter_name
        + " state=" + item->state + " revision=" + to_string(item->revision)
        + " renders=" + to_string(item->renders) + " score="
        + to_string(item->score) + " checksum=" + to_string(item->checksum);
}

string MetricsCalculator::summary_line() const {
    vector<Entity> items = registry_.ordered();
    int total = static_cast<int>(items.size());
    if (total == 0) {
        return "";
    }
    int ready = 0;
    i64 width_total = 0;
    i64 height_total = 0;
    i64 score_total = 0;
    i64 area_total = 0;
    int score_max = 0;
    vector<i64> areas;
    for (const Entity &item : items) {
        if (item.state == "READY") ready += 1;
        i64 area = static_cast<i64>(item.width) * item.height;
        areas.push_back(area);
        area_total += area;
        width_total += item.width;
        height_total += item.height;
        score_total += item.score;
        score_max = max(score_max, item.score);
    }
    sort(areas.begin(), areas.end());
    i64 median = 0;
    int middle = total / 2;
    if (total % 2 == 0) {
        median = (areas[static_cast<size_t>(middle - 1)]
            + areas[static_cast<size_t>(middle)]) / 2;
    } else {
        median = areas[static_cast<size_t>(middle)];
    }
    int p90_index = (9 * total + 9) / 10 - 1;
    return "SUMMARY count=" + to_string(total) + " ready=" + to_string(ready)
        + " draft=" + to_string(total - ready) + " area_total=" + to_string(area_total)
        + " width_avg=" + to_string(width_total / total) + " height_avg="
        + to_string(height_total / total) + " score_avg="
        + to_string(score_total / total) + " area_median=" + to_string(median)
        + " area_p90=" + to_string(areas[static_cast<size_t>(p90_index)])
        + " score_max=" + to_string(score_max);
}
