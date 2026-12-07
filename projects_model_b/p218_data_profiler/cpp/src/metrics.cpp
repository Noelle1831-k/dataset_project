#include "common.hpp"

using namespace std;
using namespace engine;

static i64 truncRatio(i64 numerator, i64 denominator) {
    if (denominator == 0) {
        return 0;
    }
    i64 magnitude = llabs(numerator) / denominator;
    return numerator < 0 ? -magnitude : magnitude;
}

Stats engine::summarize(const Dataset &dataset, i64 band) {
    vector<i64> values = presentValues(dataset);
    Stats stats;
    stats.count = static_cast<i64>(dataset.values.size());
    stats.present = static_cast<i64>(values.size());
    stats.missing = stats.count - stats.present;
    stats.missingBp = stats.count == 0 ? 0 : (stats.missing * 10000) / stats.count;
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    stats.meanX100 = truncRatio(total * 100, stats.present);
    sort(values.begin(), values.end());
    if (!values.empty()) {
        stats.minimum = values.front();
        stats.maximum = values.back();
        if (stats.present % 2 == 1) {
            stats.medianX100 = values[static_cast<size_t>(stats.present / 2)] * 100;
        } else {
            i64 left = values[static_cast<size_t>(stats.present / 2 - 1)];
            i64 right = values[static_cast<size_t>(stats.present / 2)];
            stats.medianX100 = (left + right) * 50;
        }
    }
    stats.range = stats.maximum - stats.minimum;
    for (i64 value : values) {
        if (llabs(value * 100 - stats.meanX100) > band * 100) {
            stats.outliers += 1;
        }
    }
    return stats;
}

i64 engine::metricValue(const Stats &stats, const string &metric) {
    if (metric == "mean") {
        return stats.meanX100;
    }
    if (metric == "median") {
        return stats.medianX100;
    }
    if (metric == "missing") {
        return stats.missingBp;
    }
    if (metric == "range") {
        return stats.range;
    }
    if (metric == "outliers") {
        return stats.outliers;
    }
    throw ProtocolError("BAD_ARG");
}

string engine::formatProfile(const Dataset &dataset, i64 band) {
    Stats stats = summarize(dataset, band);
    return "OK PROFILE id=" + dataset.ident + " count=" + to_string(stats.count)
        + " present=" + to_string(stats.present) + " missing=" + to_string(stats.missing)
        + " missing_bp=" + to_string(stats.missingBp) + " mean_x100=" + to_string(stats.meanX100)
        + " median_x100=" + to_string(stats.medianX100) + " min=" + to_string(stats.minimum)
        + " max=" + to_string(stats.maximum) + " range=" + to_string(stats.range)
        + " outliers=" + to_string(stats.outliers);
}
