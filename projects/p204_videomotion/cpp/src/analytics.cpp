#include "app.hpp"

#include <algorithm>

using namespace std;

namespace analytics {

int median_score(const vector<int> &scores) {
    if (scores.empty()) {
        return 0;
    }
    vector<int> ordered = scores;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

Summary summarize(const Store &store) {
    Summary result;
    result.count = 0;
    result.total_duration = 0;
    result.coverage = 0;
    result.mean_score = 0;
    result.median_score = 0;
    vector<Event> events = store.all_events();
    if (events.empty()) {
        return result;
    }
    int total_score = 0;
    vector<int> scores;
    for (size_t index = 0; index < events.size(); index += 1) {
        result.total_duration += events[index].duration();
        total_score += events[index].score;
        scores.push_back(events[index].score);
    }
    result.count = static_cast<int>(events.size());
    result.coverage = query::covering_span(events);
    result.mean_score = total_score / result.count;
    result.median_score = median_score(scores);
    return result;
}

}
