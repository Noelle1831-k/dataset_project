#include "app.hpp"

Point *find_point(std::vector<Point> &points, long long timestamp, int *index) {
    for (std::size_t i = 0; i < points.size(); i += 1) {
        if (points[i].ts == timestamp) {
            *index = static_cast<int>(i);
            return &points[i];
        }
    }
    *index = -1;
    return nullptr;
}

bool insert_point(std::vector<Point> &points, Point point) {
    std::size_t pos = 0;
    while (pos < points.size() && points[pos].ts < point.ts) {
        pos += 1;
    }
    if (pos < points.size() && points[pos].ts == point.ts) {
        points[pos].value = point.value;
        return false;
    }
    points.insert(points.begin() + static_cast<long>(pos), point);
    return true;
}

Anomaly *find_anomaly(State &state, const std::string &aid) {
    for (std::size_t i = 0; i < state.anomalies.size(); i += 1) {
        if (state.anomalies[i].aid == aid) {
            return &state.anomalies[i];
        }
    }
    return nullptr;
}

Anomaly *find_anomaly_at(State &state, const std::string &sid, long long ts) {
    for (std::size_t i = 0; i < state.anomalies.size(); i += 1) {
        Anomaly &anomaly = state.anomalies[i];
        if (anomaly.sid == sid && anomaly.ts == ts) {
            return &anomaly;
        }
    }
    return nullptr;
}

long long trunc_div(long long num, long long den) {
    if (den == 0) {
        return 0;
    }
    long long magnitude = std::llabs(num) / std::llabs(den);
    return num < 0 ? -magnitude : magnitude;
}
