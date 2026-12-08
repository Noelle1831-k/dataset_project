#include "common.hpp"

using namespace std;

namespace engine {

OperationEngine::OperationEngine(Registry& registry) : reg(registry) {}

bool OperationEngine::reachable(const string& start, const string& goal) const {
    if (start == goal) return true;
    set<string> seen{start};
    vector<string> queue{start};
    size_t head = 0;
    while (head < queue.size()) {
        const Node* node = reg.get(queue[head]);
        head += 1;
        if (node == nullptr) continue;
        for (const string& next : node->out) {
            if (next == goal) return true;
            if (seen.insert(next).second) queue.push_back(next);
        }
    }
    return false;
}

Result OperationEngine::registerNode(const string& name, i64 loc) {
    Node* node = reg.addNode(name, loc);
    if (node == nullptr) {
        return Result{false, {renderErr({"DUP", "REGISTER", name})}};
    }
    return Result{true, {renderOk({"REGISTERED", name, to_string(loc)})}};
}

Result OperationEngine::depend(const string& src, const string& dst) {
    if (!reg.has(src) || !reg.has(dst)) {
        return Result{false, {renderErr({"NOENT", "DEPEND", src, dst})}};
    }
    if (src == dst || reg.hasEdge(src, dst)) {
        rejected += 1;
        return Result{false, {renderErr({"EDGE", "DEPEND", src, dst})}};
    }
    if (reachable(dst, src)) {
        rejected += 1;
        cycles += 1;
        return Result{false, {renderErr({"CYCLE", "DEPEND", src, dst})}};
    }
    reg.addEdge(src, dst);
    accepted += 1;
    return Result{true, {renderOk({"DEPEND", src, dst, to_string(reg.edgeCount())})}};
}

Result OperationEngine::undepend(const string& src, const string& dst) {
    if (!reg.has(src) || !reg.has(dst)) {
        return Result{false, {renderErr({"NOENT", "UNDEPEND", src, dst})}};
    }
    if (!reg.dropEdge(src, dst)) {
        return Result{false, {renderErr({"NOENT", "UNDEPEND", src, dst})}};
    }
    return Result{true, {renderOk({"UNDEPEND", src, dst, to_string(reg.edgeCount())})}};
}

Result OperationEngine::removeNode(const string& name) {
    if (!reg.has(name)) {
        return Result{false, {renderErr({"NOENT", "REMOVE", name})}};
    }
    i64 lost = reg.dropNode(name);
    return Result{true, {renderOk({"REMOVE", name, to_string(lost),
                                   to_string(reg.nodeCount())})}};
}

Result OperationEngine::analyze() {
    if (reg.isEmpty()) {
        return Result{false, {renderErr({"EMPTY", "ANALYZE"})}};
    }
    string head = "ANALYZE nodes=" + to_string(reg.nodeCount()) +
                  " edges=" + to_string(reg.edgeCount()) +
                  " cycles=0 roots=" + to_string(reg.roots().size()) +
                  " leaves=" + to_string(reg.leaves().size()) +
                  " density=" + to_string(densityBp(reg.nodeCount(), reg.edgeCount()));
    vector<string> lines{renderHead(head)};
    for (const EdgePair& edge : reg.edges) {
        lines.push_back("EDGE " + formatPair(edge.first, edge.second));
    }
    return Result{true, lines};
}

i64 OperationEngine::rejectedEdges() const { return rejected; }

i64 OperationEngine::acceptedEdges() const { return accepted; }

i64 OperationEngine::cycleAttempts() const { return cycles; }

}  // namespace engine
