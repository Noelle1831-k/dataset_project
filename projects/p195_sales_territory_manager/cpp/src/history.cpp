#include "app.hpp"

namespace hist {

void push(History &h, const Snapshot &snap) {
    h.stack.push_back(snap);
    while (h.stack.size() > HISTORY_LIMIT) {
        h.stack.erase(h.stack.begin());
    }
}

std::size_t depth(const History &h) {
    return h.stack.size();
}

bool undo(History &h, Store &st, long long count, long long &replayed) {
    if (count <= 0) {
        return false;
    }
    std::size_t need = static_cast<std::size_t>(count);
    if (need > h.stack.size()) {
        return false;
    }
    std::size_t target = h.stack.size() - need;
    Snapshot snap = h.stack[target];
    h.stack.erase(h.stack.begin() + static_cast<long>(target), h.stack.end());
    store::restore(st, snap);
    replayed = count;
    return true;
}

void reset(History &h) {
    h.stack.clear();
}

}
