#include "app.hpp"

std::string formatState(const Session &session, const Track &track) {
    int corners = static_cast<int>(track.corners.size());
    std::string out = "STATE car=" + session.car;
    out += " track=" + session.track;
    out += " corner=" + std::to_string(session.cornerIndex) + "/" + std::to_string(corners);
    out += " score=" + std::to_string(session.score);
    out += " combo=" + std::to_string(session.combo);
    out += " max=" + std::to_string(session.maxCombo);
    out += " fuel=" + std::to_string(session.fuel) + "/" + std::to_string(session.fuelCap);
    out += " drifts=" + std::to_string(session.drifts);
    return out;
}

std::vector<Run> filterRuns(const std::vector<Run> &runs, const std::string *carId) {
    std::vector<Run> selected;
    for (std::size_t i = 0; i < runs.size(); ++i) {
        if (carId == NULL || runs[i].car == *carId) {
            selected.push_back(runs[i]);
        }
    }
    return selected;
}

std::vector<std::string> collectIds(const std::vector<Run> &runs, bool byCar) {
    std::vector<std::string> seen;
    for (std::size_t i = 0; i < runs.size(); ++i) {
        std::string value = byCar ? runs[i].car : runs[i].track;
        bool found = false;
        for (std::size_t j = 0; j < seen.size(); ++j) {
            if (seen[j] == value) {
                found = true;
                break;
            }
        }
        if (!found) {
            seen.push_back(value);
        }
    }
    return seen;
}

long long totalScore(const std::vector<Run> &runs) {
    long long total = 0;
    for (std::size_t i = 0; i < runs.size(); ++i) {
        total += runs[i].score;
    }
    return total;
}
