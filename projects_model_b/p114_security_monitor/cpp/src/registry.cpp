#include "common.hpp"

namespace engine {

using namespace std;

void Registry::add(const Node &node) {
    items[node.id] = node;
}

Node *Registry::get(const string &node_id) {
    auto found = items.find(node_id);
    return found == items.end() ? nullptr : &found->second;
}

const Node *Registry::get(const string &node_id) const {
    auto found = items.find(node_id);
    return found == items.end() ? nullptr : &found->second;
}

bool Registry::remove(const string &node_id) {
    return items.erase(node_id) > 0;
}

vector<Node> Registry::all() const {
    vector<Node> nodes;
    for (const auto &entry : items) {
        nodes.push_back(entry.second);
    }
    return nodes;
}

map<string, Node> Registry::snapshot() const {
    return items;
}

void Registry::restore(const map<string, Node> &state) {
    items = state;
}

size_t Registry::count() const {
    return items.size();
}

} // namespace engine
