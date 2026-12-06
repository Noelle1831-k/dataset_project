#include "algo.hpp"

#include "core.hpp"

using namespace std;

double base_weight(int sev) {
    return 10.0 * (double)sev * (double)(1 + sev) / 2.0;
}

map<string, int> src_counts(const vector<Event> &evs) {
    map<string, int> counts;
    for (const Event &ev : evs) {
        auto it = counts.find(ev.src);
        if (it == counts.end()) {
            counts[ev.src] = 1;
        } else {
            it->second += 1;
        }
    }
    return counts;
}

double risk_score(const Event &ev, const map<string, int> &counts) {
    double weight = base_weight(ev.sev);
    double noise = (100 - ev.conf) / 10.0;
    double rep = ev.count * 2;
    double score = weight + rep + noise;
    auto it = counts.find(ev.src);
    int seen = it == counts.end() ? 0 : it->second;
    if (seen >= 3) {
        score *= 1.05;
    }
    if (score > 200.0) {
        score = 200.0;
    }
    return score;
}

string level_of(double score) {
    if (score < 40) {
        return "LOW";
    } else if (score < 90) {
        return "MOD";
    } else if (score < 140) {
        return "HIGH";
    }
    return "CRIT";
}

bool before_rank(const RankRow &a, const RankRow &b) {
    if (a.score != b.score) {
        return a.score > b.score;
    }
    return a.eid < b.eid;
}

vector<RankRow> ranked(const vector<Event> &evs, int min_sev) {
    map<string, int> counts = src_counts(evs);
    vector<RankRow> rows;
    for (const Event &ev : evs) {
        if (ev.sev < min_sev) {
            continue;
        }
        RankRow row;
        row.score = risk_score(ev, counts);
        row.eid = ev.eid;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), before_rank);
    return rows;
}

Stats aggregate(const vector<Event> &evs) {
    Stats st;
    st.n = (int)evs.size();
    st.avg = 0.0;
    st.max_score = 0.0;
    st.min_score = 0.0;
    st.srcs = 0;
    if (evs.empty()) {
        return st;
    }
    map<string, int> counts = src_counts(evs);
    double total = 0.0;
    double hi = 0.0;
    double lo = 1e18;
    for (const Event &ev : evs) {
        double s = risk_score(ev, counts);
        total = total + s;
        if (s > hi) {
            hi = s;
        }
        if (s < lo) {
            lo = s;
        }
    }
    st.avg = total / (double)st.n;
    st.max_score = hi;
    st.min_score = lo;
    st.srcs = (int)counts.size();
    return st;
}

int apply_batch(vector<Event> &evs, const string &mode, const string &src, int k) {
    int changed = 0;
    for (Event &ev : evs) {
        if (ev.src != src) {
            continue;
        }
        int next = 0;
        if (mode == "rise") {
            next = ev.conf + k;
        } else {
            next = ev.conf - k;
        }
        if (next < 0) {
            next = 0;
        }
        if (next > 100) {
            next = 100;
        }
        if (next != ev.conf) {
            ev.conf = next;
        }
        ev.bump();
        changed += 1;
    }
    return changed;
}
