#include "app.hpp"

static int mean_of(const vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    int total = 0;
    for (size_t i = 0; i < values.size(); i += 1) {
        total += values[i];
    }
    return total / static_cast<int>(values.size());
}

static int median_of(vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t index = (values.size() - 1) / 2;
    return values[index];
}

static int hard_count(Store &store) {
    int count = 0;
    for (size_t i = 0; i < store.puzzles.size(); i += 1) {
        if (store.puzzles[i].difficulty >= 70) {
            count += 1;
        }
    }
    return count;
}

vector<string> do_stats(Store &store) {
    vector<int> diffs;
    int solved = 0;
    for (size_t i = 0; i < store.puzzles.size(); i += 1) {
        diffs.push_back(store.puzzles[i].difficulty);
        if (store.puzzles[i].solved == 1) {
            solved += 1;
        }
    }
    int maximum = 0;
    for (size_t i = 0; i < diffs.size(); i += 1) {
        if (diffs[i] > maximum) {
            maximum = diffs[i];
        }
    }
    string line = "STATS " + to_string(store.puzzles.size()) + " " + to_string(solved) + " " +
                  to_string(store.score) + " " + to_string(store.gold) + " " +
                  to_string(store.moves) + " " + to_string(mean_of(diffs)) + " " +
                  to_string(median_of(diffs)) + " " + to_string(maximum) + " " +
                  to_string(hard_count(store));
    vector<string> out;
    out.push_back(line);
    return out;
}

vector<string> do_state(Store &store, History &hist) {
    vector<string> out;
    out.push_back("STATE " + to_string(store.room) + " " + to_string(store.rooms) + " " +
                  to_string(store.gold) + " " + to_string(store.score) + " " +
                  to_string(store.moves) + " " + to_string(store.seq) + " " +
                  to_string(hist.size()));
    return out;
}
