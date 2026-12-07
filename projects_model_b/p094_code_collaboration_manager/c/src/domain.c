#include "common.h"

StatusCode dom_build(const char *id, const char *owner, int64_t lines, int64_t priority,
                     Workspace *out)
{
    if (lines < DOM_MIN_LINES || lines > DOM_MAX_LINES) {
        return ST_RANGE;
    }
    if (priority < DOM_MIN_PRIORITY || priority > DOM_MAX_PRIORITY) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    memcpy(out->id, id, strlen(id) + 1);
    memcpy(out->owner, owner, strlen(owner) + 1);
    out->lines = lines;
    out->priority = priority;
    out->reviewed = 0;
    out->conflicts = 0;
    out->rev = 1;
    memcpy(out->status, "OPEN", 5);
    return ST_OK;
}

int64_t dom_coverage_bp(const Workspace *workspace)
{
    if (workspace->lines <= 0) {
        return 0;
    }
    return (workspace->reviewed * 10000) / workspace->lines;
}

StatusCode dom_apply_review(const Workspace *workspace, int64_t amount, Workspace *out)
{
    if (workspace->lines == 0) {
        return ST_EMPTY;
    }
    if (strcmp(workspace->status, "MERGED") == 0) {
        return ST_BAD_STATUS;
    }
    *out = *workspace;
    out->reviewed = workspace->reviewed + amount;
    if (out->reviewed > workspace->lines) {
        out->reviewed = workspace->lines;
    }
    if (out->reviewed > 0) {
        memcpy(out->status, "REVIEW", 7);
    }
    out->rev = workspace->rev + 1;
    return ST_OK;
}

StatusCode dom_apply_conflict(const Workspace *workspace, int64_t delta, Workspace *out)
{
    if (strcmp(workspace->status, "MERGED") == 0) {
        return ST_BAD_STATUS;
    }
    int64_t conflicts = workspace->conflicts + delta;
    if (conflicts < 0 || conflicts > DOM_MAX_CONFLICTS) {
        return ST_RANGE;
    }
    *out = *workspace;
    out->conflicts = conflicts;
    out->rev = workspace->rev + 1;
    return ST_OK;
}

bool dom_mergeable(const Workspace *workspace)
{
    if (workspace->lines == 0 || workspace->conflicts != 0) {
        return false;
    }
    return workspace->reviewed >= workspace->lines;
}
