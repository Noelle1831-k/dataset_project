#include "app.hpp"

#include <algorithm>

map<string, int> type_histogram(Store &state) {
    map<string, int> counts;
    for (const string &body_id : sorted_ids(state)) {
        Body *body = find_body(state, body_id);
        if (body == nullptr) {
            continue;
        }
        counts[body->type] += 1;
    }
    return counts;
}

vector<string> stats_rows(Store &state) {
    int count = static_cast<int>(state.bodies.size());
    if (count == 0) {
        return {"COUNT 0", "DIST_TOTAL 0", "DIST_MEAN 0", "RADIUS_MEDIAN 0",
                "MOONS_TOTAL 0", "TOP_TYPE none", "END 0"};
    }
    int total_dist = 0;
    int total_moons = 0;
    vector<int> radii;
    for (const string &body_id : sorted_ids(state)) {
        Body *body = find_body(state, body_id);
        total_dist += body->dist;
        total_moons += body->moons;
        radii.push_back(body->radius);
    }
    sort(radii.begin(), radii.end());
    int median = radii[(count - 1) / 2];
    map<string, int> counts = type_histogram(state);
    vector<string> candidates;
    for (const pair<const string, int> &entry : counts) {
        candidates.push_back(entry.first);
    }
    sort(candidates.begin(), candidates.end(),
         [&counts](const string &left, const string &right) {
             if (counts[left] != counts[right]) {
                 return counts[left] > counts[right];
             }
             return left < right;
         });
    string top_type = candidates[0];
    return {"COUNT " + to_string(count),
            "DIST_TOTAL " + to_string(total_dist),
            "DIST_MEAN " + to_string(total_dist / count),
            "RADIUS_MEDIAN " + to_string(median),
            "MOONS_TOTAL " + to_string(total_moons),
            "TOP_TYPE " + top_type,
            "END " + to_string(count)};
}
