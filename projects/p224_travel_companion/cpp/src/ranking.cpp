#include "app.hpp"

long long metric_of(const Leg &leg, const string &key) {
    if (key == "cost") {
        return leg.cost;
    }
    if (key == "dist") {
        return leg.dist;
    }
    if (key == "dur") {
        return leg.end - leg.start;
    }
    return value_of(leg);
}

static bool rank_before(const std::pair<long long, string> &a,
                        const std::pair<long long, string> &b) {
    if (a.first != b.first) {
        return a.first > b.first;
    }
    return a.second < b.second;
}

vector<string> rank_routes(Store &st, int k, const string &key) {
    vector<std::pair<long long, string> > rows;
    vector<string> ids = store_ids(st);
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        rows.push_back(std::make_pair(metric_of(st.routes[ids[i]], key), ids[i]));
    }
    std::sort(rows.begin(), rows.end(), rank_before);
    int keep = static_cast<int>(rows.size());
    if (keep > k) {
        keep = k;
    }
    vector<string> lines;
    lines.push_back("RANK " + std::to_string(keep));
    for (int i = 0; i < keep; i += 1) {
        lines.push_back("R " + std::to_string(i + 1) + " " + rows[i].second +
                        " " + std::to_string(rows[i].first));
    }
    lines.push_back("END");
    return lines;
}

static bool better(const long long *cand, const long long *base) {
    if (cand[0] != base[0]) {
        return cand[0] > base[0];
    }
    if (cand[1] != base[1]) {
        return cand[1] < base[1];
    }
    if (cand[2] != base[2]) {
        return cand[2] < base[2];
    }
    return cand[3] < base[3];
}

static bool by_end_then_id(const Leg &a, const Leg &b) {
    if (a.end != b.end) {
        return a.end < b.end;
    }
    return a.id < b.id;
}

static bool by_start_then_id(const Leg &a, const Leg &b) {
    if (a.start != b.start) {
        return a.start < b.start;
    }
    return a.id < b.id;
}

vector<string> plan_trip(Store &st, int win_start, int win_end) {
    vector<Leg> cands;
    vector<string> ids = store_ids(st);
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        const Leg &leg = st.routes[ids[i]];
        if (leg.start >= win_start && leg.end <= win_end) {
            cands.push_back(leg);
        }
    }
    std::sort(cands.begin(), cands.end(), by_end_then_id);
    int n = static_cast<int>(cands.size());
    vector<int> prev(n, 0);
    for (int i = 0; i < n; i += 1) {
        int ptr = 0;
        int j = i - 1;
        while (j >= 0) {
            if (cands[j].end <= cands[i].start) {
                ptr = j + 1;
                break;
            }
            j -= 1;
        }
        prev[i] = ptr;
    }
    vector<long long> val(n + 1, 0);
    vector<long long> cost(n + 1, 0);
    vector<long long> cnt(n + 1, 0);
    vector<long long> seqsum(n + 1, 0);
    vector<long long> dist(n + 1, 0);
    vector<bool> take(n + 1, false);
    for (int i = 1; i <= n; i += 1) {
        const Leg &leg = cands[i - 1];
        int anchor = prev[i - 1];
        long long cand[4];
        cand[0] = val[anchor] + value_of(leg);
        cand[1] = cost[anchor] + leg.cost;
        cand[2] = cnt[anchor] + 1;
        cand[3] = seqsum[anchor] + leg.seq;
        long long base[4];
        base[0] = val[i - 1];
        base[1] = cost[i - 1];
        base[2] = cnt[i - 1];
        base[3] = seqsum[i - 1];
        if (better(cand, base)) {
            val[i] = cand[0];
            cost[i] = cand[1];
            cnt[i] = cand[2];
            seqsum[i] = cand[3];
            dist[i] = dist[anchor] + leg.dist;
            take[i] = true;
        } else {
            val[i] = base[0];
            cost[i] = base[1];
            cnt[i] = base[2];
            seqsum[i] = base[3];
            dist[i] = dist[i - 1];
            take[i] = false;
        }
    }
    vector<Leg> chosen;
    int cursor = n;
    while (cursor > 0) {
        if (take[cursor]) {
            chosen.push_back(cands[cursor - 1]);
            cursor = prev[cursor - 1];
        } else {
            cursor -= 1;
        }
    }
    std::sort(chosen.begin(), chosen.end(), by_start_then_id);
    vector<string> lines;
    lines.push_back("PLAN " + std::to_string(val[n]) + " " +
                    std::to_string(cost[n]) + " " + std::to_string(cnt[n]) + " " +
                    std::to_string(dist[n]));
    for (std::size_t i = 0; i < chosen.size(); i += 1) {
        lines.push_back("P " + chosen[i].id);
    }
    lines.push_back("END");
    return lines;
}
