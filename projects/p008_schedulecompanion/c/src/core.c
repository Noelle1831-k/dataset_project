#include "core.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

int parse_int(const char *token, int *value) {
    int start = 0;
    int i;
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    if (token[0] == '-' || token[0] == '+') {
        if (token[1] == '\0') {
            return 0;
        }
        start = 1;
    }
    for (i = start; token[i] != '\0'; i++) {
        if (token[i] < '0' || token[i] > '9') {
            return 0;
        }
    }
    *value = (int)strtol(token, NULL, 10);
    return 1;
}

int is_status_name(const char *name) {
    return strcmp(name, "plan") == 0 || strcmp(name, "active") == 0 ||
           strcmp(name, "progressing") == 0 || strcmp(name, "done") == 0;
}

int is_field_name(const char *name) {
    return strcmp(name, "title") == 0 || strcmp(name, "priority") == 0 ||
           strcmp(name, "duration") == 0 || strcmp(name, "slot") == 0 ||
           strcmp(name, "progress") == 0;
}

void fmt2(double value, char *buf, int size) {
    double v = fabs(value) < 1e-9 ? 0.0 : value;
    snprintf(buf, size, "%.2f", v);
}

int split_tokens(char *line, TokenList *out) {
    char *p = line;
    int n = 0;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
            p++;
        }
        if (*p == '\0' || n >= MAX_TOKENS) {
            break;
        }
        out->tokens[n][0] = '\0';
        int len = 0;
        while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
            if (len < TITLE_LEN - 1) {
                out->tokens[n][len] = *p;
                len++;
            }
            p++;
        }
        out->tokens[n][len] = '\0';
        n += 1;
    }
    out->count = n;
    return n;
}

void history_init(History *h) {
    h->count = 0;
    h->head = 0;
}

void history_push(History *h, const Store *s, const char *op) {
    if (h->count == MAX_HISTORY) {
        h->head = (h->head + 1) % MAX_HISTORY;
        h->count -= 1;
    }
    int slot = (h->head + h->count) % MAX_HISTORY;
    Snapshot *entry = &h->entries[slot];
    snprintf(entry->op, sizeof(entry->op), "%s", op);
    entry->count = s->count;
    int i;
    for (i = 0; i < s->count; i++) {
        entry->tasks[i] = s->tasks[i];
    }
    h->count += 1;
}

int history_pop(History *h, Store *s, char *op, int opsize) {
    if (h->count == 0) {
        return 0;
    }
    int slot = (h->head + h->count - 1) % MAX_HISTORY;
    snprintf(op, opsize, "%s", h->entries[slot].op);
    s->count = h->entries[slot].count;
    int i;
    for (i = 0; i < s->count; i++) {
        s->tasks[i] = h->entries[slot].tasks[i];
    }
    h->count -= 1;
    return 1;
}

int store_find(const Store *s, int id) {
    int i;
    for (i = 0; i < s->count; i++) {
        if (s->tasks[i].id == id) {
            return i;
        }
    }
    return -1;
}

int store_free_slot(const Store *s, int idx, int start) {
    int i;
    const Task *task = &s->tasks[idx];
    for (i = 0; i < s->count; i++) {
        const Task *other = &s->tasks[i];
        if (i == idx || other->slot <= 0) {
            continue;
        }
        if (start < task_end(other) && other->slot < start + task->duration) {
            return start + 1;
        }
    }
    return start;
}

int store_sorted(const Store *s, Task **out) {
    int i;
    for (i = 0; i < s->count; i++) {
        out[i] = &s->tasks[i];
    }
    sort_tasks(out, s->count, compare_id);
    return s->count;
}

static void cmd_add(Store *s, History *h, const TokenList *tl) {
    int id = 0;
    int p = 0;
    int d = 0;
    if (tl->count != 5) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_int(tl->tokens[1], &id) || id <= 0) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (store_find(s, id) >= 0) {
        printf("ERR DUP_ID\n");
        return;
    }
    if (!parse_int(tl->tokens[3], &p) || !parse_int(tl->tokens[4], &d)) {
        printf("ERR BAD_INT\n");
        return;
    }
    if (p < 0 || p > 10 || d < 1 || d > 480) {
        printf("ERR RANGE\n");
        return;
    }
    if (s->count >= MAX_TASKS) {
        printf("ERR FULL\n");
        return;
    }
    history_push(h, s, "ADD");
    Task *t = &s->tasks[s->count];
    t->id = id;
    snprintf(t->title, sizeof(t->title), "%s", tl->tokens[2]);
    t->priority = p;
    t->duration = d;
    t->slot = 0;
    t->progress = 0;
    s->count += 1;
    printf("OK ADD %d %d %d\n", id, p, d);
}

