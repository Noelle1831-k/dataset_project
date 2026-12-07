#include "common.hpp"
using namespace std;
using namespace engine;

string engine::format_element(const Element &entry) {
    return "ELEM id=" + entry.id + " kind=" + entry.kind + " x=" + to_string(entry.x) +
           " y=" + to_string(entry.y) + " w=" + to_string(entry.w) + " h=" + to_string(entry.h) +
           " layer=" + to_string(entry.layer) + " style=" + entry.style + " label=" +
           entry.label + " area=" + to_string(area_of(entry));
}

static i64 median(const vector<i64> &areas) {
    size_t middle = areas.size() / 2;
    if (areas.size() % 2 == 1) return areas[middle];
    return (areas[middle - 1] + areas[middle]) / 2;
}

static i64 percentile(const vector<i64> &areas, i64 percent) {
    i64 index = (percent * static_cast<i64>(areas.size()) + 99) / 100 - 1;
    if (index < 0) index = 0;
    if (index >= static_cast<i64>(areas.size())) index = static_cast<i64>(areas.size()) - 1;
    return areas[static_cast<size_t>(index)];
}

vector<string> engine::compute_stats(const Registry &registry, const Grid &grid) {
    vector<Element> items = registry.all();
    vector<i64> areas;
    i64 total = 0;
    for (const Element &entry : items) {
        areas.push_back(area_of(entry));
        total += area_of(entry);
    }
    sort(areas.begin(), areas.end());
    vector<string> lines;
    lines.push_back("COUNT total=" + to_string(items.size()) + " capacity=" +
                    to_string(grid.cols * grid.rows));
    if (areas.empty()) lines.push_back("AREA total=0 mean=0 median=0 p90=0");
    else lines.push_back("AREA total=" + to_string(total) + " mean=" +
        to_string(total / static_cast<i64>(areas.size())) + " median=" + to_string(median(areas)) +
        " p90=" + to_string(percentile(areas, 90)));
    map<string, i64> kinds = registry.kind_counts();
    lines.push_back("KIND shape=" + to_string(kinds["shape"]) + " icon=" + to_string(kinds["icon"]) +
        " image=" + to_string(kinds["image"]) + " label=" + to_string(kinds["label"]));
    for (const auto &pair : registry.layer_counts())
        lines.push_back("LAYER layer=" + to_string(pair.first) + " count=" + to_string(pair.second));
    lines.push_back("GRID cols=" + to_string(grid.cols) + " rows=" + to_string(grid.rows) +
        " cell=" + to_string(grid.cell) + " gap=" + to_string(grid.gap));
    sort(items.begin(), items.end(), [](const Element &a, const Element &b) {
        i64 aa = area_of(a), ba = area_of(b);
        if (aa != ba) return aa > ba;
        return a.id < b.id;
    });
    size_t top = min<size_t>(5, items.size());
    for (size_t i = 0; i < top; ++i)
        lines.push_back("TOP rank=" + to_string(i + 1) + " id=" + items[i].id +
                        " area=" + to_string(area_of(items[i])));
    return lines;
}

string engine::format_rollback(i64 applied, i64 depth) {
    return "OK ROLLBACK applied=" + to_string(applied) + " depth=" + to_string(depth);
}

void engine::require_stat_fields(const Fields &fields) {
    if (!fields.empty()) throw EngineError{Status::BadArg};
}
