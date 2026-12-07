#include "app.hpp"

namespace history {

void push(Store &state, const Record &record) {
    state.history.push_back(record);
}

int depth(const Store &state) {
    return static_cast<int>(state.history.size());
}

bool undo(Store &state, std::string &kind, int &node_id) {
    if (state.history.empty()) {
        return false;
    }
    Record record = state.history.back();
    state.history.pop_back();
    kind = record.kind;
    node_id = record.id;
    if (record.kind == "ADD") {
        state.nodes.erase(node_id);
    } else if (record.kind == "UPDATE") {
        Node *node = store::find_node(state, node_id);
        if (node == nullptr) {
            return false;
        }
        node->cost = record.cost;
        node->power = record.power;
    } else if (record.kind == "REMOVE") {
        state.nodes[node_id] = record.node;
    } else if (record.kind == "LEARN") {
        Node *node = store::find_node(state, node_id);
        if (node == nullptr) {
            return false;
        }
        node->learned = false;
    } else {
        return false;
    }
    return true;
}

void clear(Store &state) {
    state.history.clear();
}

}
