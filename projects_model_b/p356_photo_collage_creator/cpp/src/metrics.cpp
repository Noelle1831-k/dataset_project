#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::met_intersection(const Placement &left, const Placement &right) {
    int dx = min(left.x + left.w, right.x + right.w) - max(left.x, right.x);
    int dy = min(left.y + left.h, right.y + right.h) - max(left.y, right.y);
    if (dx <= 0 || dy <= 0) {
        return 0;
    }
    return static_cast<i64>(dx) * static_cast<i64>(dy);
}

i64 engine::met_overlap(const Canvas &canvas) {
    vector<const Placement *> ordered;
    for (const auto &entry : canvas.placements) {
        ordered.push_back(&entry.second);
    }
    i64 total = 0;
    for (size_t i = 0; i < ordered.size(); ++i) {
        for (size_t j = i + 1; j < ordered.size(); ++j) {
            total += met_intersection(*ordered[i], *ordered[j]);
        }
    }
    return total;
}

i64 engine::met_percentile(const vector<i64> &ordered, int percent) {
    if (ordered.empty()) {
        return 0;
    }
    size_t index = ((ordered.size() - 1) * static_cast<size_t>(percent)) / 100;
    return ordered[index];
}

ReportStats engine::met_calculate(const Canvas &canvas) {
    vector<i64> areas;
    i64 total_area = 0;
    for (const auto &entry : canvas.placements) {
        i64 area = entry.second.area();
        areas.push_back(area);
        total_area += area;
    }
    sort(areas.begin(), areas.end());
    ReportStats stats;
    stats.images = static_cast<i64>(areas.size());
    stats.area = total_area;
    stats.overlap = met_overlap(canvas);
    stats.coverage_bp = min<i64>(10000, (total_area * 10000) / canvas.capacity());
    i64 overlap_bp = (stats.overlap * 10000) / canvas.capacity();
    if (!areas.empty()) {
        stats.mean_area = total_area / stats.images;
        stats.median_area = met_percentile(areas, 50);
        stats.p90_area = met_percentile(areas, 90);
    }
    if (stats.images >= 3) {
        for (i64 area : areas) {
            if (area > stats.mean_area * 2) {
                stats.outliers += 1;
            }
        }
    }
    stats.score = stats.coverage_bp - min(stats.coverage_bp, overlap_bp * 2);
    if (stats.score < 0) {
        stats.score = 0;
    }
    return stats;
}

string engine::met_render_item(const Placement &placement) {
    ostringstream out;
    out << "ITEM " << placement.image_id << " x=" << placement.x
        << " y=" << placement.y << " w=" << placement.w << " h=" << placement.h
        << " rotation=" << placement.rotation << " border=" << placement.border
        << " area=" << placement.area();
    return out.str();
}

string engine::met_render_report(const string &canvas_id, const ReportStats &stats,
                                 int background) {
    ostringstream out;
    out << "REPORT " << canvas_id << " images=" << stats.images
        << " area=" << stats.area << " coverage_bp=" << stats.coverage_bp
        << " overlap=" << stats.overlap << " mean_area=" << stats.mean_area
        << " median_area=" << stats.median_area << " p90_area=" << stats.p90_area
        << " outliers=" << stats.outliers << " score=" << stats.score
        << " bg=" << background;
    return out.str();
}

string engine::met_render_create(const Canvas &canvas) {
    ostringstream out;
    out << "OK CREATE " << canvas.canvas_id << " " << canvas.width << " "
        << canvas.height << " " << canvas.background;
    return out.str();
}

string engine::met_render_place(const string &canvas_id, const Placement &placement) {
    ostringstream out;
    out << "OK PLACE " << canvas_id << " " << placement.image_id
        << " x=" << placement.x << " y=" << placement.y
        << " w=" << placement.w << " h=" << placement.h
        << " rotation=0 border=0";
    return out.str();
}

string engine::met_render_adjust(const string &canvas_id, const string &image_id,
                                 const string &field, int value) {
    ostringstream out;
    out << "OK ADJUST " << canvas_id << " " << image_id << " " << field << "=" << value;
    return out.str();
}
