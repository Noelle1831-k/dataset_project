#include "app.hpp"

using namespace std;

static const size_t DEPTH_LIMIT = 2000;

void record(Arena &a) {
    Snapshot snap;
    snap.players = a.players;
    snap.zw = a.zw;
    snap.zh = a.zh;
    snap.kills = a.kills;
    snap.turns = a.turns;
    a.hist.push_back(snap);
    a.turns += 1;
    while (a.hist.size() > DEPTH_LIMIT) {
        a.hist.erase(a.hist.begin());
    }
}

int history_depth(const Arena &a) {
    return static_cast<int>(a.hist.size());
}

string do_undo(Arena *a, const vector<string> &args) {
    if (args.size() > 1) {
        return "ERR BAD_ARGS";
    }
    if (a == NULL) {
        return "ERR NO_INIT";
    }
    int k = 1;
    if (args.size() == 1) {
        if (!parse_int(args[0], k)) {
            return "ERR BAD_ARGS";
        }
    }
    if (k < 0) {
        return "ERR BAD_ARGS";
    }
    int actual = k;
    if (actual > history_depth(*a)) {
        actual = history_depth(*a);
    }
    if (actual > 0) {
        Snapshot target = a->hist[a->hist.size() - static_cast<size_t>(actual)];
        a->players = target.players;
        a->zw = target.zw;
        a->zh = target.zh;
        a->kills = target.kills;
        a->turns = target.turns;
        a->hist.erase(a->hist.end() - actual, a->hist.end());
    }
    return "OK UNDO " + to_string(actual);
}
