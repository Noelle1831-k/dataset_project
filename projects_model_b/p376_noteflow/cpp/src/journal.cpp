#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const Registry &registry) {
    if (static_cast<int>(states.size()) >= limit) states.erase(states.begin());
    states.push_back(registry.snapshot());
}

int Journal::depth() const {
    return static_cast<int>(states.size());
}

optional<Registry> Journal::rollback(int count) {
    if (count < 0 || count > static_cast<int>(states.size())) {
        fail(Status::BadArg, "RANGE");
    }
    if (count == 0) return nullopt;
    size_t index = states.size() - static_cast<size_t>(count);
    Registry restored = states[index].snapshot();
    states.erase(states.begin() + static_cast<long>(index), states.end());
    return restored;
}
