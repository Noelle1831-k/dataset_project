// Command router and stdin -> stdout execution loop.

#include "app.h"

static void cmd_list(Store *st, char **parts, int nparts) {
    int lo = 0;
    int hi = 0;
    const char *err = NULL;
    if (!parse_window(parts, nparts, &lo, &hi, &err)) {
        printf("%s\n", err);
        return;
    }
    Task rows[MAX_TASKS];
    int count = range_scan(st, lo, hi, rows);
    printf("LIST %d\n", count);
    for (int i = 0; i < count; i += 1) {
        char line[256];
        format_task(&rows[i], line, sizeof(line));
        printf("%s\n", line);
    }
}

static void cmd_top(Store *st, char **parts, int nparts) {
    (void)nparts;
    int k = 0;
    if (!parse_uint(parts[0], &k)) {
        printf("ERR RANGE\n");
        return;
    }
    Task rows[MAX_TASKS];
    int count = top_k(st, k, rows);
    printf("TOP %d\n", count);
    for (int i = 0; i < count; i += 1) {
        printf("%d %d %d %d %s\n", rows[i].tid, rows[i].prio, rows[i].start, rows[i].dur, rows[i].title);
    }
}

static void cmd_plan(Store *st, char **parts, int nparts) {
    int lo = 0;
    int hi = 0;
    const char *err = NULL;
    if (!parse_window(parts, nparts, &lo, &hi, &err)) {
        printf("%s\n", err);
        return;
    }
    Task selected[MAX_TASKS];
    int prio = 0;
    int count = 0;
    int minutes = 0;
    int picked = plan_window(st, lo, hi, selected, &prio, &count, &minutes);
    printf("PLAN %d %d %d\n", prio, count, minutes);
    for (int i = 0; i < picked; i += 1) {
        char line[256];
        format_task(&selected[i], line, sizeof(line));
        printf("%s\n", line);
    }
}

static void cmd_find(Store *st, char **parts, int nparts) {
    char needle[1024];
    join_title(parts, nparts, 1, needle, sizeof(needle));
    Task rows[MAX_TASKS];
    int count = keyword_scan(st, needle, rows);
    printf("FIND %d\n", count);
    for (int i = 0; i < count; i += 1) {
        char line[256];
        format_task(&rows[i], line, sizeof(line));
        printf("%s\n", line);
    }
}

static void dispatch(Store *st, History *hist, char **parts, int nparts) {
    const char *cmd = parts[0];
    if (strcmp(cmd, "ADD") == 0) {
        do_add(st, hist, parts + 1, nparts - 1);
        return;
    }
    if (strcmp(cmd, "UPD") == 0) {
        if (nparts - 1 != 4) {
            printf("ERR ARGS\n");
            return;
        }
        do_upd(st, hist, parts + 1, nparts - 1);
        return;
    }
    if (strcmp(cmd, "DEL") == 0) {
        if (nparts - 1 != 1) {
            printf("ERR ARGS\n");
            return;
        }
        do_del(st, hist, parts + 1, nparts - 1);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (nparts != 1) {
            printf("ERR ARGS\n");
            return;
        }
        do_undo(st, hist, parts + 1, nparts - 1);
        return;
    }
    if (strcmp(cmd, "LIST") == 0) {
        if (nparts - 1 != 2) {
            printf("ERR ARGS\n");
            return;
        }
        cmd_list(st, parts + 1, nparts - 1);
        return;
    }
    if (strcmp(cmd, "TOP") == 0) {
        if (nparts - 1 != 1) {
            printf("ERR ARGS\n");
            return;
        }
        cmd_top(st, parts + 1, nparts - 1);
        return;
    }
    if (strcmp(cmd, "PLAN") == 0) {
        if (nparts - 1 != 2) {
            printf("ERR ARGS\n");
            return;
        }
        cmd_plan(st, parts + 1, nparts - 1);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (nparts != 1) {
            printf("ERR ARGS\n");
            return;
        }
        stats_report(st);
        return;
    }
    if (strcmp(cmd, "FIND") == 0) {
        if (nparts < 2) {
            printf("ERR ARGS\n");
            return;
        }
        cmd_find(st, parts, nparts);
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    Store st;
    History hist;
    store_init(&st);
    history_init(&hist);
    char line[8192];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *parts[MAX_TOKENS];
        int nparts = tokenize(line, parts, MAX_TOKENS);
        if (nparts == 0) {
            continue;
        }
        if (strcmp(parts[0], "QUIT") == 0) {
            break;
        }
        dispatch(&st, &hist, parts, nparts);
    }
    return 0;
}
