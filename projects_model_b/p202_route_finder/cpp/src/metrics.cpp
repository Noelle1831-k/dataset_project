#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::efficiency_score(const Road& road) {
    return 1000000 / (road.distance * (100 + road.traffic));
}

i64 engine::score_for_mode(const Road& road, const string& mode) {
    if (mode == "quality") return road.quality;
    if (mode == "speed") return 100 - road.traffic;
    return efficiency_score(road);
}

ReportData engine::build_report(const Repository& repository) {
    ReportData data;
    vector<Road> roads = repository.all_roads();
    vector<i64> traffic;
    data.roads = static_cast<i64>(roads.size());
    data.nodes = repository.node_count();
    data.top = "-";
    i64 total_quality = 0;
    for (const Road& road : roads) {
        data.distance += road.distance;
        total_quality += road.quality;
        traffic.push_back(road.traffic);
        if (data.top == "-") {
            data.top = road.id;
        } else {
            const Road* current = repository.find(data.top);
            if (current != nullptr && road.quality > current->quality) {
                data.top = road.id;
            }
        }
    }
    sort(traffic.begin(), traffic.end());
    if (!roads.empty()) {
        data.avg_quality = total_quality / static_cast<i64>(roads.size());
        const i64 count = static_cast<i64>(traffic.size());
        data.median_traffic = traffic[static_cast<size_t>((count - 1) / 2)];
        const i64 rank = (9 * count + 9) / 10;
        data.p90_traffic = traffic[static_cast<size_t>(rank - 1)];
    }
    return data;
}

string engine::render_report(const ReportData& data) {
    return "OK REPORT roads=" + to_string(data.roads)
        + " nodes=" + to_string(data.nodes)
        + " distance=" + to_string(data.distance)
        + " avg_quality=" + to_string(data.avg_quality)
        + " median_traffic=" + to_string(data.median_traffic)
        + " p90_traffic=" + to_string(data.p90_traffic)
        + " top=" + data.top;
}
