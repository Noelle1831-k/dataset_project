#include "common.hpp"
#include <algorithm>
using namespace std;
using namespace engine;

vector<ImageRecord> engine::filterRecords(const vector<ImageRecord> &records,
                                           const string &fmt, i64 min_w, i64 min_h) {
    vector<ImageRecord> rows;
    for (const ImageRecord &record : records) {
        pair<i64, i64> size = record.effectiveSize();
        if (fmt != "ANY" && record.fmt != fmt) {
            continue;
        }
        if (size.first < min_w || size.second < min_h) {
            continue;
        }
        rows.push_back(record);
    }
    sort(rows.begin(), rows.end(), [](const ImageRecord &left, const ImageRecord &right) {
        i64 left_area = left.area();
        i64 right_area = right.area();
        if (left_area != right_area) {
            return left_area > right_area;
        }
        return left.ident < right.ident;
    });
    return rows;
}

vector<ImageRecord> engine::leaderboard(const vector<ImageRecord> &records, i64 limit) {
    vector<ImageRecord> rows = filterRecords(records, "ANY", 0, 0);
    if (limit < static_cast<i64>(rows.size())) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}
