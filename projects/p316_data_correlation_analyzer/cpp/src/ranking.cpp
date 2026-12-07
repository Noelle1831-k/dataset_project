#include "app.hpp"

#include <algorithm>

using namespace std;

static bool rank_before(const Variable &left, const Variable &right) {
    long long lhs = left.var_num();
    long long rhs = right.var_num();
    if (lhs != rhs) {
        return lhs > rhs;
    }
    return left.name < right.name;
}

vector<string> command_rank(Store &store, const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    int limit = 0;
    if (!parse_positive(args[0], 100, limit)) {
        lines.push_back("ERR ARG");
        return lines;
    }
    vector<Variable> ordered = store.variables;
    sort(ordered.begin(), ordered.end(), rank_before);
    int taken = 0;
    for (int pos = 0; pos < static_cast<int>(ordered.size()); pos += 1) {
        if (taken >= limit) {
            break;
        }
        Variable &var = ordered[pos];
        taken += 1;
        lines.push_back("R " + to_string(taken) + " " + var.name + " " +
                        to_string(var.mean_milli()) + " " +
                        to_string(var.var_num()));
    }
    vector<string> result;
    result.push_back("RANK " + to_string(limit) + " " + to_string(taken));
    for (int pos = 0; pos < static_cast<int>(lines.size()); pos += 1) {
        result.push_back(lines[pos]);
    }
    return result;
}
