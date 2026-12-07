#include "common.hpp"

namespace engine {

using namespace std;

static pair<i64, string> sortKey(const Segment &seg, const string &field) {
    if (field == "QUALITY") {
        return make_pair(seg.quality, seg.sid);
    }
    if (field == "FLOW") {
        return make_pair(seg.flow, seg.sid);
    }
    if (field == "LENGTH") {
        return make_pair(seg.length, seg.sid);
    }
    if (field == "TIME") {
        return make_pair(seg.travelTime(), seg.sid);
    }
    return make_pair(static_cast<i64>(0), seg.sid);
}

static bool matches(const Segment &seg, const string &cls, i64 minQuality, i64 maxFlow) {
    if (!cls.empty() && seg.cls != cls) {
        return false;
    }
    if (minQuality >= 0 && seg.quality < minQuality) {
        return false;
    }
    if (maxFlow >= 0 && seg.flow > maxFlow) {
        return false;
    }
    return true;
}

i64 applyFilter(const Registry &repo, const map<string, string> &pairs,
                vector<Segment> &rows) {
    vector<string> classes = {"HWY", "ART", "LOC"};
    vector<string> fields = {"ID", "QUALITY", "FLOW", "LENGTH", "TIME"};
    string cls = decodeEnum(pairs, "class", classes, false, "");
    i64 minQuality = decodeInt(pairs, "min_quality", 0, 100, false, -1);
    i64 maxFlow = decodeInt(pairs, "max_flow", 0, 1000, false, -1);
    string field = decodeEnum(pairs, "sort", fields, false, "ID");
    vector<string> orders = {"ASC", "DESC"};
    string order = decodeEnum(pairs, "order", orders, false, "ASC");
    i64 limit = decodeInt(pairs, "limit", 0, 100, false, 100);

    rows.clear();
    for (const auto &seg : repo.ordered()) {
        if (matches(seg, cls, minQuality, maxFlow)) {
            rows.push_back(seg);
        }
    }
    sort(rows.begin(), rows.end(), [&field](const Segment &left, const Segment &right) {
        return sortKey(left, field) < sortKey(right, field);
    });
    if (order == "DESC") {
        reverse(rows.begin(), rows.end());
    }
    i64 total = static_cast<i64>(rows.size());
    if (limit < total) {
        rows.resize(static_cast<size_t>(limit));
    }
    return total;
}

bool findRoute(const Registry &repo, const string &src, const string &dst,
               const string &pref, i64 &cost, i64 &hops,
               vector<string> &path) {
    if (src == dst) {
        cost = 0;
        hops = 0;
        path.clear();
        path.push_back(src);
        return true;
    }
    map<string, vector<Segment>> adj;
    for (const auto &seg : repo.ordered()) {
        adj[seg.a].push_back(seg);
        adj[seg.b].push_back(seg);
    }
    if (adj.find(src) == adj.end() || adj.find(dst) == adj.end()) {
        return false;
    }
    vector<string> nodes;
    map<string, i64> dist;
    map<string, i64> hopCount;
    map<string, string> prev;
    set<string> settled;
    for (const auto &entry : adj) {
        nodes.push_back(entry.first);
        dist[entry.first] = -1;
        hopCount[entry.first] = 0;
    }
    sort(nodes.begin(), nodes.end());
    dist[src] = 0;

    while (true) {
        bool have = false;
        tuple<i64, i64, string> best;
        for (const auto &node : nodes) {
            if (settled.find(node) != settled.end() || dist[node] < 0) {
                continue;
            }
            tuple<i64, i64, string> cand = make_tuple(dist[node], hopCount[node], node);
            if (!have || cand < best) {
                best = cand;
                have = true;
            }
        }
        if (!have) {
            break;
        }
        string cur = get<2>(best);
        settled.insert(cur);
        if (cur == dst) {
            break;
        }
        for (const auto &seg : adj[cur]) {
            string other = seg.a == cur ? seg.b : seg.a;
            if (settled.find(other) != settled.end()) {
                continue;
            }
            i64 candDist = dist[cur] + seg.weight(pref);
            i64 candHops = hopCount[cur] + 1;
            i64 known = dist[other];
            if (known < 0 || candDist < known ||
                (candDist == known && candHops < hopCount[other])) {
                dist[other] = candDist;
                hopCount[other] = candHops;
                prev[other] = cur;
            }
        }
    }
    if (dist[dst] < 0) {
        return false;
    }
    cost = dist[dst];
    hops = hopCount[dst];
    path.clear();
    string walk = dst;
    path.push_back(walk);
    while (walk != src) {
        walk = prev[walk];
        path.push_back(walk);
    }
    reverse(path.begin(), path.end());
    return true;
}

} // namespace engine
