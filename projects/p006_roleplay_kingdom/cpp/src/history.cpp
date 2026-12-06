#include "app.hpp"

namespace {

const std::size_t HISTORY_LIMIT = 512;

}  // namespace

History::History() {
}

void History::clear() {
    frames_.clear();
}

std::size_t History::depth() const {
    return frames_.size();
}

void History::push(const State &state) {
    frames_.push_back(captureState(state));
    if (frames_.size() > HISTORY_LIMIT) {
        frames_.erase(frames_.begin());
    }
}

bool History::undo(State &state) {
    if (frames_.empty()) {
        return false;
    }
    Frame frame = frames_.back();
    frames_.pop_back();
    restoreState(state, frame);
    return true;
}

Frame captureState(const State &state) {
    Frame frame;
    frame.gold = state.gold;
    frame.food = state.food;
    frame.wood = state.wood;
    frame.stone = state.stone;
    frame.turn = state.turn;
    frame.army = state.army;
    frame.wins = state.wins;
    frame.territories = state.territories;
    frame.rows = state.structures;
    return frame;
}

void restoreState(State &state, const Frame &frame) {
    state.gold = frame.gold;
    state.food = frame.food;
    state.wood = frame.wood;
    state.stone = frame.stone;
    state.turn = frame.turn;
    state.army = frame.army;
    state.wins = frame.wins;
    state.territories = frame.territories;
    state.structures = frame.rows;
}
