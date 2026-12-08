#include "common.hpp"
using namespace std;
using namespace engine;

vector<Record> engine::search_filter(const Repository& repository,
                                     const string& category,
                                     bool has_source, const string& source) {
    vector<Record> records;
    for (const Record& record : repository.list()) {
        if (record.category == category &&
            (!has_source || record.from == source)) {
            records.push_back(record);
        }
    }
    sort(records.begin(), records.end(), [](const Record& left, const Record& right) {
        return left.id < right.id;
    });
    return records;
}

vector<Record> engine::search_leaderboard(const Repository& repository,
                                          const string& category, int k) {
    vector<Record> records;
    for (const Record& record : repository.list()) {
        if (record.category == category) {
            records.push_back(record);
        }
    }
    sort(records.begin(), records.end(), [](const Record& left, const Record& right) {
        if (left.uses != right.uses) {
            return left.uses > right.uses;
        }
        return left.id < right.id;
    });
    if (k >= 0 && static_cast<size_t>(k) < records.size()) {
        records.resize(static_cast<size_t>(k));
    }
    return records;
}

size_t engine::search_category_total(const Repository& repository,
                                     const string& category) {
    size_t total = 0;
    for (const Record& record : repository.list()) {
        if (record.category == category) {
            ++total;
        }
    }
    return total;
}
