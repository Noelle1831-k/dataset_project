#include "common.hpp"

namespace engine {
using namespace std;

void jrn_capture(Journal &journal, Registry &registry) {
    // Record the pre-mutation state; the oldest entry ages out when full.
    if (journal.snaps.size() >= MAX_JOURNAL) {
        journal.snaps.pop_front();
    }
    journal.snaps.push_back(registry);
}

size_t jrn_depth(const Journal &journal) {
    return journal.snaps.size();
}

bool jrn_can_replay(const Journal &journal, i64 steps) {
    return steps >= 1 && static_cast<size_t>(steps) <= journal.snaps.size();
}

size_t jrn_rollback(Journal &journal, Registry &registry, i64 steps, bool &ok) {
    // Restore the snapshot that precedes the last `steps` mutations.
    size_t stored = journal.snaps.size();
    if (steps < 1 || static_cast<size_t>(steps) > stored) {
        ok = false;
        return 0;
    }
    size_t target = stored - static_cast<size_t>(steps);
    registry = journal.snaps[target];
    journal.snaps.resize(target);
    ok = true;
    return target;
}

}  // namespace engine
