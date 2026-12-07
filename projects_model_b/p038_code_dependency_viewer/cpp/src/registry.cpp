#include "common.hpp"

using namespace std;

namespace engine {

bool Registry::exists(const string &ident) const {
    return nodes_.find(ident) != nodes_.end();
}

const Node &Registry::get(const string &ident) const {
    auto found = nodes_.find(ident);
    if (found == nodes_.end()) {
        fail("NOT_FOUND", ident);
    }
    return found->second;
}

void Registry::add(const Node &node) {
    if (exists(node.ident)) {
        fail("DUPLICATE", node.ident);
    }
    nodes_[node.ident] = node;
    rebuildIndex();
}

void Registry::replace(const Node &node) {
    if (!exists(node.ident)) {
        fail("NOT_FOUND", node.ident);
    }
    nodes_[node.ident] = node;
    rebuildIndex();
}

void Registry::remove(const string &ident) {
    get(ident);
    nodes_.erase(ident);
    rebuildIndex();
}

void Registry::rebuildIndex() {
    reverse_.clear();
    for (const auto &entry : nodes_) {
        reverse_[entry.first] = {};
    }
    for (const auto &entry : nodes_) {
        for (const string &dep : entry.second.deps) {
            reverse_[dep].push_back(entry.first);
        }
    }
    for (auto &entry : reverse_) {
        sort(entry.second.begin(), entry.second.end());
    }
}

vector<string> Registry::directDependents(const string &ident) const {
    auto found = reverse_.find(ident);
    if (found == reverse_.end()) {
        return {};
    }
    return found->second;
}

vector<Node> Registry::allNodes() const {
    vector<Node> result;
    for (const auto &entry : nodes_) {
        result.push_back(entry.second);
    }
    return result;
}

size_t Registry::count() const {
    return nodes_.size();
}

i64 Registry::edges() const {
    i64 total = 0;
    for (const auto &entry : nodes_) {
        total += static_cast<i64>(entry.second.deps.size());
    }
    return total;
}

map<string, Node> Registry::snapshot() const {
    return nodes_;
}

void Registry::restore(const map<string, Node> &snapshot) {
    nodes_ = snapshot;
    rebuildIndex();
}
}  // namespace engine
