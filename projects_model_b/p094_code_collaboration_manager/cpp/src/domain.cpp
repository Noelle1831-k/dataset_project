#include "common.hpp"

using namespace std;

namespace engine {

Workspace buildWorkspace(const string& eid, const string& owner, i64 lines, i64 priority) {
    if (lines < MIN_LINES || lines > MAX_LINES) {
        throw EngineError(Status::Range);
    }
    if (priority < MIN_PRIORITY || priority > MAX_PRIORITY) {
        throw EngineError(Status::Arg);
    }
    Workspace workspace;
    workspace.eid = eid;
    workspace.owner = owner;
    workspace.lines = lines;
    workspace.priority = priority;
    return workspace;
}

i64 coverageBp(const Workspace& workspace) {
    if (workspace.lines <= 0) {
        return 0;
    }
    return (workspace.reviewed * 10000) / workspace.lines;
}

Workspace applyReview(const Workspace& workspace, i64 amount) {
    if (workspace.lines == 0) {
        throw EngineError(Status::Empty);
    }
    if (workspace.status == STATUS_MERGED) {
        throw EngineError(Status::BadState);
    }
    Workspace updated = workspace;
    updated.reviewed = workspace.reviewed + amount;
    if (updated.reviewed > workspace.lines) {
        updated.reviewed = workspace.lines;
    }
    if (updated.reviewed > 0) {
        updated.status = STATUS_REVIEW;
    }
    updated.rev = workspace.rev + 1;
    return updated;
}

Workspace applyConflict(const Workspace& workspace, i64 delta) {
    if (workspace.status == STATUS_MERGED) {
        throw EngineError(Status::BadState);
    }
    const i64 conflicts = workspace.conflicts + delta;
    if (conflicts < 0 || conflicts > MAX_CONFLICTS) {
        throw EngineError(Status::Range);
    }
    Workspace updated = workspace;
    updated.conflicts = conflicts;
    updated.rev = workspace.rev + 1;
    return updated;
}

bool mergeable(const Workspace& workspace) {
    if (workspace.lines == 0 || workspace.conflicts != 0) {
        return false;
    }
    return workspace.reviewed >= workspace.lines;
}

}  // namespace engine
