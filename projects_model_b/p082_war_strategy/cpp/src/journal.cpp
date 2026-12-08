#include "common.hpp"

using namespace std;

namespace engine {

void Journal::capture(const Registry &registry, i64 currentTurn) {
    JournalFrame frame;
    frame.turn = currentTurn;
    frame.items = registry.allItems();
    frames.push_back(frame);
    while (frames.size() > capacity) {
        frames.pop_front();
    }
}

bool Journal::undo(const map<string, string> &args, JournalFrame &restored) {
    const i64 n = optionalInt(args, "n", 1, 1, 1000);
    if (static_cast<size_t>(n) > frames.size()) {
        return false;
    }
    for (i64 count = 0; count < n; ++count) {
        restored = frames.back();
        frames.pop_back();
    }
    return true;
}

void Journal::clear() {
    frames.clear();
}

size_t Journal::size() const {
    return frames.size();
}

}  // namespace engine
