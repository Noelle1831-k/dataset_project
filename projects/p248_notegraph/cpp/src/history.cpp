#include "app.hpp"

using namespace std;

void History::record(const Op &op) {
    stack.push_back(op);
}

string History::undo(Graph &graph) {
    if (stack.empty()) {
        return "ERR NOTHING_TO_UNDO";
    }
    Op op = stack.back();
    stack.pop_back();
    if (op.kind == "add_node") {
        vector<string> keys = graph.incident_keys(op.id);
        for (size_t i = 0; i < keys.size(); ++i) {
            Edge edge = graph.edges[keys[i]];
            graph.remove_edge(edge.src, edge.dst);
        }
        if (graph.has_node(op.id)) {
            graph.nodes.erase(op.id);
            graph.out.erase(op.id);
            graph.indeg.erase(op.id);
        }
        return "UNDO NODE " + op.id;
    }
    if (op.kind == "add_edge") {
        graph.remove_edge(op.src, op.dst);
        return "UNDO EDGE " + op.src + " " + op.dst;
    }
    if (op.kind == "del_edge") {
        graph.add_edge(op.src, op.dst, op.label, op.weight);
        return "UNDO DELEDGE " + op.src + " " + op.dst;
    }
    if (op.kind == "del_node") {
        graph.add_node(op.node.id, op.node.title, op.node.color, op.node.weight);
        int restored = 0;
        for (size_t i = 0; i < op.saved.size(); ++i) {
            Edge edge = op.saved[i];
            graph.add_edge(edge.src, edge.dst, edge.label, edge.weight);
            restored += 1;
        }
        return "UNDO DELNODE " + op.id + " " + to_string(restored);
    }
    return "ERR UNKNOWN_CMD";
}
