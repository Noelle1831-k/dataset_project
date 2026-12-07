#include "app.hpp"

int puzzle_metric(const Puzzle &puzzle) {
    int denom = puzzle.difficulty + puzzle.hints * 10 + 1;
    return (puzzle.reward * 1000) / denom;
}

static bool better(const Puzzle &left, const Puzzle &right) {
    int leftMetric = puzzle_metric(left);
    int rightMetric = puzzle_metric(right);
    if (leftMetric != rightMetric) {
        return leftMetric > rightMetric;
    }
    if (left.difficulty != right.difficulty) {
        return left.difficulty < right.difficulty;
    }
    return left.pid < right.pid;
}

vector<string> do_rank(Store &store, const vector<string> &tok) {
    vector<string> out;
    if (!store.ready) {
        out.push_back("ERR INIT");
        return out;
    }
    if (!arity(tok, 2)) {
        out.push_back("ERR ARG");
        return out;
    }
    int limit = 0;
    if (!to_int_range(tok[1], 1, 20, limit)) {
        out.push_back("ERR ARG");
        return out;
    }
    vector<Puzzle> pool = store.unsolved();
    sort(pool.begin(), pool.end(), better);
    int shown = 0;
    for (size_t i = 0; i < pool.size(); i += 1) {
        if (shown >= limit) {
            break;
        }
        shown += 1;
        out.push_back("RANK " + to_string(shown) + " " + to_string(pool[i].pid) + " " +
                      to_string(puzzle_metric(pool[i])));
    }
    out.push_back("END " + to_string(shown));
    return out;
}
