#include "common.hpp"

namespace engine {

bool Registry::insert(const Operative &operative) {
    if (rows_.find(operative.oid) != rows_.end()) {
        return false;
    }
    rows_[operative.oid] = operative;
    order_.push_back(operative.oid);
    return true;
}

bool Registry::has(const std::string &oid) const {
    return rows_.find(oid) != rows_.end();
}

Operative *Registry::find(const std::string &oid) {
    auto it = rows_.find(oid);
    if (it == rows_.end()) {
        return nullptr;
    }
    return &it->second;
}

size_t Registry::count() const {
    return order_.size();
}

const std::vector<std::string> &Registry::ids() const {
    return order_;
}

std::vector<Operative *> Registry::rows() {
    std::vector<Operative *> result;
    result.reserve(order_.size());
    for (const std::string &oid : order_) {
        auto it = rows_.find(oid);
        if (it != rows_.end()) {
            result.push_back(&it->second);
        }
    }
    return result;
}

void Registry::statusCounts(i64 &ready, i64 &deployed, i64 &kia) const {
    ready = 0;
    deployed = 0;
    kia = 0;
    for (const std::string &oid : order_) {
        const auto it = rows_.find(oid);
        if (it == rows_.end()) {
            continue;
        }
        if (it->second.status == STATUS_READY) {
            ready += 1;
        } else if (it->second.status == STATUS_DEPLOYED) {
            deployed += 1;
        } else {
            kia += 1;
        }
    }
}

void Registry::totals(i64 &shots, i64 &hits, i64 &score) const {
    shots = 0;
    hits = 0;
    score = 0;
    for (const std::string &oid : order_) {
        const auto it = rows_.find(oid);
        if (it == rows_.end()) {
            continue;
        }
        shots += it->second.shots;
        hits += it->second.hits;
        score += it->second.score;
    }
}

Operative *Registry::bestByScore() {
    Operative *best = nullptr;
    for (const std::string &oid : order_) {
        auto it = rows_.find(oid);
        if (it == rows_.end()) {
            continue;
        }
        Operative *row = &it->second;
        if (best == nullptr) {
            best = row;
        } else if (row->score > best->score) {
            best = row;
        } else if (row->score == best->score && row->oid < best->oid) {
            best = row;
        }
    }
    return best;
}

}  // namespace engine
