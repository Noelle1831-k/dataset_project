#include "app.hpp"

using namespace std;

static map<string, vector<string> > undirected_adjacency(Graph &graph) {
    map<string, vector<string> > adj;
    vector<string> ids = graph.node_ids();
    for (size_t i = 0; i < ids.size(); ++i) {
        adj[ids[i]] = vector<string>();
    }
    vector<string> keys = graph.edge_keys();
    for (size_t i = 0; i < keys.size(); ++i) {
        Edge edge = graph.edges[keys[i]];
        adj[edge.src].push_back(edge.dst);
        adj[edge.dst].push_back(edge.src);
    }
    for (size_t i = 0; i < ids.size(); ++i) {
        sort(adj[ids[i]].begin(), adj[ids[i]].end());
    }
    return adj;
}

static int component_count(Graph &graph) {
    map<string, vector<string> > adj = undirected_adjacency(graph);
    map<string, bool> seen;
    int total = 0;
    vector<string> ids = graph.node_ids();
    for (size_t i = 0; i < ids.size(); ++i) {
        const string &start = ids[i];
        if (seen[start]) {
            continue;
        }
        total += 1;
        vector<string> queue;
        queue.push_back(start);
        seen[start] = true;
        size_t head = 0;
        while (head < queue.size()) {
            string cur = queue[head];
            head += 1;
            vector<string> &bucket = adj[cur];
            for (size_t j = 0; j < bucket.size(); ++j) {
                if (!seen[bucket[j]]) {
                    seen[bucket[j]] = true;
                    queue.push_back(bucket[j]);
                }
            }
        }
    }
    return total;
}

static long long median_weight(Graph &graph) {
    vector<long long> weights;
    vector<string> ids = graph.node_ids();
    for (size_t i = 0; i < ids.size(); ++i) {
        weights.push_back(graph.nodes[ids[i]].weight);
    }
    if (weights.empty()) {
        return 0;
    }
    sort(weights.begin(), weights.end());
    size_t mid = weights.size() / 2;
    if (weights.size() % 2 == 1) {
        return weights[mid];
    }
    return (weights[mid - 1] + weights[mid]) / 2;
}

string stats_line(Graph &graph) {
    vector<string> ids = graph.node_ids();
    long long totalWeight = 0;
    int isolated = 0;
    int maxIndeg = 0;
    for (size_t i = 0; i < ids.size(); ++i) {
        const string &nodeId = ids[i];
        totalWeight += graph.nodes[nodeId].weight;
        if (graph.degree(nodeId) == 0) {
            isolated += 1;
        }
        if (graph.indeg[nodeId] > maxIndeg) {
            maxIndeg = graph.indeg[nodeId];
        }
    }
    long long n = static_cast<long long>(ids.size());
    long long mean = n == 0 ? 0 : totalWeight / n;
    string line = "STATS nodes=" + to_string(n)
        + " edges=" + to_string(graph.edges.size())
        + " total_weight=" + to_string(totalWeight)
        + " mean=" + to_string(mean)
        + " median=" + to_string(median_weight(graph))
        + " components=" + to_string(component_count(graph))
        + " isolated=" + to_string(isolated)
        + " max_indegree=" + to_string(maxIndeg);
    return line;
}
