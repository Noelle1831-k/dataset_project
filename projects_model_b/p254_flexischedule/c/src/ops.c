#include "common.h"

typedef struct {
    int start;
    int end;
} Interval;

static int compare_interval(const void *left, const void *right) {
    const Interval *a = (const Interval *)left;
    const Interval *b = (const Interval *)right;
    return (a->start > b->start) - (a->start < b->start);
}

static int find_slot(const Registry *registry, const Task *task, int ignore_id) {
    Interval busy[REG_MAX_TASKS];
    int busy_count = 0;
    for (int i = 0; i < registry->count; ++i) {
        const Task *other = &registry->items[i];
        if (other->id == ignore_id || !dom_occupies(other)) continue;
        if (dom_overlaps(task->window_start, task->window_end, other->slot_start,
                         dom_slot_end(other))) {
            busy[busy_count].start = other->slot_start;
            busy[busy_count].end = dom_slot_end(other);
            ++busy_count;
        }
    }
    qsort(busy, (size_t)busy_count, sizeof(Interval), compare_interval);
    int cursor = task->window_start;
    int limit = task->window_end - task->duration;
    for (int i = 0; i < busy_count; ++i) {
        if (busy[i].end <= cursor) continue;
        if (busy[i].start > cursor && cursor <= limit &&
            cursor + task->duration <= busy[i].start) return cursor;
        if (busy[i].end > cursor) cursor = busy[i].end;
    }
    return cursor <= limit ? cursor : -1;
}

static void set_error(Reply *reply, const char *code) {
    memset(reply, 0, sizeof(*reply));
    snprintf(reply->code, sizeof(reply->code), "%s", code);
    snprintf(reply->message, sizeof(reply->message), "ERR %s", code);
}

Reply ops_register(Registry *registry, Journal *journal, const Task *task) {
    Reply reply;
    memset(&reply, 0, sizeof(reply));
    if (reg_has(registry, task->id)) {
        set_error(&reply, "E_DUP");
        return reply;
    }
    int slot = find_slot(registry, task, -1);
    if (slot < 0) {
        set_error(&reply, "E_FULL");
        return reply;
    }
    Snapshot before = reg_snapshot(registry);
    Task stored = *task;
    stored.slot_start = slot;
    if (!reg_add(registry, &stored) || !jrn_record(journal, before)) {
        free(before.items);
        set_error(&reply, "E_FULL");
        return reply;
    }
    reply.ok = true;
    snprintf(reply.message, sizeof(reply.message), "OK REGISTER id=%d slot=%d-%d status=%s",
             stored.id, stored.slot_start, dom_slot_end(&stored), stored.status);
    return reply;
}

Reply ops_update(Registry *registry, Journal *journal, int id, const TaskPatch *patch) {
    Reply reply;
    memset(&reply, 0, sizeof(reply));
    Task *old = reg_get(registry, id);
    if (old == NULL) {
        set_error(&reply, "E_NOTFOUND");
        return reply;
    }
    Task candidate = *old;
    if (patch->has_title) memcpy(candidate.title, patch->title, DOM_TITLE);
    if (patch->has_priority) candidate.priority = patch->priority;
    if (patch->has_duration) candidate.duration = patch->duration;
    if (patch->has_window) {
        candidate.window_start = patch->window_start;
        candidate.window_end = patch->window_end;
    }
    if (patch->has_category) memcpy(candidate.category, patch->category, DOM_TOKEN);
    if (patch->has_status) memcpy(candidate.status, patch->status, DOM_TOKEN);
    if (candidate.duration > candidate.window_end - candidate.window_start) {
        set_error(&reply, "E_VALUE");
        return reply;
    }
    if (patch->has_duration || patch->has_window || patch->has_status) {
        int slot = find_slot(registry, &candidate, id);
        if (slot < 0) {
            set_error(&reply, "E_FULL");
            return reply;
        }
        candidate.slot_start = slot;
    }
    Snapshot before = reg_snapshot(registry);
    reg_replace(registry, &candidate);
    if (!jrn_record(journal, before)) {
        free(before.items);
        set_error(&reply, "E_FULL");
        return reply;
    }
    reply.ok = true;
    snprintf(reply.message, sizeof(reply.message), "OK UPDATE id=%d slot=%d-%d status=%s",
             id, candidate.slot_start, dom_slot_end(&candidate), candidate.status);
    return reply;
}

Reply ops_remove(Registry *registry, Journal *journal, int id) {
    Reply reply;
    memset(&reply, 0, sizeof(reply));
    if (!reg_has(registry, id)) {
        set_error(&reply, "E_NOTFOUND");
        return reply;
    }
    Snapshot before = reg_snapshot(registry);
    reg_remove(registry, id);
    if (!jrn_record(journal, before)) {
        free(before.items);
        set_error(&reply, "E_FULL");
        return reply;
    }
    reply.ok = true;
    snprintf(reply.message, sizeof(reply.message), "OK REMOVE id=%d remaining=%d",
             id, registry->count);
    return reply;
}
