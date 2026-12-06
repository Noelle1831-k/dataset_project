#include "app.hpp"

using namespace std;

static int precedes(Graph &graph, const string &left, const string &right) {
    int li = graph.indeg[left];
    int ri = graph.indeg[right];
    if (li != ri) {
        return li > ri ? -1 : 1;
    }
    long long lw = graph.nodes[left].weight;
    long long rw = graph.nodes[right].weight;
    if (lw != rw) {
        return lw > rw ? -1 : 1;
    }
    if (left == right) {
        return 0;
    }
    return left < right ? -1 : 1;
}

vector<string> top_nodes(Graph &graph, long long k) {
    vector<string> lines;
    if (k <= 0) {
        lines.push_back("ERR BAD_K");
        return lines;
    }
    vector<string> ordered = graph.node_ids();
    if (ordered.empty()) {
        lines.push_back("EMPTY");
        return lines;
    }
    sort(ordered.begin(), ordered.end(), [&graph](const string &a, const string &b) {
        return precedes(graph, a, b) < 0;
    });
    size_t limit = static_cast<size_t>(k);
    if (limit > ordered.size()) {
        limit = ordered.size();
    }
    for (size_t pos = 0; pos < limit; ++pos) {
        const string &nodeId = ordered[pos];
        lines.push_back("RANK " + to_string(pos + 1) + " " + nodeId + " "
                        + to_string(graph.indeg[nodeId]) + " "
                        + to_string(graph.nodes[nodeId].weight));
    }
    return lines;
}
