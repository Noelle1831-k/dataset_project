#include "app.hpp"

using namespace std;

Totals computeTotals(const Canvas &canvas) {
    Totals summary;
    summary.count = 0;
    summary.areaTotal = 0;
    summary.areaMax = 0;
    summary.links = canvas.linkCount;
    map<string, Element>::const_iterator it = canvas.elements.begin();
    while (it != canvas.elements.end()) {
        int area = areaOf(it->second);
        summary.count += 1;
        summary.areaTotal += area;
        if (area > summary.areaMax) {
            summary.areaMax = area;
        }
        ++it;
    }
    return summary;
}

int floorMean(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

map<string, int> kindCounts(const Canvas &canvas) {
    map<string, int> buckets;
    buckets["SHAPE"] = 0;
    buckets["IMAGE"] = 0;
    buckets["ICON"] = 0;
    buckets["NOTE"] = 0;
    map<string, Element>::const_iterator it = canvas.elements.begin();
    while (it != canvas.elements.end()) {
        buckets[it->second.kind] += 1;
        ++it;
    }
    return buckets;
}

vector<string> statsLines(const Canvas &canvas) {
    vector<string> lines;
    Totals summary = computeTotals(canvas);
    int mean = floorMean(summary.areaTotal, summary.count);
    map<string, int> buckets = kindCounts(canvas);
    char buffer[128];
    lines.push_back("OK STATS");
    snprintf(buffer, sizeof(buffer), "count %d", summary.count);
    lines.push_back(string(buffer));
    snprintf(buffer, sizeof(buffer), "area_total %d", summary.areaTotal);
    lines.push_back(string(buffer));
    snprintf(buffer, sizeof(buffer), "area_mean %d", mean);
    lines.push_back(string(buffer));
    snprintf(buffer, sizeof(buffer), "area_max %d", summary.areaMax);
    lines.push_back(string(buffer));
    snprintf(buffer, sizeof(buffer), "links %d", summary.links);
    lines.push_back(string(buffer));
    snprintf(buffer, sizeof(buffer), "kinds %d %d %d %d", buckets["SHAPE"], buckets["IMAGE"],
             buckets["ICON"], buckets["NOTE"]);
    lines.push_back(string(buffer));
    return lines;
}

vector<string> exportLines(const Canvas &canvas) {
    vector<string> lines;
    if (!canvasReady(canvas)) {
        lines.push_back("ERR NO_CANVAS");
        return lines;
    }
    vector<string> ids;
    map<string, Element>::const_iterator it = canvas.elements.begin();
    while (it != canvas.elements.end()) {
        ids.push_back(it->first);
        ++it;
    }
    sort(ids.begin(), ids.end(), [&canvas](const string &left, const string &right) {
        int ll = canvas.elements.find(left)->second.layer;
        int rl = canvas.elements.find(right)->second.layer;
        if (ll != rl) {
            return ll < rl;
        }
        return left < right;
    });
    char buffer[160];
    snprintf(buffer, sizeof(buffer), "OK EXPORT %d %d %d %d", canvas.width, canvas.height,
             static_cast<int>(ids.size()), canvas.linkCount);
    lines.push_back(string(buffer));
    size_t index = 0;
    while (index < ids.size()) {
        const Element &elem = canvas.elements.find(ids[index])->second;
        snprintf(buffer, sizeof(buffer), "%d %s %s %d %d %d %d %d", elem.layer,
                 elem.id.c_str(), elem.kind.c_str(), elem.x, elem.y, elem.w, elem.h,
                 elem.style);
        lines.push_back(string(buffer));
        index += 1;
    }
    return lines;
}
