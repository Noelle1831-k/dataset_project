#include "app.hpp"

bool history_can_undo(const Store &store) {
    return !store.history.empty();
}

std::string history_undo(Store &store) {
    if (!history_can_undo(store)) {
        return "ERR NO_UNDO";
    }
    int restored = store_restore(store);
    return "OK UNDO " + std::to_string(restored);
}

std::string history_label(const Store &store) {
    if (!history_can_undo(store)) {
        return "EMPTY";
    }
    return "DEPTH" + std::to_string(store.history.size());
}

int history_depth(const Store &store) {
    return static_cast<int>(store.history.size());
}

int history_peek_size(const Store &store) {
    if (!history_can_undo(store)) {
        return 0;
    }
    return static_cast<int>(store.history.back().size());
}
