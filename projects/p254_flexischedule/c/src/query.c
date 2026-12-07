#include "app.h"

static int match_name(const Task *task, const char *prefix) {
    size_t plen = strlen(prefix);
    size_t nlen = strlen(task->name);
    if (plen > nlen) {
        return 0;
    }
    size_t i = 0;
    while (i < plen) {
        if (task->name[i] != prefix[i]) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

static int matches(const Task *task, const char *mode, int ival, const char *sval) {
    if (strcmp(mode, "P") == 0) {
        return task->prio == ival;
    }
    if (strcmp(mode, "MIN") == 0) {
        return task->dur >= ival;
    }
    return match_name(task, sval);
}

void run_query(Store *store, const Args *args, Lines *out) {
    if (args->count != 2) {
        lines_addf(out, "ERR E_ARG");
        return;
    }
    char mode[MAX_TOKEN_LEN];
    strncpy(mode, args->items[0], MAX_TOKEN_LEN - 1);
    mode[MAX_TOKEN_LEN - 1] = '\0';
    to_upper(mode);
    int ival = 0;
    const char *sval = args->items[1];
    if (strcmp(mode, "P") == 0) {
        if (!to_int(sval, &ival) || ival < 1 || ival > 9) {
            lines_addf(out, "ERR E_ARG");
            return;
        }
    } else if (strcmp(mode, "MIN") == 0) {
        if (!to_int(sval, &ival) || ival < 0) {
            lines_addf(out, "ERR E_ARG");
            return;
        }
    } else if (strcmp(mode, "NAME") != 0) {
        lines_addf(out, "ERR E_ARG");
        return;
    } else if (!valid_name(sval)) {
        lines_addf(out, "ERR E_ARG");
        return;
    }
    int ids[MAX_TASKS];
    int total = store_ids_sorted(store, ids);
    int count = 0;
    int i = 0;
    while (i < total) {
        Task *task = store_find(store, ids[i]);
        if (task != NULL && matches(task, mode, ival, sval)) {
            count += 1;
        }
        i += 1;
    }
    lines_addf(out, "Q %d", count);
    i = 0;
    while (i < total) {
        Task *task = store_find(store, ids[i]);
        if (task != NULL && matches(task, mode, ival, sval)) {
            lines_addf(out, "T %d %s %d %d %d", task->tid, task->name,
                       task->dur, task->prio, task->fixed);
        }
        i += 1;
    }
}
