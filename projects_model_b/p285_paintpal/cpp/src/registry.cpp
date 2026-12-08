#include "common.hpp"

using namespace std;
using namespace engine;

i64 Registry::count() const {
    return static_cast<i64>(rows_.size());
}

bool Registry::contains(const string& ident) const {
    return rows_.find(ident) != rows_.end();
}

Stroke* Registry::find(const string& ident) {
    auto it = rows_.find(ident);
    return it == rows_.end() ? nullptr : &it->second;
}

const Stroke* Registry::find(const string& ident) const {
    auto it = rows_.find(ident);
    return it == rows_.end() ? nullptr : &it->second;
}

bool Registry::add(Stroke stroke) {
    if (rows_.find(stroke.ident) != rows_.end()) {
        return false;
    }
    stroke.sequence = next_sequence_;
    ++next_sequence_;
    rows_[stroke.ident] = stroke;
    return true;
}

bool Registry::replace(const Stroke& stroke) {
    auto it = rows_.find(stroke.ident);
    if (it == rows_.end()) {
        return false;
    }
    it->second = stroke;
    return true;
}

bool Registry::remove(const string& ident) {
    return rows_.erase(ident) > 0;
}

vector<Stroke> Registry::values() const {
    vector<Stroke> out;
    out.reserve(rows_.size());
    for (const auto& pair : rows_) {
        out.push_back(pair.second);
    }
    return out;
}

vector<Stroke> Registry::snapshot() const {
    vector<Stroke> out = values();
    sort(out.begin(), out.end(), [](const Stroke& left, const Stroke& right) {
        return left.sequence < right.sequence;
    });
    for (Stroke& row : out) {
        row = clone_stroke(row);
    }
    return out;
}

void Registry::restore(const vector<Stroke>& rows) {
    rows_.clear();
    i64 highest = -1;
    for (const Stroke& row : rows) {
        Stroke copy = clone_stroke(row);
        rows_[copy.ident] = copy;
        if (copy.sequence > highest) {
            highest = copy.sequence;
        }
    }
    next_sequence_ = highest + 1;
}

map<string, i64> Registry::count_by_brush() const {
    map<string, i64> totals;
    for (const string& brush : brushes()) {
        totals[brush] = 0;
    }
    for (const auto& pair : rows_) {
        totals[pair.second.brush] += 1;
    }
    return totals;
}
