// Undo stack: records typed action frames and replays their inverse.

#include "app.hpp"

void history_push(History &history, const std::string &kind, int target, const Order *snapshot) {
    Frame frame;
    frame.kind = kind;
    frame.target = target;
    frame.has_snapshot = snapshot != NULL;
    if (snapshot != NULL) {
        frame.snapshot = *snapshot;
    }
    history.frames.push_back(frame);
}

std::pair<std::string, int> history_undo(History &history, Store &store) {
    if (history.frames.empty()) {
        throw CommandError{"EMPTY"};
    }
    Frame frame = history.frames.back();
    history.frames.pop_back();
    if (frame.kind == "RESTAURANT") {
        store.restaurants.erase(frame.target);
    } else if (frame.kind == "DISH") {
        store.dishes.erase(frame.target);
    } else if (frame.kind == "ORDER") {
        store.orders.erase(frame.target);
    } else {
        if (!frame.has_snapshot || store.orders.find(frame.target) == store.orders.end()) {
            throw CommandError{"STATE"};
        }
        store.orders[frame.target] = frame.snapshot;
    }
    return std::pair<std::string, int>(frame.kind, frame.target);
}
