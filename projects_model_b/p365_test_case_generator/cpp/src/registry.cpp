#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::add(const Suite &suite) { rows_[suite.sid] = suite; }

bool Registry::has(const string &sid) const { return rows_.count(sid) != 0; }

const Suite *Registry::find(const string &sid) const {
    auto it = rows_.find(sid);
    return it == rows_.end() ? nullptr : &it->second;
}

Suite *Registry::find_mutable(const string &sid) {
    auto it = rows_.find(sid);
    return it == rows_.end() ? nullptr : &it->second;
}

bool Registry::remove(const string &sid) { return rows_.erase(sid) != 0; }

vector<Suite> Registry::all_rows() const {
    vector<Suite> result;
    result.reserve(rows_.size());
    for (const auto &entry : rows_) result.push_back(entry.second);
    return result;
}

size_t Registry::count() const { return rows_.size(); }

i64 Registry::total_cases() const {
    i64 total = 0;
    for (const auto &entry : rows_) total += entry.second.cases;
    return total;
}

vector<Suite> Registry::snapshot() const { return dom_clone(all_rows()); }

void Registry::restore(const vector<Suite> &rows) {
    rows_.clear();
    for (const Suite &row : rows) rows_[row.sid] = row;
}
