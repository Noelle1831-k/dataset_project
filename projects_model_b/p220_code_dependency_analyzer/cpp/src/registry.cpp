#include "common.hpp"

using namespace std;

namespace engine {

i64 Registry::nodeCount() const {
    return static_cast<i64>(nodes.size());
}

i64 Registry::edgeCount() const {
    return static_cast<i64>(edges.size());
}

bool Registry::has(const string& name) const {
    return nodes.find(name) != nodes.end();
}

Node* Registry::get(const string& name) {
    auto it = nodes.find(name);
    if (it == nodes.end()) return nullptr;
    return &it->second;
}

const Node* Registry::get(const string& name) const {
    auto it = nodes.find(name);
    if (it == nodes.end()) return nullptr;
    return &it->second;
}

bool Registry::isEmpty() const {
    return nodes.empty();
}

Node* Registry::addNode(const string& name, i64 loc) {
    if (has(name)) return nullptr;
    if (nodeCount() >= MAX_MODULES) return nullptr;
    Node node;
    node.name = name;
    node.loc = loc;
    nodes[name] = node;
    return &nodes[name];
}

i64 Registry::dropNode(const string& name) {
    auto it = nodes.find(name);
    if (it == nodes.end()) return -1;
    Node node = it->second;
    i64 lost = static_cast<i64>(node.out.size() + node.in.size());
    for (const string& dst : node.out) {
        auto other = nodes.find(dst);
        if (other != nodes.end()) other->second.in.erase(name);
        edges.erase(EdgePair(name, dst));
    }
    for (const string& src : node.in) {
        auto other = nodes.find(src);
        if (other != nodes.end()) other->second.out.erase(name);
        edges.erase(EdgePair(src, name));
    }
    nodes.erase(it);
    return lost;
}

bool Registry::addEdge(const string& src, const string& dst) {
    if (!has(src) || !has(dst)) return false;
    if (src == dst) return false;
    if (edges.find(EdgePair(src, dst)) != edges.end()) return false;
    if (edgeCount() >= MAX_EDGES) return false;
    nodes[src].out.insert(dst);
    nodes[dst].in.insert(src);
    edges.insert(EdgePair(src, dst));
    return true;
}

bool Registry::dropEdge(const string& src, const string& dst) {
    auto it = edges.find(EdgePair(src, dst));
    if (it == edges.end()) return false;
    edges.erase(it);
    auto s = nodes.find(src);
    auto d = nodes.find(dst);
    if (s != nodes.end()) s->second.out.erase(dst);
    if (d != nodes.end()) d->second.in.erase(src);
    return true;
}

bool Registry::hasEdge(const string& src, const string& dst) const {
    return edges.find(EdgePair(src, dst)) != edges.end();
}

vector<string> Registry::successors(const string& name) const {
    const Node* node = get(name);
    if (node == nullptr) return {};
    return vector<string>(node->out.begin(), node->out.end());
}

vector<string> Registry::predecessors(const string& name) const {
    const Node* node = get(name);
    if (node == nullptr) return {};
    return vector<string>(node->in.begin(), node->in.end());
}

vector<string> Registry::roots() const {
    vector<string> found;
    for (const auto& entry : nodes) {
        if (entry.second.in.empty()) found.push_back(entry.first);
    }
    return found;
}

vector<string> Registry::leaves() const {
    vector<string> found;
    for (const auto& entry : nodes) {
        if (entry.second.out.empty()) found.push_back(entry.first);
    }
    return found;
}

vector<string> Registry::sortedNames() const {
    vector<string> names;
    names.reserve(nodes.size());
    for (const auto& entry : nodes) names.push_back(entry.first);
    return names;
}

void Registry::reset() {
    nodes.clear();
    edges.clear();
}

}  // namespace engine
