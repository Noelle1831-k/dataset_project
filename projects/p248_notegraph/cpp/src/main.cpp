#include "app.hpp"

#include <iostream>

using namespace std;

vector<string> handle(Graph &graph, History &history, const vector<string> &tokens) {
    vector<string> lines;
    string cmd = tokens[0];
    for (size_t i = 0; i < cmd.size(); ++i) {
        if (cmd[i] >= 'a' && cmd[i] <= 'z') {
            cmd[i] = static_cast<char>(cmd[i] - 'a' + 'A');
        }
    }
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "NODE") {
        return create_node(graph, history, args);
    }
    if (cmd == "EDGE") {
        return create_edge(graph, history, args);
    }
    if (cmd == "DELNODE") {
        return delete_node(graph, history, args);
    }
    if (cmd == "DELEDGE") {
        return delete_edge(graph, history, args);
    }
    if (cmd == "PATH") {
        if (args.size() != 2 || !valid_id(args[0]) || !valid_id(args[1])) {
            lines.push_back("ERR BAD_ARG");
            return lines;
        }
        return format_path(graph, args[0], args[1]);
    }
    if (cmd == "TOP") {
        if (args.size() != 1) {
            lines.push_back("ERR BAD_ARG");
            return lines;
        }
        long long limit = 0;
        if (!parse_int(args[0], limit)) {
            lines.push_back("ERR BAD_ARG");
            return lines;
        }
        return top_nodes(graph, limit);
    }
    if (cmd == "STATS") {
        if (args.size() != 0) {
            lines.push_back("ERR BAD_ARG");
            return lines;
        }
        lines.push_back(stats_line(graph));
        return lines;
    }
    if (cmd == "UNDO") {
        if (args.size() != 0) {
            lines.push_back("ERR BAD_ARG");
            return lines;
        }
        lines.push_back(history.undo(graph));
        return lines;
    }
    lines.push_back("ERR UNKNOWN_CMD");
    return lines;
}

void run_stream(vector<string> &lines) {
    Graph graph;
    History history;
    for (size_t i = 0; i < lines.size(); ++i) {
        vector<string> tokens = tokenize(lines[i]);
        if (tokens.empty()) {
            continue;
        }
        string head = tokens[0];
        for (size_t j = 0; j < head.size(); ++j) {
            if (head[j] >= 'a' && head[j] <= 'z') {
                head[j] = static_cast<char>(head[j] - 'a' + 'A');
            }
        }
        if (head == "QUIT") {
            break;
        }
        vector<string> out = handle(graph, history, tokens);
        for (size_t k = 0; k < out.size(); ++k) {
            cout << out[k] << "\n";
        }
    }
}

int main() {
    vector<string> lines;
    string line;
    while (getline(cin, line)) {
        lines.push_back(line);
    }
    run_stream(lines);
    return 0;
}
