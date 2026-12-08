#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine() = default;

Registry &OperationEngine::registry() { return registry_; }

const Registry &OperationEngine::registry() const { return registry_; }

string OperationEngine::registerSeries(const string &ident, const string &label) {
    if (!validName(ident)) { return "ERR ID"; }
    if (!validLabel(label)) { return "ERR LABEL"; }
    if (registry_.get(ident) != nullptr) { return "ERR DUP"; }
    registry_.create(makeSeries(ident, label));
    journal_.record("REGISTER", ident, 0, 0, label);
    return "OK REGISTER id=" + ident;
}

string OperationEngine::append(const string &ident, i64 period, i64 value) {
    Series *series = registry_.get(ident);
    if (series == nullptr) { return "ERR NOTFOUND"; }
    if (!canAppend(*series, period)) { return "ERR ORDER"; }
    appendPoint(*series, period, value);
    journal_.record("APPEND", ident, period, value, "");
    return "OK APPEND id=" + ident + " period=" + to_string(period)
        + " value=" + to_string(value) + " count="
        + to_string(series->points.size());
}

string OperationEngine::remove(const string &ident, bool has_period, i64 period) {
    Series *series = registry_.get(ident);
    if (series == nullptr) { return "ERR NOTFOUND"; }
    if (!has_period) {
        registry_.remove(ident);
        journal_.record("REMOVE_SERIES", ident, 0, 0, "");
        return "OK REMOVE id=" + ident + " scope=series";
    }
    if (!removePoint(*series, period)) { return "ERR NOTFOUND"; }
    journal_.record("REMOVE_POINT", ident, period, 0, "");
    return "OK REMOVE id=" + ident + " period=" + to_string(period)
        + " remaining=" + to_string(series->points.size());
}

string OperationEngine::trend(const string &ident, i64 window) {
    Series *series = registry_.get(ident);
    if (series == nullptr) { return "ERR NOTFOUND"; }
    vector<pair<i64, i64>> selected = windowPoints(*series, window);
    if (selected.size() < 2) { return "ERR EMPTY"; }
    const pair<i64, i64> &first = selected.front();
    const pair<i64, i64> &last = selected.back();
    i64 delta = last.second - first.second;
    i64 span = last.first - first.first;
    if (span <= 0) { return "ERR RANGE"; }
    i64 magnitude = (delta < 0 ? -delta : delta) * 10000 / span;
    i64 slope = delta >= 0 ? magnitude : -magnitude;
    string direction = delta > 0 ? "up" : (delta < 0 ? "down" : "flat");
    return "OK TREND id=" + ident + " n=" + to_string(selected.size())
        + " first=" + to_string(first.first) + ":" + to_string(first.second)
        + " last=" + to_string(last.first) + ":" + to_string(last.second)
        + " delta=" + to_string(delta) + " span=" + to_string(span)
        + " slope_bp=" + to_string(slope) + " direction=" + direction;
}

string OperationEngine::rollback(i64 steps) {
    i64 actual = journal_.trim(steps);
    registry_.clear();
    journal_.replay(registry_);
    return "OK ROLLBACK steps=" + to_string(actual) + " remaining="
        + to_string(journal_.depth()) + " series=" + to_string(registry_.count());
}
