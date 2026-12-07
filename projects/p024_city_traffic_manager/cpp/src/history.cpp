#include "app.hpp"

void recordAdd(Recorder &rec, const std::string &id, ll cost) {
    Action action;
    action.kind = "ADD";
    action.id = id;
    action.cost = cost;
    rec.stack.push_back(action);
}

void recordDrop(Recorder &rec, const Road &road, ll index, ll refund) {
    Action action;
    action.kind = "DROP";
    action.road = road;
    action.index = index;
    action.refund = refund;
    rec.stack.push_back(action);
}

void recordSignal(Recorder &rec, const std::string &node, const Signal *prev) {
    Action action;
    action.kind = "SIGNAL";
    action.node = node;
    if (prev == nullptr) {
        action.hadPrev = false;
    } else {
        action.hadPrev = true;
        action.prev = *prev;
    }
    rec.stack.push_back(action);
}

void recordStep(Recorder &rec, const StepSnap &snap) {
    Action action;
    action.kind = "STEP";
    action.snap = snap;
    rec.stack.push_back(action);
}

StepSnap snapshotStep(const City &city) {
    StepSnap snap;
    snap.tick = city.tick;
    snap.arrived = city.arrived;
    snap.moved = city.moved;
    snap.delay = city.delay;
    snap.peak = city.peak;
    for (std::size_t index = 0; index < city.roads.size(); index += 1) {
        snap.queues.push_back(city.roads[index].queue);
        snap.flows.push_back(city.roads[index].flow);
        snap.moveds.push_back(city.roads[index].moved);
    }
    return snap;
}

std::string undo(City &city, Recorder &rec) {
    if (rec.stack.empty()) {
        return "";
    }
    Action action = rec.stack.back();
    rec.stack.pop_back();
    if (action.kind == "ADD") {
        ll index = roadIndex(city, action.id);
        if (index >= 0) {
            city.roads.erase(city.roads.begin() + index);
        }
        city.budget += action.cost;
    } else if (action.kind == "DROP") {
        city.roads.insert(city.roads.begin() + action.index, action.road);
        city.budget -= action.refund;
    } else if (action.kind == "SIGNAL") {
        if (!action.hadPrev) {
            for (std::size_t index = 0; index < city.signals.size(); index += 1) {
                if (city.signals[index].node == action.node) {
                    city.signals.erase(city.signals.begin() + index);
                    break;
                }
            }
        } else {
            Signal *entry = findSignal(city, action.node);
            if (entry != nullptr) {
                entry->green = action.prev.green;
                entry->cycle = action.prev.cycle;
            } else {
                city.signals.push_back(action.prev);
            }
        }
    } else {
        city.tick = action.snap.tick;
        city.arrived = action.snap.arrived;
        city.moved = action.snap.moved;
        city.delay = action.snap.delay;
        city.peak = action.snap.peak;
        for (std::size_t index = 0; index < city.roads.size(); index += 1) {
            if (index < action.snap.queues.size()) {
                city.roads[index].queue = action.snap.queues[index];
                city.roads[index].flow = action.snap.flows[index];
                city.roads[index].moved = action.snap.moveds[index];
            }
        }
    }
    return action.kind;
}
