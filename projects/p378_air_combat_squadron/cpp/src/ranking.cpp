#include "app.hpp"

#include <algorithm>

using namespace std;

static bool rank_less(const Plane &a, const Plane &b) {
    int power_a = a.power();
    int power_b = b.power();
    if (power_a != power_b) {
        return power_a > power_b;
    }
    if (a.speed != b.speed) {
        return a.speed > b.speed;
    }
    return a.pid < b.pid;
}

static vector<Plane> top_k(Squadron &sq, int k) {
    vector<Plane> arr = sq.planes;
    sort(arr.begin(), arr.end(), rank_less);
    if (k < static_cast<int>(arr.size())) {
        arr.resize(k);
    }
    return arr;
}

string cmd_rank(Squadron &sq, const vector<string> &args) {
    if (!sq.active) {
        return "ERR NO_INIT";
    }
    int k = 3;
    if (args.size() == 2) {
        if (!parse_int(args[1], 1, 50, k)) {
            return "ERR ARG";
        }
    } else if (args.size() != 1) {
        return "ERR ARG";
    }
    vector<Plane> chosen = top_k(sq, k);
    string out = "OK RANK " + to_string(chosen.size());
    for (size_t i = 0; i < chosen.size(); i += 1) {
        out += "\n" + chosen[i].pid + " " + to_string(chosen[i].power());
    }
    return out;
}
