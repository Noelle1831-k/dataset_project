#include "app.hpp"

int History::depth() const
{
    return static_cast<int>(frames.size());
}

void History::record(const Store &storeObj)
{
    std::vector<Task> frame = storeObj.snapshot();
    frames.push_back(frame);
    if (static_cast<int>(frames.size()) > MAX_HISTORY) {
        frames.erase(frames.begin());
    }
}

void History::discard()
{
    if (!frames.empty()) {
        frames.pop_back();
    }
}

int History::undo(Store &storeObj)
{
    if (frames.empty()) {
        return -1;
    }
    std::vector<Task> frame = frames.back();
    frames.pop_back();
    storeObj.restore(frame);
    return static_cast<int>(frames.size());
}

void History::reset()
{
    frames.clear();
}
