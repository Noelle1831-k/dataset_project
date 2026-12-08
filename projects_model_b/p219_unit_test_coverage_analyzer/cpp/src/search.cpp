#include "common.hpp"

using namespace std;
using namespace engine;

vector<CoverageUnit> engine::srch_filter(const vector<CoverageUnit> &units,
                                         const FilterSpec &spec) {
    vector<CoverageUnit> result;
    for (const CoverageUnit &unit : units) {
        if (unit.bps < spec.low || unit.bps > spec.high) {
            continue;
        }
        if (spec.band.has_value() && dom_band_text(unit.band) != spec.band.value()) {
            continue;
        }
        result.push_back(unit);
    }
    sort(result.begin(), result.end(), [](const CoverageUnit &left, const CoverageUnit &right) {
        return left.id < right.id;
    });
    return result;
}

pair<i64, string> engine::srch_rank_key(const CoverageUnit &unit) {
    return {-unit.bps, unit.id};
}

vector<CoverageUnit> engine::srch_top_k(const vector<CoverageUnit> &units, i64 count) {
    vector<CoverageUnit> ordered = units;
    sort(ordered.begin(), ordered.end(), [](const CoverageUnit &left, const CoverageUnit &right) {
        if (left.bps != right.bps) {
            return left.bps > right.bps;
        }
        return left.id < right.id;
    });
    const size_t take = min(ordered.size(), static_cast<size_t>(count));
    ordered.resize(take);
    return ordered;
}
