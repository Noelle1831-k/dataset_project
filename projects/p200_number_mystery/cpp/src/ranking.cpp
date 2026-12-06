#include "app.hpp"

using namespace std;

bool rank_before(const Level *left, const Level *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    return left->id < right->id;
}

vector<string> top_levels(Store &store, const vector<string> &toks) {
    if (toks.size() != 2) {
        return vector<string>{"ERR SYNTAX"};
    }
    long long k = 0;
    if (!parse_integer(toks[1], k)) {
        return vector<string>{"ERR SYNTAX"};
    }
    if (k < 1 || k > MAX_TOP) {
        return vector<string>{"ERR BAD_K"};
    }
    vector<Level *> solved = store_solved(store);
    if (solved.empty()) {
        return vector<string>{"TOP 0"};
    }
    sort(solved.begin(), solved.end(), rank_before);
    int limit = (int)k;
    if (limit > (int)solved.size()) {
        limit = (int)solved.size();
    }
    vector<string> lines;
    lines.push_back("TOP " + to_string(limit));
    for (int i = 0; i < limit; i += 1) {
        lines.push_back("RANK " + to_string(i + 1) + " " + solved[i]->id + " " +
                        to_string(solved[i]->score) + " " + to_string(solved[i]->attempts));
    }
    return lines;
}

long long best_score(Store &store) {
    long long best = 0;
    vector<Level *> solved = store_solved(store);
    for (size_t i = 0; i < solved.size(); i += 1) {
        if (solved[i]->score > best) {
            best = solved[i]->score;
        }
    }
    return best;
}
