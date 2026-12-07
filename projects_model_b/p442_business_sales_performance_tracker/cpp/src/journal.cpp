#include "common.hpp"
using namespace std;
using namespace engine;

void engine::Journal::checkpoint(const Registry& registry) {
    jrn_checkpoint(*this, registry);
}

size_t engine::Journal::depth() const {
    return states.size();
}

bool engine::Journal::can_rollback(size_t steps) const {
    return jrn_can_rollback(*this, steps);
}

bool engine::Journal::rollback(Registry& registry, size_t steps, size_t& remaining) {
    return jrn_rewind(registry, *this, steps, remaining);
}

void engine::jrn_checkpoint(Journal& journal, const Registry& registry) {
    journal.states.push_back(registry.snapshot());
}

bool engine::jrn_can_rollback(const Journal& journal, size_t steps) {
    return steps >= 1 && steps <= journal.states.size();
}

bool engine::jrn_rewind(Registry& registry, Journal& journal, size_t steps, size_t& remaining) {
    if (!jrn_can_rollback(journal, steps)) return false;
    for (size_t index = 0; index < steps; ++index) {
        State state = journal.states.back();
        journal.states.pop_back();
        registry.restore(state);
    }
    remaining = journal.states.size();
    return true;
}
