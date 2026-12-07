#include "app.hpp"

void History::clear() {
    frames.clear();
}

void History::record(const Snapshot &snap) {
    if (static_cast<int>(frames.size()) >= HISTORY_LIMIT) {
        frames.erase(frames.begin());
    }
    frames.push_back(snap);
}

int History::depth() const {
    return static_cast<int>(frames.size());
}

std::string History::undo(Festival &state) {
    if (frames.empty()) {
        return "ERR E_UNDO";
    }
    Snapshot snap = frames.back();
    frames.pop_back();
    state.restore(snap);
    return "OK undo day=" + std::to_string(state.day)
           + " bookings=" + std::to_string(state.count());
}

ll History::last_day() const {
    if (frames.empty()) {
        return -1;
    }
    return frames.back().day;
}
