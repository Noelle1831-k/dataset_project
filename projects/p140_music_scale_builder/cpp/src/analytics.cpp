#include "app.hpp"

using namespace std;

string stats_report(State &state, Request &req) {
    if (!req.arity(1)) {
        return failure(req);
    }
    int scales = static_cast<int>(state.scales.size());
    if (scales == 0) {
        return "STATS 0 0 0 0 0 0";
    }
    vector<int> counts;
    int total = 0;
    int empty = 0;
    for (size_t index = 0; index < state.scales.size(); index += 1) {
        int count = static_cast<int>(state.scales[index].degrees.size());
        counts.push_back(count);
        total += count;
        if (count == 0) {
            empty += 1;
        }
    }
    vector<int> ordered = counts;
    sort(ordered.begin(), ordered.end());
    int mean = total / scales;
    int median = ordered[(scales - 1) / 2];
    int maximum = ordered.back();
    string out = "STATS " + to_string(scales) + " " + to_string(total) + " " + to_string(mean) + " " + to_string(median) + " " + to_string(maximum) + " " + to_string(empty);
    size_t index = 0;
    while (index < ordered.size()) {
        int value = ordered[index];
        int tally = 0;
        while (index < ordered.size() && ordered[index] == value) {
            tally += 1;
            index += 1;
        }
        out += "\nDIST " + to_string(value) + " " + to_string(tally);
    }
    return out;
}
