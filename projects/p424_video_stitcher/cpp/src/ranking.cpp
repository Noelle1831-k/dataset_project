#include "app.hpp"
#include <algorithm>

struct RankRow {
    std::string id;
    int value;
};

int rankValue(const Clip &clip, const std::string &key, int cost) {
    if (key == "dur") {
        return clip.dur;
    }
    if (key == "tier") {
        return clip.tier;
    }
    if (key == "trans") {
        return clip.trans;
    }
    if (key == "cost") {
        return cost;
    }
    return 0;
}

bool rankAscending(const std::string &key) {
    return key == "trans";
}

static bool rowLess(const RankRow &a, const RankRow &b, bool asc) {
    if (a.value != b.value) {
        if (asc) {
            return a.value < b.value;
        }
        return a.value > b.value;
    }
    return a.id < b.id;
}

std::string cmdRank(const Store *st, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return err("ARGS");
    }
    int k = 0;
    if (!parseUint(args[0], 0, 1000, &k)) {
        return err("NUM");
    }
    std::string key = args[1];
    if (key != "dur" && key != "tier" && key != "trans" && key != "cost") {
        return err("DOMAIN");
    }
    std::vector<RankRow> rows;
    for (int pos = 0; pos < (int)st->clips.size(); pos += 1) {
        RankRow row;
        row.id = st->clips[pos].id;
        row.value = rankValue(st->clips[pos], key, costAt(st, pos));
        rows.push_back(row);
    }
    bool asc = rankAscending(key);
    std::sort(rows.begin(), rows.end(), [asc](const RankRow &a, const RankRow &b) {
        return rowLess(a, b, asc);
    });
    int limit = k;
    if (limit > (int)rows.size()) {
        limit = (int)rows.size();
    }
    std::string out = "OK " + std::to_string(limit);
    for (int i = 0; i < limit; i += 1) {
        out += " " + rows[i].id + ":" + std::to_string(rows[i].value);
    }
    return out;
}

std::string bestCostId(const Store *st) {
    if (st->clips.empty()) {
        return "-";
    }
    std::string bestId = "-";
    int bestVal = -1;
    for (int pos = 0; pos < (int)st->clips.size(); pos += 1) {
        std::string cid = st->clips[pos].id;
        int val = costAt(st, pos);
        if (val > bestVal) {
            bestVal = val;
            bestId = cid;
        } else if (val == bestVal && bestId != "-" && cid < bestId) {
            bestId = cid;
        }
    }
    return bestId;
}
