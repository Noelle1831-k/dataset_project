#include "common.hpp"

using namespace std;
using namespace engine;

static i64 meanFloor(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

static i64 lowerMedian(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    return values[(values.size() - 1) / 2];
}

static i64 percentile90(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t index = (9 * values.size() + 9) / 10 - 1;
    return values[index];
}

Summary engine::metEvaluate(const vector<const Car *> &cars) {
    vector<i64> scores;
    vector<i64> distances;
    for (const Car *car : cars) {
        scores.push_back(car->score);
        distances.push_back(car->dist);
    }
    Summary summary;
    summary.count = static_cast<i64>(cars.size());
    summary.meanScore = meanFloor(scores);
    summary.medianScore = lowerMedian(scores);
    summary.p90Score = percentile90(scores);
    summary.meanDistance = meanFloor(distances);
    return summary;
}

string engine::metCarLine(const Car &car) {
    ostringstream out;
    out << "CAR id=" << car.cid << " team=" << car.team << " speed=" << car.speed
        << " grip=" << car.grip << " boost=" << car.boost << " mode=" << domModeName(car.mode)
        << " aggression=" << car.aggression << " dist=" << car.dist << " lap=" << car.lap
        << " energy=" << car.energy << " score=" << car.score << " status="
        << (car.status == CarStatus::Finished ? "FINISHED" : "ACTIVE")
        << " pos=" << car.finishPos;
    return out.str();
}

string engine::metRankLine(i64 rank, const Car &car) {
    ostringstream out;
    out << "RANK n=" << rank << " id=" << car.cid << " team=" << car.team
        << " score=" << car.score << " dist=" << car.dist << " lap=" << car.lap
        << " energy=" << car.energy << " status="
        << (car.status == CarStatus::Finished ? "FINISHED" : "ACTIVE")
        << " pos=" << car.finishPos;
    return out.str();
}

string engine::metMetricLine(const Summary &summary) {
    ostringstream out;
    out << "METRIC count=" << summary.count << " mean_score=" << summary.meanScore
        << " median_score=" << summary.medianScore << " p90_score=" << summary.p90Score
        << " mean_distance=" << summary.meanDistance;
    return out.str();
}
