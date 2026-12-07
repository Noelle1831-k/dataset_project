#include "common.hpp"

using namespace std;

namespace engine {

static const size_t kMaxSnapshots = 256;

void jrn_clear(Journal &journal) {
    journal.frames.clear();
}

size_t jrn_depth(const Journal &journal) {
    return journal.frames.size();
}

void jrn_record(Journal &journal, const Registry &registry) {
    journal.frames.push_back(reg_snapshot(registry));
    while (journal.frames.size() > kMaxSnapshots) {
        journal.frames.pop_front();
    }
}

Status jrn_rollback(Journal &journal, Registry &registry, i64 steps,
                    i64 &restored) {
    if (steps < 1 || steps > 12) return Status::BadArg;
    if (static_cast<size_t>(steps) > journal.frames.size()) {
        return Status::NotFound;
    }
    restored = 0;
    while (restored < steps) {
        Snapshot state = journal.frames.back();
        journal.frames.pop_back();
        reg_restore(registry, state);
        ++restored;
    }
    return Status::Ok;
}

i64 jrn_usage(const Journal &journal) {
    i64 total = 0;
    for (const Snapshot &frame : journal.frames) {
        if (frame.initialized) ++total;
    }
    return total;
}

}  // namespace engine
