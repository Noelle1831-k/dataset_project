#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::add(const Series& series) {
    if (items_.count(series.ident) != 0) throw ProtocolError(Status::Duplicate);
    items_[series.ident] = series;
    metrics_[series.metric] += 1;
}

Series& Registry::get(const string& ident) {
    auto found = items_.find(ident);
    if (found == items_.end()) throw ProtocolError(Status::NotFound);
    return found->second;
}

const Series& Registry::get(const string& ident) const {
    auto found = items_.find(ident);
    if (found == items_.end()) throw ProtocolError(Status::NotFound);
    return found->second;
}

Series Registry::remove(const string& ident) {
    Series series = get(ident);
    items_.erase(ident);
    i64 count = --metrics_[series.metric];
    if (count <= 0) metrics_.erase(series.metric);
    return series;
}

vector<Series> Registry::all() const {
    vector<string> keys;
    for (const auto& entry : items_) keys.push_back(entry.first);
    sort(keys.begin(), keys.end());
    vector<Series> rows;
    for (const string& key : keys) rows.push_back(items_.at(key));
    return rows;
}

i64 Registry::metric_count(const string& metric) const {
    auto found = metrics_.find(metric);
    return found == metrics_.end() ? 0 : found->second;
}

void Registry::retag(Series& series, const string& metric) {
    i64 count = --metrics_[series.metric];
    if (count <= 0) metrics_.erase(series.metric);
    series.metric = metric;
    metrics_[metric] += 1;
}

size_t Registry::size() const {
    return items_.size();
}

map<string, Series> Registry::snapshot() const {
    map<string, Series> copy;
    for (const auto& entry : items_) copy[entry.first] = entry.second;
    return copy;
}

void Registry::restore(const map<string, Series>& state) {
    items_.clear();
    metrics_.clear();
    for (const auto& entry : state) {
        items_[entry.first] = entry.second;
        metrics_[entry.second.metric] += 1;
    }
}
