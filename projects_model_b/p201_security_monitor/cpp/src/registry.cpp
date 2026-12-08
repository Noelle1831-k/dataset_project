#include "common.hpp"

using namespace std;
using namespace engine;

const Flow *Registry::find(const string &id) const {
    auto slot = index.find(id);
    return slot == index.end() ? nullptr : &slot->second;
}

Flow *Registry::findMutable(const string &id) {
    auto slot = index.find(id);
    return slot == index.end() ? nullptr : &slot->second;
}

bool Registry::add(const Flow &flow) {
    index[flow.id] = flow;
    order.push_back(flow.id);
    bytesSeen += flow.bytes;
    return true;
}

bool Registry::replace(const Flow &flow) {
    Flow *slot = findMutable(flow.id);
    if (slot == nullptr) {
        return false;
    }
    bytesSeen += flow.bytes - slot->bytes;
    *slot = flow;
    return true;
}

bool Registry::remove(const string &id) {
    auto slot = index.find(id);
    if (slot == index.end()) {
        return false;
    }
    bytesSeen -= slot->second.bytes;
    index.erase(slot);
    order.erase(std::find(order.begin(), order.end(), id));
    return true;
}

Lines Registry::ids() const { return order; }

vector<Flow> Registry::allFlows() const {
    vector<Flow> flows;
    for (const string &id : order) {
        flows.push_back(index.at(id));
    }
    return flows;
}

size_t Registry::count() const { return order.size(); }

int Registry::alerts() const {
    int total = 0;
    for (const string &id : order) {
        total += index.at(id).alert;
    }
    return total;
}

Snapshot Registry::snapshot() const {
    Snapshot frames;
    for (const string &id : order) {
        frames.push_back(SnapshotFrame{id, cloneFlow(index.at(id))});
    }
    return frames;
}

void Registry::restore(const Snapshot &frames) {
    index.clear();
    order.clear();
    bytesSeen = 0;
    for (const SnapshotFrame &frame : frames) {
        index[frame.id] = cloneFlow(frame.flow);
        order.push_back(frame.id);
        bytesSeen += frame.flow.bytes;
    }
}
