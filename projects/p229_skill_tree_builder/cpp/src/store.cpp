#include "app.hpp"

Store g_store;

namespace store {

void reset_store(Store &state, const std::string &label, int points) {
    state.initialized = true;
    state.label = label;
    state.total = points;
    state.nodes.clear();
    state.next_order = 0;
    state.history.clear();
}

Node *find_node(Store &state, int node_id) {
    std::map<int, Node>::iterator it = state.nodes.find(node_id);
    if (it == state.nodes.end()) {
        return nullptr;
    }
    return &it->second;
}

int node_count(const Store &state) {
    return static_cast<int>(state.nodes.size());
}

int learned_count(const Store &state) {
    int count = 0;
    for (const auto &entry : state.nodes) {
        if (entry.second.learned) {
            count += 1;
        }
    }
    return count;
}

int used_points(const Store &state) {
    int total = 0;
    for (const auto &entry : state.nodes) {
        if (entry.second.learned) {
            total += entry.second.cost;
        }
    }
    return total;
}

int remaining_points(const Store &state) {
    return state.total - used_points(state);
}

Node node_record(const Node &node) {
    Node copy = node;
    return copy;
}

}
