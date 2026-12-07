#include "app.hpp"
#include <algorithm>

namespace query {

std::string format_node(const Node &node) {
    std::string learned = node.learned ? "1" : "0";
    return "NODE " + std::to_string(node.id) + " " + node.name + " " +
           std::to_string(node.cost) + " " + std::to_string(node.power) + " " +
           std::to_string(node.prereq) + " " + learned;
}

std::vector<Node> scan_all(Store &state) {
    std::vector<Node> nodes;
    for (const auto &entry : state.nodes) {
        nodes.push_back(entry.second);
    }
    std::sort(nodes.begin(), nodes.end(),
              [](const Node &a, const Node &b) { return a.id < b.id; });
    return nodes;
}

std::vector<Node> scan_cost(Store &state, int low, int high) {
    std::vector<Node> nodes;
    for (const auto &entry : state.nodes) {
        if (entry.second.cost >= low && entry.second.cost <= high) {
            nodes.push_back(entry.second);
        }
    }
    std::sort(nodes.begin(), nodes.end(),
              [](const Node &a, const Node &b) { return a.id < b.id; });
    return nodes;
}

std::vector<Node> scan_name(Store &state, const std::string &text) {
    std::vector<Node> nodes;
    for (const auto &entry : state.nodes) {
        if (entry.second.name.find(text) != std::string::npos) {
            nodes.push_back(entry.second);
        }
    }
    std::sort(nodes.begin(), nodes.end(),
              [](const Node &a, const Node &b) { return a.id < b.id; });
    return nodes;
}

std::string execute(Store &state, const std::vector<std::string> &args,
                    std::vector<std::string> &lines) {
    if (args.empty()) {
        return "ARGS";
    }
    std::string mode = args[0];
    std::vector<Node> nodes;
    if (mode == "ALL") {
        if (args.size() != 1) {
            return "ARGS";
        }
        nodes = scan_all(state);
    } else if (mode == "LEARNED") {
        if (args.size() != 1) {
            return "ARGS";
        }
        nodes = scan_all(state);
        std::vector<Node> kept;
        for (const auto &node : nodes) {
            if (node.learned) {
                kept.push_back(node);
            }
        }
        nodes = kept;
    } else if (mode == "READY") {
        if (args.size() != 1) {
            return "ARGS";
        }
        nodes = mutations::ready_nodes(state);
        std::sort(nodes.begin(), nodes.end(), [](const Node &a, const Node &b) {
            if (a.cost != b.cost) {
                return a.cost < b.cost;
            }
            return a.id < b.id;
        });
    } else if (mode == "NAME") {
        if (args.size() != 2) {
            return "ARGS";
        }
        nodes = scan_name(state, args[1]);
    } else if (mode == "COST") {
        if (args.size() != 3) {
            return "ARGS";
        }
        int low = parser::parse_range(args[1], 0, 1000000);
        int high = parser::parse_range(args[2], 0, 1000000);
        if (low == -1 || high == -1 || low > high) {
            return "ARGS";
        }
        nodes = scan_cost(state, low, high);
    } else if (mode == "TOP") {
        if (args.size() != 2) {
            return "ARGS";
        }
        int limit = parser::parse_range(args[1], 0, 1000000000);
        if (limit == -1) {
            return "ARGS";
        }
        std::vector<Node> ranked = ranking::rank_learned(state, limit);
        int position = 1;
        for (const auto &node : ranked) {
            lines.push_back("RANK " + std::to_string(position) + " " +
                            std::to_string(node.id) + " " + node.name + " " +
                            std::to_string(node.power) + " " +
                            std::to_string(node.cost));
            position += 1;
        }
        if (lines.empty()) {
            lines.push_back("EMPTY");
        }
        return "";
    } else {
        return "MODE";
    }
    for (const auto &node : nodes) {
        lines.push_back(format_node(node));
    }
    if (lines.empty()) {
        lines.push_back("EMPTY");
    }
    return "";
}

}
