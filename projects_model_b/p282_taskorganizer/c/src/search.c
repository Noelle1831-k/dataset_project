#include "common.h"

static StatusCode number_arg(const Line *line, const char *key, int lo, int hi, int fallback, int *out, const char **err) {
    const char *value = lex_find(line, key);
    if (value == NULL) { *out = fallback; return ST_OK; }
    return lex_int(value, lo, hi, out, err);
}

static int comes_before(const Task *a, const Task *b, const char *order) {
    if (strcmp(order, "score") == 0 && dom_score(a) != dom_score(b)) return dom_score(a) > dom_score(b);
    if (strcmp(order, "pri") == 0 && a->pri != b->pri) return a->pri < b->pri;
    if (strcmp(order, "start") == 0 && a->start != b->start) return a->start < b->start;
    if (strcmp(order, "id") == 0 && strcmp(a->id, b->id) != 0) return strcmp(a->id, b->id) < 0;
    if (strcmp(order, "id") != 0 && a->start != b->start) return a->start < b->start;
    return strcmp(a->id, b->id) < 0;
}

static void sort_tasks(Task *tasks, int count, const char *order) {
    int i;
    for (i = 1; i < count; i++) {
        Task value = tasks[i];
        int j = i - 1;
        while (j >= 0 && comes_before(&value, &tasks[j], order)) {
            tasks[j + 1] = tasks[j];
            j--;
        }
        tasks[j + 1] = value;
    }
}

StatusCode srch_filter(const Registry *reg, const Line *line, OutList *out, const char **err) {
    Task picked[MAX_TASKS];
    int count = 0;
    int pri_min, pri_max, start_from, start_to, limit;
    const char *order, *status;
    if (lex_ensure(line, "status pri_min pri_max start_from start_to sort limit", "", err) != ST_OK) return ST_BAD_ARG;
    if (number_arg(line, "pri_min", 1, 5, 1, &pri_min, err) != ST_OK ||
        number_arg(line, "pri_max", 1, 5, 5, &pri_max, err) != ST_OK ||
        number_arg(line, "start_from", 0, 1000, 0, &start_from, err) != ST_OK ||
        number_arg(line, "start_to", 0, 1000, 1000, &start_to, err) != ST_OK ||
        number_arg(line, "limit", 1, 20, 10, &limit, err) != ST_OK) return ST_BAD_ARG;
    order = lex_find(line, "sort");
    if (order == NULL) order = "score";
    if (strcmp(order, "score") && strcmp(order, "start") && strcmp(order, "pri") && strcmp(order, "id")) { *err = "SYNTAX"; return ST_BAD_ARG; }
    status = lex_find(line, "status");
    if (status != NULL && strcmp(status, "pending") && strcmp(status, "done")) { *err = "SYNTAX"; return ST_BAD_ARG; }
    if (pri_min > pri_max || start_from > start_to) { *err = "RANGE"; return ST_BAD_ARG; }
    for (int i = 0; i < reg->count; i++) {
        const Task *task = &reg->items[i];
        if (task->pri < pri_min || task->pri > pri_max) continue;
        if (task->start < start_from || task->start > start_to) continue;
        if (status != NULL && strcmp(status, "pending") == 0 && task->done) continue;
        if (status != NULL && strcmp(status, "done") == 0 && !task->done) continue;
        picked[count++] = *task;
    }
    sort_tasks(picked, count, order);
    if (count > limit) count = limit;
    out->count = 1;
    snprintf(out->rows[0], OUT_WIDTH, "RESULT count=%d", count);
    for (int i = 0; i < count; i++) met_task_line(&picked[i], out->rows[out->count++], OUT_WIDTH);
    *err = NULL;
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *reg, const Line *line, OutList *out, const char **err) {
    Task picked[MAX_TASKS];
    int count = 0;
    int limit;
    if (lex_ensure(line, "limit", "", err) != ST_OK) return ST_BAD_ARG;
    if (number_arg(line, "limit", 1, 20, 10, &limit, err) != ST_OK) return ST_BAD_ARG;
    for (int i = 0; i < reg->count; i++) {
        if (!reg->items[i].done) picked[count++] = reg->items[i];
    }
    sort_tasks(picked, count, "score");
    if (count > limit) count = limit;
    out->count = 1;
    snprintf(out->rows[0], OUT_WIDTH, "LEADERBOARD count=%d", count);
    for (int i = 0; i < count; i++) {
        snprintf(out->rows[out->count++], OUT_WIDTH, "RANK n=%d id=%s score=%d", i + 1, picked[i].id, dom_score(&picked[i]));
    }
    *err = NULL;
    return ST_OK;
}
