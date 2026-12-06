#include "app.hpp"

using namespace std;

vector<string> stats_report(Store &store, const vector<string> &toks) {
    if (toks.size() != 1) {
        return vector<string>{"ERR SYNTAX"};
    }
    int total = store_count(store);
    int solved_count = 0;
    int open_count = 0;
    vector<Level *> all = store_ordered(store);
    for (size_t i = 0; i < all.size(); i += 1) {
        if (all[i]->solved) {
            solved_count += 1;
        } else {
            open_count += 1;
        }
    }
    long long score_sum = store_score_sum(store);
    long long mean = 0;
    if (total > 0) {
        mean = score_sum / total;
    }
    long long best = best_score(store);
    int hints = store_hint_sum(store);
    int attempts = store_attempt_sum(store);
    string line = "STATS levels=" + to_string(total) + " solved=" + to_string(solved_count) +
                  " unsolved=" + to_string(open_count) + " score=" + to_string(score_sum) +
                  " mean=" + to_string(mean) + " max=" + to_string(best) +
                  " hints=" + to_string(hints) + " attempts=" + to_string(attempts);
    return vector<string>{line};
}
