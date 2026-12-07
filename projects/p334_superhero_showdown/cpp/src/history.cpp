#include "app.hpp"

void history_clear(History &history) {
    history.stack.clear();
}

int history_depth(const History &history) {
    return static_cast<int>(history.stack.size());
}

void history_record(History &history, const Store &store) {
    if (history.stack.size() >= 512) {
        history.stack.erase(history.stack.begin());
    }
    history.stack.push_back(snapshot_store(store));
}

int history_undo(History &history, Store &store, int steps) {
    int available = static_cast<int>(history.stack.size());
    int wanted = std::min(steps, available);
    if (wanted <= 0) {
        return 0;
    }
    int target = available - wanted;
    std::vector<Hero> saved = history.stack[static_cast<std::size_t>(target)];
    restore_store(store, saved);
    history.stack.erase(history.stack.begin() + target, history.stack.end());
    return wanted;
}
