#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

size_t Registry::count() const {
    return items_.size();
}

Condition *Registry::find(const string &id) {
    auto it = items_.find(id);
    return it == items_.end() ? nullptr : &it->second;
}

const Condition *Registry::find(const string &id) const {
    auto it = items_.find(id);
    return it == items_.end() ? nullptr : &it->second;
}

bool Registry::contains(const string &id) const {
    return items_.find(id) != items_.end();
}

bool Registry::insert(const Condition &condition) {
    auto result = items_.emplace(condition.id, condition);
    return result.second;
}

bool Registry::replace(const Condition &condition) {
    items_[condition.id] = condition;
    return true;
}

bool Registry::remove(const string &id) {
    return items_.erase(id) > 0;
}

vector<const Condition *> Registry::all_records() const {
    vector<const Condition *> records;
    records.reserve(items_.size());
    for (const auto &entry : items_) {
        records.push_back(&entry.second);
    }
    sort(records.begin(), records.end(), [](const Condition *left, const Condition *right) {
        return left->id < right->id;
    });
    return records;
}

Totals Registry::totals() const {
    Totals result;
    for (const auto &entry : items_) {
        const Condition &record = entry.second;
        result.count += 1;
        result.logs += static_cast<i64>(record.symptoms.size());
        result.minutes += symptom_minutes_sum(record);
        result.severity_sum += record.severity;
        const string band = band_for(record.severity);
        if (band == "HIGH") {
            result.high += 1;
        } else if (band == "MODERATE") {
            result.moderate += 1;
        } else if (band == "LOW") {
            result.low += 1;
        }
    }
    return result;
}
