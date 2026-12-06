#include "app.hpp"

int History::depth() const {
    return static_cast<int>(snaps.size());
}

void History::push(Store &store) {
    if (snaps.size() >= static_cast<size_t>(MAX_HIST)) {
        snaps.erase(snaps.begin());
    }
    snaps.push_back(store.snapshot());
}

void History::drop() {
    if (!snaps.empty()) {
        snaps.pop_back();
    }
}

int History::undo(Store &store, int steps) {
    if (steps < 1 || steps > depth()) {
        return -1;
    }
    size_t index = snaps.size() - static_cast<size_t>(steps);
    std::map<std::string, Song> saved = snaps[index];
    while (snaps.size() > index) {
        snaps.pop_back();
    }
    store.restore(saved);
    return depth();
}

static bool allDigits(const std::string &text) {
    if (text.empty()) {
        return false;
    }
    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

Rows doUndo(Store &store, History &history, const Rows &args) {
    int steps = 1;
    if (args.size() == 1) {
        if (!allDigits(args[0])) {
            return Rows{"ERR NUM"};
        }
        long long parsed = 0;
        try {
            parsed = std::stoll(args[0]);
        } catch (const std::exception &) {
            return Rows{"ERR NUM"};
        }
        if (parsed < 1 || parsed > static_cast<long long>(MAX_HIST)) {
            return Rows{"ERR NUM"};
        }
        steps = static_cast<int>(parsed);
    } else if (args.size() != 0) {
        return Rows{"ERR ARGS"};
    }
    int left = history.undo(store, steps);
    if (left < 0) {
        return Rows{"ERR UNDO"};
    }
    return Rows{"OK UNDO " + std::to_string(steps) + " " + std::to_string(left)};
}
