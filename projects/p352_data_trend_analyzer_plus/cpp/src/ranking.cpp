#include "app.hpp"

using namespace std;

static bool row_before(const RankRow &left, const RankRow &right) {
    if (left.slope != right.slope) {
        return left.slope > right.slope;
    }
    return left.id < right.id;
}

vector<RankRow> rank_series(const Store &store, int limit) {
    vector<RankRow> rows;
    vector<const Series *> series_rows = list_series(store);
    for (size_t index = 0; index < series_rows.size(); index += 1) {
        Trend trend;
        if (!compute_trend(*series_rows[index], trend)) {
            continue;
        }
        RankRow row;
        row.id = series_rows[index]->id;
        row.slope = trend.slope;
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), row_before);
    if (limit >= 0 && static_cast<int>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}
