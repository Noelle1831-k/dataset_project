#include "app.hpp"

namespace mutations {

std::string add_node(Store &state, int node_id, const std::string &name,
                     int cost, int power, int prereq) {
    if (store::find_node(state, node_id) != nullptr) {
        return "DUP";
    }
    if (prereq != 0 && store::find_node(state, prereq) == nullptr) {
        return "PREREQ";
    }
    Node node{};
    node.id = node_id;
    node.name = name;
    node.cost = cost;
    node.power = power;
    node.prereq = prereq;
    node.learned = false;
    node.order = state.next_order;
    state.next_order += 1;
    state.nodes[node_id] = node;
    Record record{};
    record.kind = "ADD";
    record.id = node_id;
    history::push(state, record);
    return "";
}

std::string update_node(Store &state, int node_id, int cost, int power) {
    Node *node = store::find_node(state, node_id);
    if (node == nullptr) {
        return "ID";
    }
    if (node->learned) {
        return "STATE";
    }
    Record record{};
    record.kind = "UPDATE";
    record.id = node_id;
    record.cost = node->cost;
    record.power = node->power;
    history::push(state, record);
    node->cost = cost;
    node->power = power;
    return "";
}

std::string remove_node(Store &state, int node_id) {
    Node *node = store::find_node(state, node_id);
    if (node == nullptr) {
        return "ID";
    }
    if (node->learned) {
        return "STATE";
    }
    bool dependent = false;
    for (const auto &entry : state.nodes) {
        if (entry.second.prereq == node_id) {
            dependent = true;
            break;
        }
    }
    if (dependent) {
        return "DEPEND";
    }
    Record record{};
    record.kind = "REMOVE";
    record.id = node_id;
    record.node = store::node_record(*node);
    history::push(state, record);
    state.nodes.erase(node_id);
    return "";
}

std::string learn_node(Store &state, int node_id) {
    Node *node = store::find_node(state, node_id);
    if (node == nullptr) {
        return "ID";
    }
    if (node->learned) {
        return "STATE";
    }
    if (node->prereq != 0) {
        Node *parent = store::find_node(state, node->prereq);
        if (parent == nullptr || !parent->learned) {
            return "PREREQ";
        }
    }
    if (node->cost > store::remaining_points(state)) {
        return "POINTS";
    }
    Record record{};
    record.kind = "LEARN";
    record.id = node_id;
    history::push(state, record);
    node->learned = true;
    return "";
}

std::vector<Node> ready_nodes(Store &state) {
    std::vector<Node> result;
    for (auto &entry : state.nodes) {
        Node &node = entry.second;
        if (node.learned) {
            continue;
        }
        if (node.prereq == 0) {
            result.push_back(node);
            continue;
        }
        Node *parent = store::find_node(state, node.prereq);
        if (parent != nullptr && parent->learned) {
            result.push_back(node);
        }
    }
    return result;
}

}
