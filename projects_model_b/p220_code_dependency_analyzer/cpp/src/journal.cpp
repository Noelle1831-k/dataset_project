#include "common.hpp"

using namespace std;

namespace engine {

JournalLog::JournalLog() : limit(4096), applied(0) {}

Snapshot JournalLog::capture(const Registry& registry, const string& label) const {
    Snapshot snap;
    snap.label = label;
    for (const auto& entry : registry.nodes) {
        snap.nodes[entry.first] = entry.second.loc;
    }
    for (const EdgePair& edge : registry.edges) {
        snap.edges.push_back(edge);
    }
    return snap;
}

void JournalLog::push(const Snapshot& snap) {
    if (frames.size() >= limit) frames.erase(frames.begin());
    frames.push_back(snap);
}

void JournalLog::restore(Registry& registry, const Snapshot& snap) const {
    registry.reset();
    for (const auto& entry : snap.nodes) {
        Node node;
        node.name = entry.first;
        node.loc = entry.second;
        registry.nodes[entry.first] = node;
    }
    for (const EdgePair& edge : snap.edges) {
        auto src = registry.nodes.find(edge.first);
        auto dst = registry.nodes.find(edge.second);
        if (src == registry.nodes.end() || dst == registry.nodes.end()) continue;
        src->second.out.insert(edge.second);
        dst->second.in.insert(edge.first);
        registry.edges.insert(edge);
    }
}

i64 JournalLog::rollback(Registry& registry, i64 steps) {
    i64 done = 0;
    while (done < steps && !frames.empty()) {
        Snapshot snap = frames.back();
        frames.pop_back();
        restore(registry, snap);
        done += 1;
    }
    applied += done;
    return done;
}

size_t JournalLog::depth() const { return frames.size(); }

string JournalLog::lastLabel() const {
    if (frames.empty()) return "-";
    return frames.back().label;
}

void JournalLog::clear() { frames.clear(); }

}  // namespace engine
