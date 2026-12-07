#include "common.hpp"

using namespace std;

namespace engine {

void Engine::init(i64 budget) {
    registry_.clear();
    initialized_ = true;
    budget_ = budget;
}

bool Engine::is_ready() const {
    return initialized_;
}

i64 Engine::budget() const {
    return budget_;
}

i64 Engine::remaining() const {
    return budget_ - registry_.total_spent();
}

Status Engine::register_node(const string &id, int tier, i64 cost, int max_rank,
                             const string &prereq) {
    if (registry_.find(id) != nullptr) {
        return Status::Duplicate;
    }
    if (!prereq.empty()) {
        const Node *parent = registry_.find(prereq);
        if (parent == nullptr || parent->tier >= tier) {
            return Status::Prereq;
        }
    }
    Node node;
    node.id = id;
    node.tier = tier;
    node.cost = cost;
    node.max_rank = max_rank;
    node.prereq = prereq;
    registry_.add(node);
    return Status::Ok;
}

Status Engine::learn(const string &id, int ranks) {
    Node *node = registry_.find(id);
    if (node == nullptr) {
        return Status::NotFound;
    }
    if (node->ranks + ranks > node->max_rank) {
        return Status::Rank;
    }
    const Node *parent = node->prereq.empty() ? nullptr : registry_.find(node->prereq);
    if (!dom_prereq_ready(*node, parent)) {
        return Status::Prereq;
    }
    i64 charge = static_cast<i64>(ranks) * node->cost;
    if (charge > remaining()) {
        return Status::Budget;
    }
    node->ranks += ranks;
    return Status::Ok;
}

Status Engine::unlearn(const string &id, int ranks) {
    Node *node = registry_.find(id);
    if (node == nullptr) {
        return Status::NotFound;
    }
    if (ranks > node->ranks) {
        return Status::Rank;
    }
    for (const Node &child : registry_.nodes()) {
        if (child.prereq == id && child.ranks > 0) {
            return Status::Dependent;
        }
    }
    node->ranks -= ranks;
    return Status::Ok;
}

string Engine::node_status(const Node &node) const {
    const Node *parent = node.prereq.empty() ? nullptr : registry_.find(node.prereq);
    return dom_status(node, parent);
}

i64 Engine::missing_ranks(const Node &node) const {
    const Node *parent = node.prereq.empty() ? nullptr : registry_.find(node.prereq);
    return dom_need_ranks(node, parent);
}

GameState Engine::snapshot() const {
    GameState state;
    state.initialized = initialized_;
    state.budget = budget_;
    state.nodes = registry_.dump();
    return state;
}

void Engine::restore(const GameState &state) {
    initialized_ = state.initialized;
    budget_ = state.budget;
    registry_.load(state.nodes);
}

const Registry &Engine::registry() const {
    return registry_;
}

Registry &Engine::registry() {
    return registry_;
}

}  // namespace engine
