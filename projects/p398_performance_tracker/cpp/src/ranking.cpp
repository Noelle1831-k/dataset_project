#include "app.hpp"

using namespace std;

vector<RankRow> buildRanking(const Store &store, int metric) {
    vector<RankRow> rows;
    for (const Athlete &athlete : allAthletes(store)) {
        RankRow row;
        row.value = metricValue(athlete, metric);
        row.athlete = athlete;
        rows.push_back(row);
    }
    sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.value != right.value) {
            return left.value > right.value;
        }
        return left.athlete.id < right.athlete.id;
    });
    return rows;
}

vector<RankRow> topRanking(const Store &store, int limit, int metric) {
    vector<RankRow> rows = buildRanking(store, metric);
    if (static_cast<int>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}

int rankOf(const Store &store, int athleteId, int metric) {
    vector<RankRow> rows = buildRanking(store, metric);
    int position = 0;
    for (const RankRow &row : rows) {
        position += 1;
        if (row.athlete.id == athleteId) {
            return position;
        }
    }
    return 0;
}
