#include "app.hpp"

using namespace std;

bool valid_filter(const string &value) {
    return value == "ANY" || valid_status(value);
}

vector<Segment> select_segments(const Store &store, const string &wanted) {
    vector<Segment> chosen;
    for (map<string, Segment>::const_iterator it = store.segments.begin();
         it != store.segments.end(); ++it) {
        const Segment &segment = it->second;
        if (wanted == "ANY" || segment.status == wanted) {
            chosen.push_back(segment);
        }
    }
    return chosen;
}

map<string, int> count_by_status(const vector<Segment> &segments) {
    map<string, int> counts;
    counts["FREE"] = 0;
    counts["MODERATE"] = 0;
    counts["HEAVY"] = 0;
    counts["SEVERE"] = 0;
    for (const Segment &segment : segments) {
        map<string, int>::iterator found = counts.find(segment.status);
        if (found != counts.end()) {
            found->second += 1;
        }
    }
    return counts;
}
