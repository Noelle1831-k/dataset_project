#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const size_t MAX_SNAPSHOTS = 64;
}

namespace engine {

void Journal::clear() {
    states.clear();
}

size_t Journal::size() const {
    return states.size();
}

void Journal::push(const Registry &registry) {
    states.push_back(registry.snapshot());
    if (states.size() > MAX_SNAPSHOTS) {
        states.pop_front();
    }
}

int Journal::rollback(Registry &registry, int steps) {
    int actual = 0;
    while (actual < steps && !states.empty()) {
        registry.restore(states.back());
        states.pop_back();
        ++actual;
    }
    return actual;
}

}  // namespace engine
