#include "app.hpp"

namespace sm {

void UndoStack::record(const Action &action) {
    if (actions.size() >= static_cast<std::size_t>(MAX_ACTIONS)) {
        actions.erase(actions.begin());
    }
    actions.push_back(action);
}

std::size_t UndoStack::depth() const {
    return actions.size();
}

std::vector<std::string> UndoStack::rewind(Store &store) {
    std::vector<std::string> reply;
    if (actions.empty()) {
        reply.push_back("ERR EMPTY_HISTORY");
        return reply;
    }
    Action action = actions.back();
    actions.pop_back();
    if (action.kind == "CAR") {
        store.dropCar(action.cid);
        reply.push_back("UNDO CAR " + action.cid);
        return reply;
    }
    if (action.kind == "TRACK") {
        store.dropTrack(action.tid);
        reply.push_back("UNDO TRACK " + action.tid);
        return reply;
    }
    return rewindLap(store, action);
}

std::vector<std::string> UndoStack::rewindLap(Store &store, const Action &action) {
    std::vector<std::string> reply;
    Lap lap;
    bool popped = store.popLap(lap);
    Car *car = store.findCar(action.cid);
    if (!popped || car == NULL) {
        reply.push_back("ERR EMPTY_HISTORY");
        return reply;
    }
    if (car->laps > 0) {
        car->laps -= 1;
    }
    if (lap.boosted) {
        car->boosts += 1;
    }
    car->bestMs = action.prevBest;
    reply.push_back("UNDO RUN " + action.cid + " " + action.tid);
    return reply;
}

}  // namespace sm
