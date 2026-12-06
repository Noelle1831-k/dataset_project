#include "app.hpp"

using namespace std;

static bool compareRolls(const Roll &left, const Roll &right) {
    if (left.total != right.total) {
        return left.total > right.total;
    }
    return left.id < right.id;
}

vector<string> cmdRank(State &state, const vector<string> &tokens) {
    vector<long long> values;
    if (!parseArgs(tokens, 1, values)) {
        return vector<string>{"ERR BAD_ARGS"};
    }
    long long limit = values[0];
    if (limit < 0) {
        return vector<string>{"ERR BAD_RANGE"};
    }
    vector<Roll> ordered = state.rolls;
    sort(ordered.begin(), ordered.end(), compareRolls);
    if (limit < static_cast<long long>(ordered.size())) {
        ordered.resize(static_cast<size_t>(limit));
    }
    vector<string> lines;
    int position = 1;
    for (size_t i = 0; i < ordered.size(); i += 1) {
        const Roll &roll = ordered[i];
        lines.push_back("RANK " + to_string(position) + " " + to_string(roll.id) + " " + to_string(roll.total));
        position += 1;
    }
    lines.push_back("END " + to_string(ordered.size()));
    return lines;
}
