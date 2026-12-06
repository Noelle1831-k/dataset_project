#include "app.hpp"

std::string query_range(State &state, Series &series, long long low, long long high) {
    std::vector<Point> chosen;
    for (std::size_t i = 0; i < series.points.size(); i += 1) {
        const Point &point = series.points[i];
        if (point.ts < low) {
            continue;
        }
        if (point.ts > high) {
            break;
        }
        chosen.push_back(point);
    }
    long long count = 0;
    long long minimum = 0;
    long long maximum = 0;
    long long mean = 0;
    range_summary(chosen, &count, &minimum, &maximum, &mean);
    long long alerts = 0;
    for (std::size_t i = 0; i < state.anomalies.size(); i += 1) {
        const Anomaly &anomaly = state.anomalies[i];
        if (anomaly.sid != series.id) {
            continue;
        }
        if (anomaly.ts >= low && anomaly.ts <= high) {
            alerts += 1;
        }
    }
    std::string out = "OK QUERY " + series.id;
    out += " n=" + std::to_string(count);
    if (count == 0) {
        out += " min=- max=- mean=-";
    } else {
        out += " min=" + std::to_string(minimum);
        out += " max=" + std::to_string(maximum);
        out += " mean=" + std::to_string(mean);
    }
    out += " anomalies=" + std::to_string(alerts);
    return out;
}
