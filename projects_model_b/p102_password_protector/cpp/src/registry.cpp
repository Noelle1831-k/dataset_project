#include "../src/common.hpp"

using namespace std;
using namespace engine;

Record* Registry::get_any(const string& ident) {
    auto found = rows_.find(ident);
    if (found == rows_.end()) {
        return nullptr;
    }
    return &found->second;
}

Record& Registry::get_active(const string& ident) {
    auto found = rows_.find(ident);
    if (found == rows_.end() || !found->second.active) {
        fail("NOT_FOUND");
    }
    return found->second;
}

bool Registry::has_active(const string& ident) const {
    auto found = rows_.find(ident);
    return found != rows_.end() && found->second.active;
}

void Registry::put(const Record& record) {
    rows_[record.ident] = record;
}

void Registry::erase(const string& ident) {
    rows_.erase(ident);
}

vector<Record> Registry::active_rows() const {
    vector<Record> rows;
    for (const auto& item : rows_) {
        if (item.second.active) {
            rows.push_back(item.second);
        }
    }
    sort(rows.begin(), rows.end(), [](const Record& left, const Record& right) {
        return left.ident < right.ident;
    });
    return rows;
}

i64 Registry::active_count() const {
    i64 count = 0;
    for (const auto& item : rows_) {
        if (item.second.active) {
            count += 1;
        }
    }
    return count;
}

i64 Registry::service_count() const {
    set<string> names;
    for (const auto& item : rows_) {
        if (item.second.active) {
            names.insert(item.second.service);
        }
    }
    return static_cast<i64>(names.size());
}
