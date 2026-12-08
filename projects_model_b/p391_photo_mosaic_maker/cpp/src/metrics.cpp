#include "common.hpp"

using namespace std;

namespace engine {

namespace {

i64 percentile(const vector<i64>& values, int pct) {
    const size_t n = values.size();
    if (n == 0) {
        return 0;
    }
    return values[static_cast<size_t>((static_cast<i64>(n - 1) * pct) / 100)];
}

i64 median(const vector<i64>& values) {
    const size_t n = values.size();
    if (n == 0) {
        return 0;
    }
    if (n % 2 == 1) {
        return values[n / 2];
    }
    return (values[n / 2 - 1] + values[n / 2]) / 2;
}

}  // namespace

Report computeReport(const Registry& registry, const Mosaic& mosaic) {
    vector<i64> deltas;
    i64 fitTotal = 0;
    for (int index = 0; index < mosaic.count(); index += 1) {
        const string& tid = mosaic.cells[static_cast<size_t>(index)];
        if (tid.empty()) {
            continue;
        }
        const Tile* tile = registry.tile(tid);
        if (tile == nullptr) {
            continue;
        }
        const array<int, 3> target = cellTarget(mosaic.cols, mosaic.rows, index);
        deltas.push_back(deltaRgb(target, tile->rgb()));
        fitTotal += fitBp(mosaic.mode, target, tile->rgb());
    }
    sort(deltas.begin(), deltas.end());
    Report report;
    report.mid = mosaic.mid;
    report.cells = mosaic.count();
    report.filled = static_cast<i64>(deltas.size());
    report.mode = mosaic.mode;
    report.coverage = report.filled * 10000 / report.cells;
    if (report.filled > 0) {
        i64 total = 0;
        for (size_t i = 0; i < deltas.size(); i += 1) {
            total += deltas[i];
        }
        report.mean = total / report.filled;
        const i64 avgFit = fitTotal / report.filled;
        report.score = avgFit * report.coverage / 10000;
    }
    report.p50 = median(deltas);
    report.p90 = percentile(deltas, 90);
    return report;
}

string formatReport(const Report& report) {
    ostringstream out;
    out << "REPORT mid=" << report.mid << " cells=" << report.cells
        << " filled=" << report.filled << " coverage_bp=" << report.coverage
        << " mode=" << modeName(report.mode)
        << " mean_delta=" << report.mean << " p50_delta=" << report.p50
        << " p90_delta=" << report.p90 << " score=" << report.score;
    return out.str();
}

vector<string> formatFilter(const vector<Hit>& hits, i64 totalTiles) {
    vector<string> lines;
    ostringstream head;
    head << "OK FILTER count=" << hits.size() << " tiles=" << totalTiles;
    lines.push_back(head.str());
    for (size_t i = 0; i < hits.size(); i += 1) {
        ostringstream line;
        line << "TILE tid=" << hits[i].tid << " dist=" << hits[i].dist
             << " stock=" << hits[i].stock;
        lines.push_back(line.str());
    }
    return lines;
}

}  // namespace engine
