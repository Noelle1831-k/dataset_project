#include "common.hpp"

namespace engine {

using namespace std;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

void OperationEngine::commit() {
    journal_.commit(registry_.snapshot());
}

vector<string> OperationEngine::alerts(const Node &node) const {
    string level = severity(node.risk, node.state);
    if (level == "NONE") {
        return {};
    }
    return {"ALERT id=" + node.id + " level=" + level + " risk=" + to_string(node.risk)};
}

vector<string> OperationEngine::register_node(const map<string, string> &pairs) {
    Node node = build_node(pairs);
    if (registry_.get(node.id) != nullptr) {
        return {"ERR EXISTS"};
    }
    registry_.add(node);
    commit();
    vector<string> lines = {"OK registered id=" + node.id + " rev=" + to_string(journal_.version)};
    vector<string> extra = alerts(node);
    lines.insert(lines.end(), extra.begin(), extra.end());
    return lines;
}

vector<string> OperationEngine::update(const map<string, string> &pairs) {
    require_keys(pairs, {"id", "risk", "state"}, {"id"});
    if (pairs.size() == 1) {
        throw Error{Status::BadArg};
    }
    Node *node = registry_.get(pairs.at("id"));
    if (node == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    if (pairs.count("risk") != 0) {
        node->risk = bounded_int(pairs.at("risk"), 0, 1000);
    }
    if (pairs.count("state") != 0) {
        node->state = parse_state(pairs.at("state"));
    }
    commit();
    vector<string> lines = {"OK updated id=" + node->id + " risk=" + to_string(node->risk) +
        " state=" + node->state + " rev=" + to_string(journal_.version)};
    vector<string> extra = alerts(*node);
    lines.insert(lines.end(), extra.begin(), extra.end());
    return lines;
}

vector<string> OperationEngine::remove(const map<string, string> &pairs) {
    require_keys(pairs, {"id"}, {"id"});
    Node *node = registry_.get(pairs.at("id"));
    if (node == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    string node_id = node->id;
    registry_.remove(node_id);
    commit();
    return {"OK removed id=" + node_id + " rev=" + to_string(journal_.version)};
}

vector<string> OperationEngine::rollback(const map<string, string> &pairs) {
    require_keys(pairs, {"rev"}, {"rev"});
    i64 target = bounded_int(pairs.at("rev"), 0, 1000000000LL);
    map<string, Node> state = journal_.rollback(target);
    registry_.restore(state);
    return {"OK rollback rev=" + to_string(target) + " nodes=" + to_string(registry_.count())};
}

} // namespace engine
