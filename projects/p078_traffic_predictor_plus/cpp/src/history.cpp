#include "app.hpp"

UndoStack::UndoStack() : limit(MAX_FRAMES) {}

void UndoStack::push(const Store &store) {
    frames.push_back(store);
    while (frames.size() > limit) {
        frames.erase(frames.begin());
    }
}

bool UndoStack::empty() const {
    return frames.empty();
}

bool UndoStack::undo(Store &out) {
    if (frames.empty()) {
        return false;
    }
    out = frames.back();
    frames.pop_back();
    return true;
}

int UndoStack::depth() const {
    return static_cast<int>(frames.size());
}

void UndoStack::clear() {
    frames.clear();
}
