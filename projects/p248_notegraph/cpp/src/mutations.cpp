#include "app.hpp"

using namespace std;

vector<string> create_node(Graph &graph, History &history,
                           const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 4) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    if (!valid_id(args[0]) || !valid_title(args[1]) || !valid_color(args[2])) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    long long weight = 0;
    if (!clamp_int(args[3], 0, 1000, weight)) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    if (graph.has_node(args[0])) {
        lines.push_back("ERR DUP_ID");
        return lines;
    }
    graph.add_node(args[0], args[1], args[2], weight);
    Op op;
    op.kind = "add_node";
    op.id = args[0];
    history.record(op);
    lines.push_back("OK NODE " + args[0]);
    lines.push_back("NODE " + args[0] + " " + args[1] + " " + args[2] + " " + to_string(weight));
    return lines;
}

vector<string> create_edge(Graph &graph, History &history,
                           const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 4) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    if (!valid_id(args[0]) || !valid_id(args[1]) || !valid_label(args[2])) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    long long weight = 0;
    if (!clamp_int(args[3], 1, 1000, weight)) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    if (args[0] == args[1]) {
        lines.push_back("ERR SELF_EDGE");
        return lines;
    }
    if (!graph.has_node(args[0]) || !graph.has_node(args[1])) {
        lines.push_back("ERR NO_NODE");
        return lines;
    }
    if (graph.has_edge(args[0], args[1])) {
        lines.push_back("ERR DUP_EDGE");
        return lines;
    }
    graph.add_edge(args[0], args[1], args[2], weight);
    Op op;
    op.kind = "add_edge";
    op.src = args[0];
    op.dst = args[1];
    history.record(op);
    lines.push_back("OK EDGE " + args[0] + " " + args[1]);
    lines.push_back("EDGE " + args[0] + " " + args[1] + " " + args[2] + " " + to_string(weight));
    return lines;
}

vector<string> delete_node(Graph &graph, History &history,
                           const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    if (!valid_id(args[0])) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    if (!graph.has_node(args[0])) {
        lines.push_back("ERR NO_NODE");
        return lines;
    }
    Op op;
    op.kind = "del_node";
    op.id = args[0];
    op.node = graph.nodes[args[0]];
    vector<string> keys = graph.incident_keys(args[0]);
    for (size_t i = 0; i < keys.size(); ++i) {
        Edge edge = graph.edges[keys[i]];
        op.saved.push_back(edge);
        graph.remove_edge(edge.src, edge.dst);
    }
    graph.nodes.erase(args[0]);
    graph.out.erase(args[0]);
    graph.indeg.erase(args[0]);
    history.record(op);
    lines.push_back("OK DELNODE " + args[0] + " " + to_string(op.saved.size()));
    return lines;
}

vector<string> delete_edge(Graph &graph, History &history,
                           const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 2) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    if (!valid_id(args[0]) || !valid_id(args[1])) {
        lines.push_back("ERR BAD_ARG");
        return lines;
    }
    if (!graph.has_edge(args[0], args[1])) {
        lines.push_back("ERR NO_EDGE");
        return lines;
    }
    Edge edge = graph.edges[edge_key(args[0], args[1])];
    graph.remove_edge(args[0], args[1]);
    Op op;
    op.kind = "del_edge";
    op.src = args[0];
    op.dst = args[1];
    op.label = edge.label;
    op.weight = edge.weight;
    history.record(op);
    lines.push_back("OK DELEDGE " + args[0] + " " + args[1]);
    return lines;
}
