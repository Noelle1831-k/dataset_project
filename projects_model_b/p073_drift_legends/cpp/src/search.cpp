#include "common.hpp"
using namespace std;
using namespace engine;

vector<Run> engine::orderRuns(const vector<Run> &runs) {
    vector<Run> ordered = runs;
    stable_sort(ordered.begin(), ordered.end(), [](const Run &left, const Run &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.driver < right.driver;
    });
    return ordered;
}

vector<Run> engine::filterRuns(const vector<Run> &runs, const string &car, i64 minimum) {
    vector<Run> selected;
    for (const Run &run : runs) {
        if ((car == "all" || run.car == car) && run.score >= minimum) {
            selected.push_back(run);
        }
    }
    return orderRuns(selected);
}

vector<Run> engine::leaderboard(const vector<Run> &runs, size_t top) {
    const vector<Run> ordered = orderRuns(runs);
    const size_t limit = min(top, ordered.size());
    return vector<Run>(ordered.begin(), ordered.begin() + static_cast<ptrdiff_t>(limit));
}
