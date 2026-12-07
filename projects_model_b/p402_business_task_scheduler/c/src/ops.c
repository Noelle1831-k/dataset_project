#include "common.h"

static const char *REGISTER_KEYS[] = {"id", "owner", "priority", "effort", "due"};
static const char *UPDATE_KEYS[] = {"id", "priority", "effort", "due", "progress"};
static const char *ASSIGN_KEYS[] = {"id", "owner"};
static const char *PROGRESS_KEYS[] = {"id", "delta"};

StatusCode ops_register(Registry *registry, Journal *journal, const Lexed *lexed, OpResult *result)
{
    const char *id_raw;
    const char *owner_raw;
    int64_t priority;
    int64_t effort;
    int64_t due;
    Task task;
    if (lex_require(lexed, REGISTER_KEYS, 5, REGISTER_KEYS, 5) != ST_OK) {
        return ST_BAD_ARG;
    }
    id_raw = lex_find(lexed, "id");
    owner_raw = lex_find(lexed, "owner");
    if (!lex_valid_word(id_raw, MAX_ID) || !lex_valid_word(owner_raw, MAX_OWNER) ||
        !lex_parse_int(lex_find(lexed, "priority"), 1, 5, &priority) ||
        !lex_parse_int(lex_find(lexed, "effort"), 15, 480, &effort) ||
        !lex_parse_int(lex_find(lexed, "due"), 1, 365, &due)) {
        return ST_RANGE;
    }
    if (reg_get(registry, id_raw) != NULL) {
        return ST_DUPLICATE;
    }
    if (!jrn_record(journal, "REGISTER", registry)) {
        return ST_EMPTY;
    }
    dom_make(&task, id_raw, owner_raw, (int)priority, (int)effort, (int)due);
    reg_add(registry, &task);
    snprintf(result->line, sizeof(result->line), "OK REGISTER id=%s status=PENDING", id_raw);
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal, const Lexed *lexed, OpResult *result)
{
    const char *id_raw;
    Task *task;
    Changes changes;
    bool any = false;
    bool parsed = true;
    memset(&changes, 0, sizeof(changes));
    if (lex_require(lexed, UPDATE_KEYS, 1, UPDATE_KEYS, 5) != ST_OK) {
        return ST_BAD_ARG;
    }
    id_raw = lex_find(lexed, "id");
    if (!lex_valid_word(id_raw, MAX_ID)) {
        return ST_RANGE;
    }
    if (lex_find(lexed, "priority") != NULL) {
        int64_t value;
        any = true;
        changes.has_priority = true;
        if (lex_parse_int(lex_find(lexed, "priority"), 1, 5, &value)) {
            changes.priority = (int)value;
        } else {
            parsed = false;
        }
    }
    if (lex_find(lexed, "effort") != NULL) {
        int64_t value;
        any = true;
        changes.has_effort = true;
        if (lex_parse_int(lex_find(lexed, "effort"), 15, 480, &value)) {
            changes.effort = (int)value;
        } else {
            parsed = false;
        }
    }
    if (lex_find(lexed, "due") != NULL) {
        int64_t value;
        any = true;
        changes.has_due = true;
        if (lex_parse_int(lex_find(lexed, "due"), 1, 365, &value)) {
            changes.due = (int)value;
        } else {
            parsed = false;
        }
    }
    if (lex_find(lexed, "progress") != NULL) {
        int64_t value;
        any = true;
        changes.has_progress = true;
        if (lex_parse_int(lex_find(lexed, "progress"), 0, 100, &value)) {
            changes.progress = (int)value;
        } else {
            parsed = false;
        }
    }
    if (!any) {
        return ST_BAD_ARG;
    }
    if (!parsed) {
        return ST_RANGE;
    }
    task = reg_get(registry, id_raw);
    if (task == NULL) {
        return ST_NOT_FOUND;
    }
    if (!jrn_record(journal, "UPDATE", registry)) {
        return ST_EMPTY;
    }
    if (!dom_update(task, &changes)) {
        return ST_RANGE;
    }
    snprintf(result->line, sizeof(result->line), "OK UPDATE id=%s status=%s progress=%d",
             id_raw, dom_status(task->progress), task->progress);
    return ST_OK;
}

StatusCode ops_assign(Registry *registry, Journal *journal, const Lexed *lexed, OpResult *result)
{
    const char *id_raw;
    const char *owner_raw;
    Task *task;
    if (lex_require(lexed, ASSIGN_KEYS, 2, ASSIGN_KEYS, 2) != ST_OK) {
        return ST_BAD_ARG;
    }
    id_raw = lex_find(lexed, "id");
    owner_raw = lex_find(lexed, "owner");
    if (!lex_valid_word(id_raw, MAX_ID) || !lex_valid_word(owner_raw, MAX_OWNER)) {
        return ST_RANGE;
    }
    task = reg_get(registry, id_raw);
    if (task == NULL) {
        return ST_NOT_FOUND;
    }
    if (!jrn_record(journal, "ASSIGN", registry)) {
        return ST_EMPTY;
    }
    strcpy(task->owner, owner_raw);
    snprintf(result->line, sizeof(result->line), "OK ASSIGN id=%s owner=%s", id_raw, owner_raw);
    return ST_OK;
}

StatusCode ops_progress(Registry *registry, Journal *journal, const Lexed *lexed, OpResult *result)
{
    const char *id_raw;
    int64_t delta;
    Task *task;
    int old_progress;
    int candidate;
    int applied;
    if (lex_require(lexed, PROGRESS_KEYS, 2, PROGRESS_KEYS, 2) != ST_OK) {
        return ST_BAD_ARG;
    }
    id_raw = lex_find(lexed, "id");
    if (!lex_valid_word(id_raw, MAX_ID) ||
        !lex_parse_int(lex_find(lexed, "delta"), -100, 100, &delta)) {
        return ST_RANGE;
    }
    task = reg_get(registry, id_raw);
    if (task == NULL) {
        return ST_NOT_FOUND;
    }
    if (!jrn_record(journal, "PROGRESS", registry)) {
        return ST_EMPTY;
    }
    old_progress = task->progress;
    candidate = old_progress + (int)delta;
    if (candidate < 0) candidate = 0;
    if (candidate > 100) candidate = 100;
    task->progress = candidate;
    applied = task->progress - old_progress;
    snprintf(result->line, sizeof(result->line),
             "OK PROGRESS id=%s progress=%d status=%s applied=%d",
             id_raw, task->progress, dom_status(task->progress), applied);
    return ST_OK;
}
