#include "common.hpp"

using namespace std;
using namespace engine;

size_t Journal::depth(const string& id) const {
    auto entry = stacks.find(id);
    return entry == stacks.end() ? 0 : entry->second.size();
}

void Journal::record(const Image& image) {
    deque<Image>& stack = stacks[image.id];
    stack.push_back(image);
    if (stack.size() > static_cast<size_t>(MAX_DEPTH)) {
        stack.pop_front();
    }
}

bool Journal::take(const string& id, int steps, Image& snapshot) {
    auto entry = stacks.find(id);
    if (entry == stacks.end() || steps < 1) {
        return false;
    }
    deque<Image>& stack = entry->second;
    if (static_cast<size_t>(steps) > stack.size()) {
        return false;
    }
    const size_t index = stack.size() - static_cast<size_t>(steps);
    snapshot = stack[index];
    stack.erase(stack.begin() + static_cast<ptrdiff_t>(index), stack.end());
    return true;
}

void Journal::discard(const string& id) {
    stacks.erase(id);
}
