#include "app.hpp"

std::string apply_set(Store &store, History &hist, int r, int c, int value) {
    if (!store.initialized) {
        return "ERR NO_INIT";
    }
    if (!store.in_bounds(r, c)) {
        return "ERR RANGE";
    }
    if (store.path_contains(r, c)) {
        return "ERR IN_PATH";
    }
    if (value < 0 || value > store.target) {
        return "ERR RANGE";
    }
    int old_value = store.get(r, c);
    if (value == 0 && old_value == 0) {
        return "ERR NOT_FOUND";
    }
    if (!hist.can_push()) {
        return "ERR HISTORY_FULL";
    }
    store.put(r, c, value);
    hist.record_set(r, c, old_value);
    return "";
}

std::string apply_step(Store &store, History &hist, int r, int c) {
    if (!store.initialized) {
        return "ERR NO_INIT";
    }
    if (!store.in_bounds(r, c)) {
        return "ERR RANGE";
    }
    if (static_cast<int>(store.path.size()) >= store.target) {
        return "ERR COMPLETE";
    }
    int value = store.get(r, c);
    if (value == 0) {
        return "ERR NOT_FOUND";
    }
    if (store.path.empty()) {
        if (value != 1) {
            return "ERR INVALID_MOVE";
        }
    } else {
        Pos last = store.path.back();
        int distance = std::abs(last.r - r) + std::abs(last.c - c);
        int expected = store.get(last.r, last.c) + 1;
        if (distance != 1 || value != expected) {
            return "ERR INVALID_MOVE";
        }
    }
    if (!hist.can_push()) {
        return "ERR HISTORY_FULL";
    }
    if (!store.push_path(r, c)) {
        return "ERR PATH_FULL";
    }
    hist.record_step(r, c, value);
    return "";
}
