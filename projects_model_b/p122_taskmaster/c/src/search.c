#include "common.h"

static StatusCode append_line(char *out, size_t capacity, size_t *used, const char *line) {
    size_t length = strlen(line);
    if (*used + length + 2 > capacity) return ST_LIMIT;
    out[*used] = '\n';
    memcpy(out + *used + 1, line, length + 1);
    *used += length + 1;
    return ST_OK;
}

static int compare_filter(const void *left, const void *right) {
    const Task *a = *(const Task *const *)left;
    const Task *b = *(const Task *const *)right;
    if (a->pri != b->pri) return a->pri > b->pri ? -1 : 1;
    if (a->slot != b->slot) return a->slot < b->slot ? -1 : 1;
    if (a->id != b->id) return a->id < b->id ? -1 : 1;
    return 0;
}

StatusCode srch_filter(Registry *repo, const Token *token, char *out, size_t capacity) {
    const char *allowed[] = {"status", "pri", "tag", "min_dur", "max_dur"};
    if (lex_require(token, allowed, 5, 0) != ST_OK) return ST_BAD_ARG;
    char status[TM_STATUS] = "";
    const char *raw_status = lex_get(token, "status");
    if (raw_status != NULL) {
        strncpy(status, raw_status, sizeof(status) - 1);
        lex_lower(status);
        if (strcmp(status, "pending") != 0 && strcmp(status, "done") != 0) return ST_BAD_ARG;
    }
    bool has_pri = lex_get(token, "pri") != NULL;
    int64_t pri = 0;
    if (has_pri && lex_parse_uint(lex_get(token, "pri"), 1, 5, &pri) != ST_OK) return ST_BAD_ARG;
    bool has_tag = lex_get(token, "tag") != NULL;
    char tag[TM_TAG] = "";
    if (has_tag && lex_clean(lex_get(token, "tag"), 16, tag, sizeof(tag)) != ST_OK) return ST_BAD_ARG;
    int64_t low = 1;
    int64_t high = 1440;
    if (lex_get(token, "min_dur") != NULL &&
        lex_parse_uint(lex_get(token, "min_dur"), 1, 1440, &low) != ST_OK) return ST_BAD_ARG;
    if (lex_get(token, "max_dur") != NULL &&
        lex_parse_uint(lex_get(token, "max_dur"), 1, 1440, &high) != ST_OK) return ST_BAD_ARG;
    if (low > high) return ST_BAD_ARG;
    const Task *selected[TM_MAX_TASKS];
    int count = 0;
    int64_t total = 0;
    for (int index = 0; index < repo->count; index += 1) {
        const Task *task = &repo->tasks[index];
        if (status[0] != '\0' && strcmp(task->status, status) != 0) continue;
        if (has_pri && task->pri != pri) continue;
        if (has_tag && strcmp(task->tag, tag) != 0) continue;
        if (task->duration < low || task->duration > high) continue;
        selected[count++] = task;
        total += task->duration;
    }
    qsort(selected, (size_t)count, sizeof(selected[0]), compare_filter);
    int written = snprintf(out, capacity, "FILTER count=%d total=%" PRId64, count, total);
    if (written < 0 || (size_t)written >= capacity) return ST_LIMIT;
    size_t used = (size_t)written;
    for (int index = 0; index < count; index += 1) {
        char line[192];
        if (dom_line(selected[index], line, sizeof(line)) != ST_OK) return ST_LIMIT;
        if (append_line(out, capacity, &used, line) != ST_OK) return ST_LIMIT;
    }
    return ST_OK;
}

typedef struct {
    int64_t start;
    int64_t end;
} Span;

typedef struct {
    int64_t start;
    int64_t end;
    int64_t id;
    int64_t pri;
} PlanRow;

static int compare_pending(const void *left, const void *right) {
    const Task *a = *(const Task *const *)left;
    const Task *b = *(const Task *const *)right;
    if (a->pri != b->pri) return a->pri > b->pri ? -1 : 1;
    if (a->duration != b->duration) return a->duration < b->duration ? -1 : 1;
    if (a->slot != b->slot) return a->slot < b->slot ? -1 : 1;
    if (a->id != b->id) return a->id < b->id ? -1 : 1;
    return 0;
}

static int compare_span(const void *left, const void *right) {
    const Span *a = (const Span *)left;
    const Span *b = (const Span *)right;
    return a->start < b->start ? -1 : (a->start > b->start ? 1 : 0);
}

static int compare_plan(const void *left, const void *right) {
    const PlanRow *a = (const PlanRow *)left;
    const PlanRow *b = (const PlanRow *)right;
    if (a->start != b->start) return a->start < b->start ? -1 : 1;
    return a->id < b->id ? -1 : (a->id > b->id ? 1 : 0);
}

static int64_t earliest_fit(const Span *spans, int count, int64_t duration) {
    int64_t cursor = 0;
    for (int index = 0; index < count; index += 1) {
        if (spans[index].start - cursor >= duration) return cursor;
        if (spans[index].end > cursor) cursor = spans[index].end;
    }
    return 1440 - cursor >= duration ? cursor : -1;
}

StatusCode srch_schedule(Registry *repo, const Token *token, char *out, size_t capacity) {
    if (lex_require(token, (const char *const[]){NULL}, 0, 0) != ST_OK) return ST_BAD_ARG;
    const Task *pending[TM_MAX_TASKS];
    int count = 0;
    for (int index = 0; index < repo->count; index += 1) {
        if (strcmp(repo->tasks[index].status, "pending") == 0) {
            pending[count++] = &repo->tasks[index];
        }
    }
    qsort(pending, (size_t)count, sizeof(pending[0]), compare_pending);
    Span occupied[TM_MAX_TASKS];
    PlanRow plan[TM_MAX_TASKS];
    int occ_count = 0;
    int plan_count = 0;
    int64_t unplaced = 0;
    for (int index = 0; index < count; index += 1) {
        int64_t start = earliest_fit(occupied, occ_count, pending[index]->duration);
        if (start < 0) {
            unplaced += 1;
            continue;
        }
        int64_t end = start + pending[index]->duration;
        occupied[occ_count].start = start;
        occupied[occ_count].end = end;
        occ_count += 1;
        qsort(occupied, (size_t)occ_count, sizeof(occupied[0]), compare_span);
        plan[plan_count].start = start;
        plan[plan_count].end = end;
        plan[plan_count].id = pending[index]->id;
        plan[plan_count].pri = pending[index]->pri;
        plan_count += 1;
    }
    qsort(plan, (size_t)plan_count, sizeof(plan[0]), compare_plan);
    int64_t makespan = plan_count == 0 ? 0 : plan[plan_count - 1].end;
    int written = snprintf(out, capacity, "PLAN placed=%d unplaced=%" PRId64
                           " makespan=%" PRId64, plan_count, unplaced, makespan);
    if (written < 0 || (size_t)written >= capacity) return ST_LIMIT;
    size_t used = (size_t)written;
    for (int index = 0; index < plan_count; index += 1) {
        char line[128];
        snprintf(line, sizeof(line), "SLOT start=%" PRId64 " end=%" PRId64
                 " id=%" PRId64 " pri=%" PRId64, plan[index].start, plan[index].end,
                 plan[index].id, plan[index].pri);
        if (append_line(out, capacity, &used, line) != ST_OK) return ST_LIMIT;
    }
    return ST_OK;
}
