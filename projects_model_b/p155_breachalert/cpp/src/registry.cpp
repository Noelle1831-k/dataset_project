#include "common.hpp"

namespace engine {

const Finding *Registry::get(const std::string &ident) const {
    auto it = items_.find(ident);
    return it == items_.end() ? nullptr : &it->second;
}

Finding *Registry::get(const std::string &ident) {
    auto it = items_.find(ident);
    return it == items_.end() ? nullptr : &it->second;
}

bool Registry::add(Finding finding) {
    if (items_.find(finding.ident) != items_.end()) {
        return false;
    }
    finding.seq = next_seq_;
    next_seq_ += 1;
    if (finding.alert == 1) {
        alert_count_ += 1;
    }
    items_[finding.ident] = finding;
    return true;
}

void Registry::replace(const Finding &finding, i64 old_alert) {
    items_[finding.ident] = finding;
    alert_count_ += finding.alert - old_alert;
    if (alert_count_ < 0) {
        alert_count_ = 0;
    }
}

bool Registry::remove(const std::string &ident) {
    auto it = items_.find(ident);
    if (it == items_.end()) {
        return false;
    }
    if (it->second.alert == 1) {
        alert_count_ -= 1;
    }
    items_.erase(it);
    return true;
}

std::vector<Finding> Registry::sorted_items() const {
    std::vector<Finding> rows;
    rows.reserve(items_.size());
    for (const auto &entry : items_) {
        rows.push_back(entry.second);
    }
    std::sort(rows.begin(), rows.end(), [](const Finding &left, const Finding &right) {
        return left.ident < right.ident;
    });
    return rows;
}

std::map<std::string, i64> Registry::status_counts() const {
    std::map<std::string, i64> counts;
    for (const auto &status : STATUSES) {
        counts[status] = 0;
    }
    for (const auto &entry : items_) {
        counts[entry.second.status] += 1;
    }
    return counts;
}

RegistryState Registry::snapshot() const {
    RegistryState state;
    state.next_seq = next_seq_;
    state.alert_count = alert_count_;
    state.items = items_;
    return state;
}

void Registry::restore(const RegistryState &state) {
    next_seq_ = state.next_seq;
    alert_count_ = state.alert_count;
    items_ = state.items;
}

std::vector<i64> Registry::all_scores() const {
    std::vector<i64> scores;
    scores.reserve(items_.size());
    for (const auto &entry : items_) {
        scores.push_back(entry.second.score);
    }
    return scores;
}

std::size_t Registry::size() const {
    return items_.size();
}

i64 Registry::alert_count() const {
    return alert_count_;
}

}  // namespace engine
