#include "app.hpp"

History::History()
{
    limit = 64;
}

void History::record(const Store &store)
{
    frames.push_back(store.snapshot());
    while (static_cast<int>(frames.size()) > limit) {
        frames.erase(frames.begin());
    }
}

bool History::rollback(Store &store)
{
    if (frames.empty()) {
        return false;
    }
    Snapshot snap = frames.back();
    frames.pop_back();
    store.restore(snap);
    return true;
}

int History::depth() const
{
    return static_cast<int>(frames.size());
}

void History::clear()
{
    frames.clear();
}
