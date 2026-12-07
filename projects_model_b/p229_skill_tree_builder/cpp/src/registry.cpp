#include "common.hpp"

using namespace std;

namespace engine {

void Registry::clear() {
    nodes_.clear();
    index_.clear();
}

bool Registry::add(const Node &node) {
    if (index_.count(node.id) != 0) {
        return false;
    }
    index_[node.id] = nodes_.size();
    nodes_.push_back(node);
    return true;
}

const Node *Registry::find(const string &id) const {
    auto it = index_.find(id);
    return it == index_.end() ? nullptr : &nodes_[it->second];
}

Node *Registry::find(const string &id) {
    auto it = index_.find(id);
    return it == index_.end() ? nullptr : &nodes_[it->second];
}

const vector<Node> &Registry::nodes() const {
    return nodes_;
}

vector<Node> Registry::ordered() const {
    vector<Node> copy = nodes_;
    sort(copy.begin(), copy.end(), [](const Node &left, const Node &right) {
        if (left.tier != right.tier) {
            return left.tier < right.tier;
        }
        return left.id < right.id;
    });
    return copy;
}

i64 Registry::total_spent() const {
    i64 total = 0;
    for (const Node &node : nodes_) {
        total += static_cast<i64>(node.ranks) * node.cost;
    }
    return total;
}

map<string, i64> Registry::status_counts() const {
    map<string, i64> counts;
    for (const Node &node : nodes_) {
        const Node *parent = node.prereq.empty() ? nullptr : find(node.prereq);
        counts[dom_status(node, parent)] += 1;
    }
    return counts;
}

vector<Node> Registry::dump() const {
    return nodes_;
}

void Registry::load(const vector<Node> &rows) {
    clear();
    for (const Node &row : rows) {
        add(row);
    }
}

}  // namespace engine
