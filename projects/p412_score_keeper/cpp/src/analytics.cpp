#include "app.hpp"
#include <map>

std::vector<int> collectPoints(const State &state) {
    std::vector<int> points;
    for (size_t index = 0; index < state.events.size(); index += 1) {
        points.push_back(state.events[index].points);
    }
    return points;
}

int floorMean(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

int lowerMedian(const std::vector<int> &points) {
    if (points.empty()) {
        return 0;
    }
    std::vector<int> ordered = points;
    std::sort(ordered.begin(), ordered.end());
    int index = static_cast<int>((ordered.size() - 1) / 2);
    return ordered[static_cast<size_t>(index)];
}

std::vector<std::vector<int> > buckets(const std::vector<int> &points) {
    std::map<int, int> counts;
    for (size_t index = 0; index < points.size(); index += 1) {
        counts[points[index]] += 1;
    }
    std::vector<std::vector<int> > rows;
    for (std::map<int, int>::iterator it = counts.begin(); it != counts.end(); ++it) {
        std::vector<int> row;
        row.push_back(it->first);
        row.push_back(it->second);
        rows.push_back(row);
    }
    return rows;
}

std::vector<std::string> handleStats(State &state, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (!state.active) {
        lines.push_back("ERR STATE");
        return lines;
    }
    if (!args.empty()) {
        lines.push_back("ERR STATS_ARGS");
        return lines;
    }
    std::vector<int> points = collectPoints(state);
    int total = totalPoints(state);
    int home = teamScore(state, SIDE_HOME);
    int away = teamScore(state, SIDE_AWAY);
    int lead = home - away;
    if (lead < 0) {
        lead = -lead;
    }
    int maximum = 0;
    for (size_t index = 0; index < points.size(); index += 1) {
        if (points[index] > maximum) {
            maximum = points[index];
        }
    }
    int count = static_cast<int>(points.size());
    lines.push_back("OK STATS events=" + std::to_string(count) + " home=" + std::to_string(home) +
                    " away=" + std::to_string(away) + " lead=" + std::to_string(lead) +
                    " mean=" + std::to_string(floorMean(total, count)) +
                    " median=" + std::to_string(lowerMedian(points)) +
                    " max=" + std::to_string(maximum));
    std::vector<std::vector<int> > rows = buckets(points);
    for (size_t index = 0; index < rows.size(); index += 1) {
        lines.push_back("BUCKET " + std::to_string(rows[index][0]) + " " +
                        std::to_string(rows[index][1]));
    }
    return lines;
}
