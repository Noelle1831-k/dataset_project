#include "app.hpp"

using namespace std;

void sort_rows(vector<RaceResult> &rows) {
    sort(rows.begin(), rows.end(), [](const RaceResult &left, const RaceResult &right) {
        if (left.ms != right.ms) {
            return left.ms < right.ms;
        }
        if (left.car != right.car) {
            return left.car < right.car;
        }
        return left.seq < right.seq;
    });
}

void rank_track(const State &state, const string &track, int limit, vector<RaceResult> &out) {
    for (size_t i = 0; i < state.results.size(); i += 1) {
        if (state.results[i].track != track) {
            continue;
        }
        out.push_back(state.results[i]);
    }
    sort_rows(out);
    if (static_cast<int>(out.size()) > limit) {
        out.resize(static_cast<size_t>(limit));
    }
}

int clamp_limit(int value) {
    if (value < 1) {
        return 1;
    }
    if (value > kMaxLimit) {
        return kMaxLimit;
    }
    return value;
}
