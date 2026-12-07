#include "common.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

namespace engine {

namespace {

vector<Car> eligible(const vector<Car> &cars) {
    vector<Car> kept;
    for (const Car &car : cars) {
        if (car.moves > 0) {
            kept.push_back(car);
        }
    }
    return kept;
}

}  // namespace

vector<string> leaderboard(Engine &engine, const Fields &fields) {
    rejectUnknown(fields, {"k", "sort"});
    i64 top_k = decodeIntOr(fields, "k", 1, 50, 10);
    string sort_key = decodeChoice(fields, "sort", {"score", "time", "dist"}, "score");
    if (!engine.registry.hasSession()) {
        throw Fault("STATE");
    }
    vector<Car> pool = eligible(engine.registry.movedCars());
    if (pool.empty()) {
        throw Fault("EMPTY");
    }
    const Session &session = engine.registry.session();
    vector<Car> rows = pool;
    if (sort_key == "time") {
        sort(rows.begin(), rows.end(), [](const Car &left, const Car &right) {
            if (left.ticks != right.ticks) {
                return left.ticks < right.ticks;
            }
            if (left.dist != right.dist) {
                return left.dist > right.dist;
            }
            return left.cid < right.cid;
        });
    } else if (sort_key == "dist") {
        sort(rows.begin(), rows.end(), [&session](const Car &left, const Car &right) {
            if (left.dist != right.dist) {
                return left.dist > right.dist;
            }
            i64 left_score = scoreOf(left, session);
            i64 right_score = scoreOf(right, session);
            if (left_score != right_score) {
                return left_score > right_score;
            }
            return left.cid < right.cid;
        });
    } else {
        sort(rows.begin(), rows.end(), [&session](const Car &left, const Car &right) {
            i64 left_score = scoreOf(left, session);
            i64 right_score = scoreOf(right, session);
            if (left_score != right_score) {
                return left_score > right_score;
            }
            if (left.ticks != right.ticks) {
                return left.ticks < right.ticks;
            }
            return left.cid < right.cid;
        });
    }
    i64 shown_count = top_k < static_cast<i64>(rows.size())
                          ? top_k
                          : static_cast<i64>(rows.size());
    vector<Car> shown(rows.begin(), rows.begin() + shown_count);
    vector<i64> scores;
    for (const Car &car : pool) {
        scores.push_back(scoreOf(car, session));
    }
    vector<string> lines;
    lines.push_back("OK LEADERBOARD count=" + to_string(pool.size()) + " shown=" +
                    to_string(shown.size()) + " median=" +
                    to_string(medianInt(scores)) + " p90=" +
                    to_string(percentileInt(scores, 90)) + " sort=" + sort_key);
    for (size_t i = 0; i < shown.size(); i += 1) {
        lines.push_back(rowLine(static_cast<i64>(i) + 1, shown[i],
                                scoreOf(shown[i], session)));
    }
    return lines;
}

}  // namespace engine
