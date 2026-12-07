#include "common.hpp"
using namespace std;
using namespace engine;

Series engine::make_series(const string& ident, const string& metric, i64 baseline, i64 threshold, const string& mode) {
    if (ident.empty() || metric.empty() || threshold < 1) throw ProtocolError(Status::BadArg);
    Series series;
    series.ident = ident;
    series.metric = metric;
    series.baseline = baseline;
    series.threshold = threshold;
    series.mode = mode;
    return series;
}

string engine::parse_mode(const string& token) {
    string mode = token;
    for (char& ch : mode) ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    if (mode != "BOTH" && mode != "HIGH" && mode != "LOW") throw ProtocolError(Status::BadArg);
    return mode;
}

i64 engine::deviation(i64 value, i64 baseline, const string& mode) {
    i64 delta = value - baseline;
    if (mode == "HIGH") return max<i64>(0, delta);
    if (mode == "LOW") return max<i64>(0, -delta);
    return delta < 0 ? -delta : delta;
}

i64 engine::score_bps(i64 value, i64 baseline, i64 threshold, const string& mode) {
    i64 raw = deviation(value, baseline, mode) * 10000LL;
    i64 score = raw / threshold;
    return min<i64>(10000LL, score);
}

string engine::status_of(i64 score) {
    return score >= 10000LL ? "ALERT" : "NORMAL";
}

i64 engine::absorb_sample(Series& series, i64 value) {
    series.values.push_back(value);
    series.total += value;
    series.latest = value;
    if (series.values.size() == 1) {
        series.low = value;
        series.high = value;
    } else {
        series.low = min(series.low, value);
        series.high = max(series.high, value);
    }
    series.score = score_bps(value, series.baseline, series.threshold, series.mode);
    if (series.score >= 10000LL) ++series.alerts;
    return series.score;
}
