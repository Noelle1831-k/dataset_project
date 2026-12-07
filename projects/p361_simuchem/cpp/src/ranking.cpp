#include "app.hpp"

long long keyValue(const RunRecord &rec, const string &key) {
    if (key == "RATE") {
        return (long long)rec.rate;
    }
    if (key == "YIELD") {
        return (long long)rec.yieldPct;
    }
    if (key == "ACTIVATION") {
        return (long long)rec.activation;
    }
    if (key == "DELTA") {
        return (long long)rec.deltaE;
    }
    return 0;
}

static bool rankLess(const RankPair &a, const RankPair &b) {
    if (a.value != b.value) {
        return a.value > b.value;
    }
    return a.rec.runId < b.rec.runId;
}

vector<RankPair> sortDesc(const vector<RunRecord> &rows, const string &key) {
    vector<RankPair> decorated;
    for (size_t i = 0; i < rows.size(); i += 1) {
        RankPair pair;
        pair.value = keyValue(rows[i], key);
        pair.rec = rows[i];
        decorated.push_back(pair);
    }
    sort(decorated.begin(), decorated.end(), rankLess);
    return decorated;
}

vector<RankEntry> topK(Store &st, int k, const string &key) {
    vector<RankPair> base = sortDesc(st.runs, key);
    int limit = k;
    if (limit > (int)base.size()) {
        limit = (int)base.size();
    }
    vector<RankEntry> out;
    int pos = 1;
    int idx = 0;
    while (idx < limit) {
        RankEntry entry;
        entry.position = pos;
        entry.runId = base[idx].rec.runId;
        entry.value = base[idx].value;
        out.push_back(entry);
        pos += 1;
        idx += 1;
    }
    return out;
}

const RunRecord *bestRun(Store &st, const string &key) {
    if (st.runs.size() == 0) {
        return NULL;
    }
    size_t best = 0;
    long long bestVal = keyValue(st.runs[0], key);
    for (size_t i = 1; i < st.runs.size(); i += 1) {
        long long val = keyValue(st.runs[i], key);
        if (val > bestVal) {
            best = i;
            bestVal = val;
        } else if (val == bestVal && st.runs[i].runId < st.runs[best].runId) {
            best = i;
        }
    }
    return &st.runs[best];
}
