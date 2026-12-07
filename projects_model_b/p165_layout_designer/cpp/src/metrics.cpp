#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

MetricsCalculator::MetricsCalculator(const Registry &registry) : registry_(registry) {}

string MetricsCalculator::item_report(const Element &element) const {
    i64 perimeter = 2 * (element.w + element.h);
    return "REPORT id=" + element.eid + " area=" + to_string(element.area()) +
           " perimeter=" + to_string(perimeter);
}

string MetricsCalculator::summary_report() const {
    vector<Element> elements = registry_.all();
    if (elements.empty()) {
        return "REPORT count=0 area_total=0 area_mean=0 area_median=0 area_p90=0 "
               "bbox_w=0 bbox_h=0 overlaps=0 occupancy_bp=0";
    }
    vector<i64> areas;
    for (const Element &item : elements) areas.push_back(item.area());
    sort(areas.begin(), areas.end());
    i64 count = static_cast<i64>(areas.size());
    i64 total = 0;
    for (i64 value : areas) total += value;
    i64 median = areas[static_cast<size_t>(count / 2)];
    if (count % 2 == 0) {
        median = (areas[static_cast<size_t>(count / 2 - 1)] +
                  areas[static_cast<size_t>(count / 2)]) / 2;
    }
    i64 rank = (9 * count + 9) / 10;
    i64 p90 = areas[static_cast<size_t>(rank - 1)];
    pair<i64, i64> bbox = registry_.bounds();
    i64 overlaps = count_overlaps(elements);
    i64 occupancy = total * 10000 / 1000000;
    return "REPORT count=" + to_string(count) + " area_total=" + to_string(total) +
           " area_mean=" + to_string(total / count) + " area_median=" + to_string(median) +
           " area_p90=" + to_string(p90) + " bbox_w=" + to_string(bbox.first) +
           " bbox_h=" + to_string(bbox.second) + " overlaps=" + to_string(overlaps) +
           " occupancy_bp=" + to_string(occupancy);
}

vector<string> render_filter(const vector<Element> &elements) {
    vector<string> lines;
    for (const Element &item : elements) lines.push_back(item.row());
    lines.push_back("COUNT n=" + to_string(elements.size()));
    return lines;
}

} // namespace engine