static void cmd_set(Store *s, History *h, const TokenList *tl) {
    int id = 0;
    int num = 0;
    int lo = 0;
    int hi = 10;
    if (tl->count != 4) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_int(tl->tokens[1], &id) || id <= 0) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (!is_field_name(tl->tokens[2])) {
        printf("ERR FIELD\n");
        return;
    }
    int idx = store_find(s, id);
    if (idx < 0) {
        printf("ERR NO_ID\n");
        return;
    }
    Task *task = &s->tasks[idx];
    if (strcmp(tl->tokens[2], "title") == 0) {
        history_push(h, s, "SET");
        snprintf(task->title, sizeof(task->title), "%s", tl->tokens[3]);
        printf("OK SET %d title %s\n", id, tl->tokens[3]);
        return;
    }
    if (!parse_int(tl->tokens[3], &num)) {
        printf("ERR BAD_INT\n");
        return;
    }
    if (strcmp(tl->tokens[2], "duration") == 0) {
        lo = 1;
        hi = 480;
    } else if (strcmp(tl->tokens[2], "slot") == 0) {
        lo = 0;
        hi = DAY_MINUTES;
    } else if (strcmp(tl->tokens[2], "progress") == 0) {
        lo = 0;
        hi = 100;
    }
    if (num < lo || num > hi) {
        printf("ERR RANGE\n");
        return;
    }
    if (strcmp(tl->tokens[2], "slot") == 0 && num > 0) {
        num = store_free_slot(s, idx, num);
    }
    history_push(h, s, "SET");
    if (strcmp(tl->tokens[2], "priority") == 0) {
        task->priority = num;
    } else if (strcmp(tl->tokens[2], "duration") == 0) {
        task->duration = num;
    } else if (strcmp(tl->tokens[2], "slot") == 0) {
        task->slot = num;
    } else {
        task->progress = num;
    }
    printf("OK SET %d %s %d\n", id, tl->tokens[2], num);
}

static void cmd_del(Store *s, History *h, const TokenList *tl) {
    int id = 0;
    if (tl->count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_int(tl->tokens[1], &id) || id <= 0) {
        printf("ERR BAD_ID\n");
        return;
    }
    int idx = store_find(s, id);
    if (idx < 0) {
        printf("ERR NO_ID\n");
        return;
    }
    history_push(h, s, "DEL");
    for (int i = idx; i + 1 < s->count; i++) {
        s->tasks[i] = s->tasks[i + 1];
    }
    s->count -= 1;
    printf("OK DEL %d\n", id);
}

static void cmd_alloc(Store *s, History *h, const TokenList *tl) {
    Task *ordered[MAX_TASKS];
    Task *pending[MAX_TASKS];
    Task *assigned[MAX_TASKS];
    Interval iv[MAX_TASKS];
    int ivn = 0;
    int pn = 0;
    int an = 0;
    int cursor = 0;
    int i;
    if (tl->count != 1) {
        printf("ERR ARGS\n");
        return;
    }
    history_push(h, s, "ALLOC");
    int n = store_sorted(s, ordered);
    for (i = 0; i < n; i++) {
        if (ordered[i]->slot > 0) {
            iv[ivn].a = ordered[i]->slot;
            iv[ivn].b = task_end(ordered[i]);
            ivn += 1;
        } else {
            pending[pn] = ordered[i];
            pn += 1;
        }
    }
    an = greedy_allocate(pending, pn, iv, &ivn, &cursor, assigned);
    sort_tasks(assigned, an, compare_id);
    for (i = 0; i < an; i++) {
        printf("ALLOC %d %d %d\n", assigned[i]->id, assigned[i]->slot, task_end(assigned[i]));
    }
    printf("ALLOC_DONE %d %d\n", an, cursor);
}

static void cmd_progress(Store *s, History *h, const TokenList *tl) {
    int id = 0;
    int delta = 0;
    if (tl->count != 3) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_int(tl->tokens[1], &id) || !parse_int(tl->tokens[2], &delta)) {
        printf("ERR BAD_INT\n");
        return;
    }
    if (id <= 0) {
        printf("ERR BAD_ID\n");
        return;
    }
    int idx = store_find(s, id);
    if (idx < 0) {
        printf("ERR NO_ID\n");
        return;
    }
    history_push(h, s, "PROGRESS");
    Task *task = &s->tasks[idx];
    int value = task->progress + delta;
    if (value > 100) {
        value = 100;
    } else if (value < 0) {
        value = 0;
    }
    task->progress = value;
    printf("PROGRESS %d %d %s\n", id, value, status_name(task_status(task)));
}

