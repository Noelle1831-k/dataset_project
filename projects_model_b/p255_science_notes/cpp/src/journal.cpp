#include "common.hpp"
using namespace std;
using namespace engine;

size_t Journal::depth() const {
    return states.size();
}

bool Journal::empty() const {
    return states.empty();
}

void Journal::record(const Registry& repo) {
    if (states.size() >= limit) {
        states.pop_front();
    }
    states.push_back(repo);
}

size_t Journal::rollback(Registry& repo, size_t steps) {
    const size_t depth = this->depth();
    const size_t count = min(steps, depth);
    if (count == 0) {
        return 0;
    }
    repo = states[depth - count];
    for (size_t i = 0; i < count; ++i) {
        states.pop_back();
    }
    return count;
}
