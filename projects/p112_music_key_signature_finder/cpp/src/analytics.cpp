#include "app.hpp"

using namespace std;

KeyStats statistics(const Store &store) {
    KeyStats stats;
    stats.count = 0;
    stats.notes = 0;
    stats.distinct = 0;
    stats.average = 0;
    stats.median = 0;
    stats.minimum = 0;
    stats.maximum = 0;
    stats.major = 0;
    stats.minor = 0;
    vector<Session> sessions = collect(store);
    vector<int> confidences;
    for (const Session &session : sessions) {
        stats.notes += static_cast<int>(session.notes.size());
        stats.distinct += distinct_count(session.notes);
        KeyResult result = analyze(session.notes);
        confidences.push_back(result.confidence);
        if (result.mode == "major") {
            stats.major += 1;
        } else {
            stats.minor += 1;
        }
    }
    stats.count = static_cast<int>(sessions.size());
    if (stats.count == 0) {
        return stats;
    }
    sort(confidences.begin(), confidences.end());
    int total_confidence = 0;
    for (int value : confidences) {
        total_confidence += value;
    }
    stats.average = total_confidence / stats.count;
    int midpoint = stats.count / 2;
    if (stats.count % 2 == 1) {
        stats.median = confidences[midpoint];
    } else {
        stats.median = (confidences[midpoint - 1] + confidences[midpoint]) / 2;
    }
    stats.minimum = confidences.front();
    stats.maximum = confidences.back();
    return stats;
}

string stats_line(const KeyStats &stats) {
    string output = "STATS " + to_string(stats.count);
    output += " " + to_string(stats.notes);
    output += " " + to_string(stats.average);
    output += " " + to_string(stats.median);
    output += " " + to_string(stats.minimum);
    output += " " + to_string(stats.maximum);
    output += " " + to_string(stats.major);
    output += " " + to_string(stats.minor);
    return output;
}
