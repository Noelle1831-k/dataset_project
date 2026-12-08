#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::met_median(const vector<i64> &values) {
    const size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    const i64 left = values[(count - 1) / 2];
    const i64 right = values[count / 2];
    return (left + right) / 2;
}

i64 engine::met_percentile(const vector<i64> &values, i64 percent) {
    if (values.empty()) {
        return 0;
    }
    const i64 raw = (static_cast<i64>(values.size()) * percent + 99) / 100 - 1;
    const size_t index = static_cast<size_t>(max<i64>(0, min<i64>(raw, static_cast<i64>(values.size()) - 1)));
    return values[index];
}

optional<ReportData> engine::met_summarize(const vector<CoverageUnit> &units) {
    if (units.empty()) {
        return nullopt;
    }
    vector<i64> values;
    values.reserve(units.size());
    ReportData data;
    data.count = units.size();
    const CoverageUnit *best = nullptr;
    const CoverageUnit *worst = nullptr;
    for (const CoverageUnit &unit : units) {
        values.push_back(unit.bps);
        data.total += unit.total;
        data.covered += unit.covered;
        if (unit.band == Band::Gap) {
            ++data.gaps;
        }
        if (best == nullptr || unit.bps > best->bps ||
            (unit.bps == best->bps && unit.id < best->id)) {
            best = &unit;
        }
        if (worst == nullptr || unit.bps < worst->bps ||
            (unit.bps == worst->bps && unit.id < worst->id)) {
            worst = &unit;
        }
    }
    sort(values.begin(), values.end());
    i64 sum = 0;
    for (i64 value : values) {
        sum += value;
    }
    data.overall = dom_coverage_bps(data.total, data.covered);
    data.mean = sum / static_cast<i64>(values.size());
    data.median = met_median(values);
    data.p90 = met_percentile(values, 90);
    data.best = *best;
    data.worst = *worst;
    return data;
}

vector<string> engine::met_report(const vector<CoverageUnit> &units) {
    const auto data = met_summarize(units);
    if (!data.has_value()) {
        return {"REPORT count=0 gaps=0", "EMPTY"};
    }
    const ReportData &item = data.value();
    return {
        "REPORT count=" + to_string(item.count) + " gaps=" + to_string(item.gaps),
        "TOTAL lines=" + to_string(item.total) + " covered=" + to_string(item.covered) +
            " bps=" + to_string(item.overall),
        "MEAN bps=" + to_string(item.mean) + " MEDIAN bps=" + to_string(item.median) +
            " P90 bps=" + to_string(item.p90),
        "BEST id=" + item.best.id + " bps=" + to_string(item.best.bps),
        "WORST id=" + item.worst.id + " bps=" + to_string(item.worst.bps),
    };
}