static void cmd_recommend(const Store *s, const TokenList *tl) {
    Task *ordered[MAX_TASKS];
    int k = 0;
    int i;
    if (tl->count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_int(tl->tokens[1], &k) || k < 0) {
        printf("ERR BAD_INT\n");
        return;
    }
    int n = store_sorted(s, ordered);
    sort_tasks(ordered, n, compare_recommend);
    int limit = k < n ? k : n;
    printf("RECOMMEND %d\n", limit);
    for (i = 0; i < limit; i++) {
        printf("REC %d %d %d %s\n", i + 1, ordered[i]->id, recommend_score(ordered[i]), ordered[i]->title);
    }
}

static void cmd_query(const Store *s, const TokenList *tl) {
    Task *matches[MAX_TASKS];
    int mn = 0;
    int lo = 0;
    int hi = 0;
    int i;
    if (tl->count != 4) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_int(tl->tokens[2], &lo) || !parse_int(tl->tokens[3], &hi)) {
        printf("ERR BAD_INT\n");
        return;
    }
    if (!is_status_name(tl->tokens[1])) {
        printf("ERR STATUS\n");
        return;
    }
    for (i = 0; i < s->count; i++) {
        const Task *t = &s->tasks[i];
        if (strcmp(status_name(task_status(t)), tl->tokens[1]) == 0 &&
            in_window(t->progress, lo, hi)) {
            matches[mn] = (Task *)t;
            mn += 1;
        }
    }
    sort_tasks(matches, mn, compare_query);
    printf("QUERY %d\n", mn);
    for (i = 0; i < mn; i++) {
        printf("Q %d %d %d %s\n", matches[i]->id, matches[i]->priority, matches[i]->progress, matches[i]->title);
    }
}

static void cmd_stats(const Store *s, const TokenList *tl) {
    int counts[4] = {0, 0, 0, 0};
    int total_p = 0;
    int total_g = 0;
    int total_d = 0;
    int allocated = 0;
    char ap[32];
    char ag[32];
    int i;
    if (tl->count != 1) {
        printf("ERR ARGS\n");
        return;
    }
    for (i = 0; i < s->count; i++) {
        const Task *t = &s->tasks[i];
        total_p += t->priority;
        total_g += t->progress;
        total_d += t->duration;
        counts[task_status(t)] += 1;
        if (t->slot > 0) {
            allocated += 1;
        }
    }
    fmt2(average_of(total_p, s->count), ap, sizeof(ap));
    fmt2(average_of(total_g, s->count), ag, sizeof(ag));
    printf("STATS %d %s %s %d %d\n", s->count, ap, ag, total_d, allocated);
    printf("S plan=%d active=%d progressing=%d done=%d\n", counts[0], counts[1], counts[2], counts[3]);
}

static void cmd_report(const Store *s, const TokenList *tl) {
    int counts[BUCKETS];
    int minute = 0;
    int best = 0;
    int i;
    if (tl->count != 1) {
        printf("ERR ARGS\n");
        return;
    }
    Task *by_slot[MAX_TASKS];
    int n = store_sorted(s, by_slot);
    load_buckets(by_slot, n, counts);
    printf("REPORT %d\n", BUCKETS);
    for (i = 0; i < BUCKETS; i++) {
        printf("LOAD %d %d\n", i * BUCKET, counts[i]);
    }
    busiest_bucket(counts, &minute, &best);
    printf("BUSIEST %d %d\n", minute, best);
}

static void cmd_undo(Store *s, History *h, const TokenList *tl) {
    char op[32];
    if (tl->count != 1) {
        printf("ERR ARGS\n");
        return;
    }
    if (!history_pop(h, s, op, sizeof(op))) {
        printf("ERR EMPTY\n");
        return;
    }
    printf("UNDO %s\n", op);
}

void dispatch_line(Store *s, History *h, const TokenList *tl) {
    const char *cmd = tl->tokens[0];
    if (strcmp(cmd, "ADD") == 0) {
        cmd_add(s, h, tl);
    } else if (strcmp(cmd, "SET") == 0) {
        cmd_set(s, h, tl);
    } else if (strcmp(cmd, "DEL") == 0) {
        cmd_del(s, h, tl);
    } else if (strcmp(cmd, "ALLOC") == 0) {
        cmd_alloc(s, h, tl);
    } else if (strcmp(cmd, "PROGRESS") == 0) {
        cmd_progress(s, h, tl);
    } else if (strcmp(cmd, "RECOMMEND") == 0) {
        cmd_recommend(s, tl);
    } else if (strcmp(cmd, "QUERY") == 0) {
        cmd_query(s, tl);
    } else if (strcmp(cmd, "STATS") == 0) {
        cmd_stats(s, tl);
    } else if (strcmp(cmd, "REPORT") == 0) {
        cmd_report(s, tl);
    } else if (strcmp(cmd, "UNDO") == 0) {
        cmd_undo(s, h, tl);
    } else {
        printf("ERR UNKNOWN\n");
    }
}
