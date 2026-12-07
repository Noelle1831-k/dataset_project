#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

vector<Record> filterRecords(const vector<Record> &records,
                             const string &category, i64 minimum,
                             i64 maximum) {
    vector<Record> rows;
    for (const Record &record : records) {
        if (category != "*" && record.category != category) continue;
        if (record.size < minimum || record.size > maximum) continue;
        rows.push_back(record);
    }
    sort(rows.begin(), rows.end(), compareRecords);
    return rows;
}

vector<Record> leaderboard(const vector<Record> &records, i64 limit) {
    vector<Record> ordered = records;
    sort(ordered.begin(), ordered.end(), compareRecords);
    if (limit < static_cast<i64>(ordered.size())) {
        ordered.resize(static_cast<size_t>(limit));
    }
    return ordered;
}
}  // namespace engine
