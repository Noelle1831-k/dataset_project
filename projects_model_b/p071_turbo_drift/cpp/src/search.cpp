#include "common.hpp"
using namespace std;
using namespace engine;

vector<RankRow> engine::filter_cars(const vector<Car> &cars, i64 min_score,
                                    const string *car_id) {
    vector<RankRow> rows;
    for (const Car &car : cars) {
        if (car_id != nullptr && car.car_id != *car_id) continue;
        if (car.best < min_score) continue;
        rows.push_back(RankRow{0, car.car_id, car.best, car.total, car.runs});
    }
    return rows;
}

vector<RankRow> engine::leaderboard(const vector<Car> &cars, i64 limit,
                                    i64 min_score, const string *car_id) {
    vector<RankRow> rows = filter_cars(cars, min_score, car_id);
    sort(rows.begin(), rows.end(), [](const RankRow &left, const RankRow &right) {
        if (left.best != right.best) return left.best > right.best;
        if (left.total != right.total) return left.total > right.total;
        return left.car < right.car;
    });
    if (static_cast<i64>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    for (size_t i = 0; i < rows.size(); ++i) rows[i].rank = static_cast<i64>(i) + 1;
    return rows;
}
