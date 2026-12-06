#include "app.hpp"

std::string create_series(State &state, const std::vector<std::string> &parts) {
    if (parts.size() != 4) {
        return "ERR SYNTAX";
    }
    bool ok_window = false;
    bool ok_threshold = false;
    long long window = parse_int(parts[2], &ok_window);
    long long threshold = parse_int(parts[3], &ok_threshold);
    if (!valid_id(parts[1]) || !ok_window || !ok_threshold) {
        return "ERR ARG";
    }
    if (window < 2 || window > 50 || threshold < 0 || threshold > 100000) {
        return "ERR RANGE";
    }
    auto found = state.series.find(parts[1]);
    if (found != state.series.end()) {
        snapshot(state);
        found->second.window = static_cast<int>(window);
        found->second.threshold_bp = threshold;
    } else {
        if (state.series.size() >= 100) {
            return "ERR FULL";
        }
        snapshot(state);
        Series series;
        series.id = parts[1];
        series.window = static_cast<int>(window);
        series.threshold_bp = threshold;
        state.series[parts[1]] = series;
    }
    return "OK SERIES " + parts[1];
}

std::string delete_series(State &state, const std::vector<std::string> &parts) {
    if (parts.size() != 2) {
        return "ERR SYNTAX";
    }
    if (state.series.find(parts[1]) == state.series.end()) {
        return "ERR NOT_FOUND";
    }
    snapshot(state);
    state.series.erase(parts[1]);
    std::vector<Anomaly> kept;
    for (std::size_t i = 0; i < state.anomalies.size(); i += 1) {
        if (state.anomalies[i].sid != parts[1]) {
            kept.push_back(state.anomalies[i]);
        }
    }
    state.anomalies = kept;
    return "OK DELETE " + parts[1];
}

std::string observe(State &state, const std::vector<std::string> &parts) {
    if (parts.size() != 4) {
        return "ERR SYNTAX";
    }
    bool ok_ts = false;
    bool ok_value = false;
    long long timestamp = parse_int(parts[2], &ok_ts);
    long long value = parse_int(parts[3], &ok_value);
    if (!ok_ts || !ok_value) {
        return "ERR ARG";
    }
    if (timestamp < 0 || timestamp > 1000000000LL || std::llabs(value) > 1000000LL) {
        return "ERR RANGE";
    }
    auto found = state.series.find(parts[1]);
    if (found == state.series.end()) {
        return "ERR NOT_FOUND";
    }
    Series &series = found->second;
    int index = -1;
    find_point(series.points, timestamp, &index);
    if (index < 0 && series.points.size() >= 2000) {
        return "ERR FULL";
    }
    snapshot(state);
    if (index >= 0) {
        series.points[static_cast<std::size_t>(index)].value = value;
    } else {
        Point point;
        point.ts = timestamp;
        point.value = value;
        insert_point(series.points, point);
    }
    return "OK OBSERVE " + parts[1] + " " + std::to_string(timestamp);
}

std::string analyze(State &state, const std::vector<std::string> &parts) {
    if (parts.size() != 2) {
        return "ERR SYNTAX";
    }
    auto found = state.series.find(parts[1]);
    if (found == state.series.end()) {
        return "ERR NOT_FOUND";
    }
    Series &series = found->second;
    if (series.points.size() < 2) {
        return "ERR STATE";
    }
    std::size_t count = static_cast<std::size_t>(series.window);
    if (count > series.points.size()) {
        count = series.points.size();
    }
    std::size_t start = series.points.size() - count;
    long long total = 0;
    for (std::size_t i = start; i < series.points.size(); i += 1) {
        total += series.points[i].value;
    }
    long long mean = trunc_div(total, static_cast<long long>(count));
    long long mad = 0;
    for (std::size_t i = start; i < series.points.size(); i += 1) {
        mad += std::llabs(series.points[i].value - mean);
    }
    mad /= static_cast<long long>(count);
    const Point &latest = series.points.back();
    long long deviation = std::llabs(latest.value - mean);
    Anomaly *existing = find_anomaly_at(state, parts[1], latest.ts);
    if (existing != nullptr) {
        return "ANOMALY " + existing->aid + " " + parts[1] + " " +
            std::to_string(latest.ts) + " " + std::to_string(latest.value) +
            " " + std::to_string(existing->score);
    }
    bool anomalous = (mad == 0 && deviation > 0) ||
        (mad > 0 && deviation * 10000 > series.threshold_bp * mad);
    if (!anomalous) {
        return "OK ANALYZE " + parts[1] + " normal";
    }
    snapshot(state);
    long long score = deviation * 10000;
    if (mad > 0) {
        score /= mad;
    }
    Anomaly anomaly;
    anomaly.aid = "A" + std::to_string(state.next_anomaly);
    anomaly.sid = parts[1];
    anomaly.ts = latest.ts;
    anomaly.value = latest.value;
    anomaly.score = score;
    anomaly.acked = false;
    state.next_anomaly += 1;
    state.anomalies.push_back(anomaly);
    return "ANOMALY " + anomaly.aid + " " + parts[1] + " " +
        std::to_string(anomaly.ts) + " " + std::to_string(anomaly.value) +
        " " + std::to_string(score);
}

std::string acknowledge(State &state, const std::vector<std::string> &parts) {
    if (parts.size() != 2) {
        return "ERR SYNTAX";
    }
    Anomaly *anomaly = find_anomaly(state, parts[1]);
    if (anomaly == nullptr) {
        return "ERR NOT_FOUND";
    }
    if (anomaly->acked) {
        return "ERR EXISTS";
    }
    snapshot(state);
    anomaly->acked = true;
    return "OK ACK " + anomaly->aid;
}
