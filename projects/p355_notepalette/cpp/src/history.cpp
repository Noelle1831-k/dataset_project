#include "app.hpp"

static const int kStackLimit = 240;

int History::depth() const {
    return static_cast<int>(frames.size());
}

void History::commit(const Store &snap) {
    frames.push_back(snap);
    while (static_cast<int>(frames.size()) > kStackLimit) {
        frames.erase(frames.begin());
    }
}

int History::revert(Store &store, int want) {
    int taken = 0;
    bool have_target = false;
    Store target;
    while (taken < want && !frames.empty()) {
        target = frames.back();
        frames.pop_back();
        taken += 1;
        have_target = true;
    }
    if (!have_target) {
        return 0;
    }
    store.restore(target);
    return taken;
}

bool hist_handle(Store &store, History &history,
                 const std::vector<std::string> &toks, std::string &line) {
    if (!arity(static_cast<int>(toks.size()), 0, 1)) {
        line = "ERR ARGS";
        return false;
    }
    int want = 1;
    if (toks.size() == 2) {
        if (!parse_uint(toks[1], 1, kStackLimit, want)) {
            line = "ERR ARGS";
            return false;
        }
    }
    if (history.frames.empty()) {
        line = "ERR UNDO";
        return false;
    }
    int done = history.revert(store, want);
    line = "OK UNDO " + std::to_string(done);
    return true;
}
