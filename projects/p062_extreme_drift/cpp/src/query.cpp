#include "app.hpp"

namespace drift {

std::pair<long long, int> carSummary(const Session &session, const std::string &carId) {
    int count = 0;
    long long best = 0;
    for (const Run &run : session.runs) {
        if (run.carId != carId) {
            continue;
        }
        count += 1;
        if (count == 1 || run.score > best) {
            best = run.score;
        }
    }
    return std::make_pair(best, count);
}

std::vector<QueryRow> collectRows(const Session &session, long long minScore) {
    std::vector<QueryRow> rows;
    for (const auto &entry : session.cars) {
        const std::pair<long long, int> summary = carSummary(session, entry.first);
        if (summary.second == 0) {
            continue;
        }
        if (summary.first < minScore) {
            continue;
        }
        QueryRow row{entry.first, summary.first, summary.second};
        rows.push_back(row);
    }
    return rows;
}

std::pair<std::string, long long> sessionLeader(const Session &session) {
    std::string chosen = "";
    long long bestScore = 0;
    bool found = false;
    for (const auto &entry : session.cars) {
        const std::pair<long long, int> summary = carSummary(session, entry.first);
        if (summary.second == 0) {
            continue;
        }
        if (!found || summary.first > bestScore || (summary.first == bestScore && entry.first < chosen)) {
            chosen = entry.first;
            bestScore = summary.first;
            found = true;
        }
    }
    return std::make_pair(chosen, bestScore);
}

}  // namespace drift
