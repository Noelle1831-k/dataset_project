#include "app.hpp"

using namespace std;

static const long long INF = 4000000000000000000LL;

struct State {
    long long cost;
    int hops;
    string prev;
    bool has;
    State() : cost(INF), hops(0), prev(""), has(false) {}
};

static vector<string> chain(const map<string, State> &best, const string &node) {
    vector<string> ids;
    string cur = node;
    bool more = true;
    while (more) {
        ids.push_back(cur);
        map<string, State>::const_iterator it = best.find(cur);
        if (it == best.end() || !it->second.has) {
            more = false;
        } else {
            cur = it->second.prev;
        }
    }
    reverse(ids.begin(), ids.end());
    return ids;
}

static bool key_better(const map<string, State> &best, const string &left, const string &right) {
    map<string, State>::const_iterator a = best.find(left);
    map<string, State>::const_iterator b = best.find(right);
    if (a->second.cost != b->second.cost) {
        return a->second.cost < b->second.cost;
    }
    if (a->second.hops != b->second.hops) {
        return a->second.hops < b->second.hops;
    }
    return chain(best, left) < chain(best, right);
}

static bool shortest_path(Graph &graph, const string &src, const string &dst,
                          int &outHops, long long &outCost, vector<string> &outPath) {
    map<string, State> best;
    vector<string> ids = graph.node_ids();
    for (size_t i = 0; i < ids.size(); ++i) {
        best[ids[i]] = State();
    }
    best[src].cost = 0;
    map<string, bool> visited;
    string pick = "";
    for (;;) {
        pick = "";
        for (size_t i = 0; i < ids.size(); ++i) {
            const string &nodeId = ids[i];
            if (visited[nodeId] || best[nodeId].cost >= INF) {
                continue;
            }
            if (pick.empty() || key_better(best, nodeId, pick)) {
                pick = nodeId;
            }
        }
        if (pick.empty()) {
            break;
        }
        visited[pick] = true;
        if (pick == dst) {
            break;
        }
        State &base = best[pick];
        const vector<string> &neighbours = graph.out[pick];
        for (size_t i = 0; i < neighbours.size(); ++i) {
            const string &nxt = neighbours[i];
            if (visited[nxt]) {
                continue;
            }
            long long candCost = base.cost + graph.edges[edge_key(pick, nxt)].weight;
            int candHops = base.hops + 1;
            State &cur = best[nxt];
            bool improve = false;
            if (candCost < cur.cost) {
                improve = true;
            } else if (candCost == cur.cost && candHops < cur.hops) {
                improve = true;
            } else if (candCost == cur.cost && candHops == cur.hops) {
                vector<string> fresh = chain(best, pick);
                fresh.push_back(nxt);
                if (fresh < chain(best, nxt)) {
                    improve = true;
                }
            }
            if (improve) {
                cur.cost = candCost;
                cur.hops = candHops;
                cur.prev = pick;
                cur.has = true;
            }
        }
    }
    if (best[dst].cost >= INF) {
        return false;
    }
    outHops = best[dst].hops;
    outCost = best[dst].cost;
    outPath = chain(best, dst);
    return true;
}

vector<string> format_path(Graph &graph, const string &src, const string &dst) {
    vector<string> lines;
    if (!graph.has_node(src) || !graph.has_node(dst)) {
        lines.push_back("ERR NO_NODE");
        return lines;
    }
    if (src == dst) {
        lines.push_back("PATH 0 0 " + src);
        return lines;
    }
    int hops = 0;
    long long cost = 0;
    vector<string> path;
    if (!shortest_path(graph, src, dst, hops, cost, path)) {
        lines.push_back("ERR NO_PATH");
        return lines;
    }
    string line = "PATH " + to_string(hops) + " " + to_string(cost);
    for (size_t i = 0; i < path.size(); ++i) {
        line += " " + path[i];
    }
    lines.push_back(line);
    return lines;
}
