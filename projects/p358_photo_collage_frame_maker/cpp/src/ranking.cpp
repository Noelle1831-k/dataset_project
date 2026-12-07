#include "app.hpp"

using namespace std;

bool better(const Placement &candidate, const Placement &current) {
    int area_a = area_of(candidate);
    int area_b = area_of(current);
    if (area_a != area_b) {
        return area_a > area_b;
    }
    return candidate.pid < current.pid;
}

vector<Placement> select_top(const vector<Placement> &places, int limit) {
    vector<Placement> remaining = places;
    vector<Placement> chosen;
    while (!remaining.empty() && static_cast<int>(chosen.size()) < limit) {
        size_t best_index = 0;
        for (size_t i = 1; i < remaining.size(); ++i) {
            if (better(remaining[i], remaining[best_index])) {
                best_index = i;
            }
        }
        chosen.push_back(remaining[best_index]);
        remaining.erase(remaining.begin() + static_cast<ptrdiff_t>(best_index));
    }
    return chosen;
}

string cmd_rank(const State &state, const vector<string> &args) {
    vector<int> vals;
    if (!int_args(args, 1, vals)) {
        return "ERR E_ARGS";
    }
    int limit = vals[0];
    if (limit < 1 || limit > 1000) {
        return "ERR E_RANGE";
    }
    if (!state.has_canvas()) {
        return "ERR E_NO_CANVAS";
    }
    vector<Placement> all;
    map<int, Placement>::const_iterator it = state.places.begin();
    while (it != state.places.end()) {
        all.push_back(it->second);
        ++it;
    }
    vector<Placement> chosen = select_top(all, limit);
    string out = "RANK " + to_string(chosen.size());
    for (size_t i = 0; i < chosen.size(); ++i) {
        out += "\nR " + to_string(chosen[i].pid) + " " +
               to_string(area_of(chosen[i]));
    }
    return out;
}
