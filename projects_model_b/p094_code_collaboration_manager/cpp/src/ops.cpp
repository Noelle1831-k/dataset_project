#include "common.hpp"

using namespace std;

namespace engine {

const Workspace& OperationEngine::lookup(const string& eid) const {
    if (!registry.has(eid)) {
        throw EngineError(Status::NotFound);
    }
    return registry.get(eid);
}

Workspace OperationEngine::create(const string& eid, const string& owner, i64 lines, i64 priority) {
    if (registry.has(eid)) {
        throw EngineError(Status::Dup);
    }
    Workspace workspace = buildWorkspace(eid, owner, lines, priority);
    journal.record("CREATE", eid, nullptr);
    registry.add(workspace);
    return workspace;
}

Workspace OperationEngine::review(const string& eid, i64 amount) {
    Workspace current = lookup(eid);
    Workspace updated = applyReview(current, amount);
    journal.record("REVIEW", eid, &current);
    registry.put(updated);
    return updated;
}

Workspace OperationEngine::conflict(const string& eid, i64 delta) {
    Workspace current = lookup(eid);
    Workspace updated = applyConflict(current, delta);
    journal.record("CONFLICT", eid, &current);
    registry.put(updated);
    return updated;
}

Workspace OperationEngine::merge(const string& eid) {
    Workspace current = lookup(eid);
    if (current.status == STATUS_MERGED) {
        throw EngineError(Status::BadState);
    }
    if (current.lines == 0) {
        throw EngineError(Status::Empty);
    }
    if (!mergeable(current)) {
        throw EngineError(Status::Policy);
    }
    Workspace updated = current;
    updated.status = STATUS_MERGED;
    updated.rev = current.rev + 1;
    journal.record("MERGE", eid, &current);
    registry.put(updated);
    return updated;
}

i64 OperationEngine::rollback(i64 steps) {
    if (steps < 1 || steps > static_cast<i64>(journal.size())) {
        throw EngineError(Status::Range);
    }
    i64 restored = 0;
    for (i64 index = 0; index < steps; ++index) {
        JournalEntry entry;
        if (!journal.pop(entry)) {
            break;
        }
        if (!entry.hasPrev) {
            registry.remove(entry.eid);
        } else {
            registry.put(entry.prev);
        }
        restored += 1;
    }
    return restored;
}

}  // namespace engine
