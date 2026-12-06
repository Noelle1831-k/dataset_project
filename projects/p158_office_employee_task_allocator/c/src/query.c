#include "app.h"

static void report_emps(Store *st) {
    Employee *rows[MAX_EMPS];
    int n = 0;
    int i = 0;
    for (i = 0; i < st->emp_count; i += 1) {
        rows[n] = &st->emps[i];
        n += 1;
    }
    sort_emps_by_id(rows, n);
    for (i = 0; i < n; i += 1) {
        Employee *emp = rows[i];
        int load = emp_load(st, emp->id);
        int active = emp_active_count(st, emp->id);
        int free = emp->cap - load;
        printf("EMP %d %s cap=%d load=%d free=%d tasks=%d util=%d\n", emp->id, emp->name,
               emp->cap, load, free, active, util_bp(load, emp->cap));
    }
}

static void report_tasks(Store *st) {
    Task *rows[MAX_TASKS];
    int n = 0;
    int i = 0;
    for (i = 0; i < st->task_count; i += 1) {
        rows[n] = &st->tasks[i];
        n += 1;
    }
    sort_tasks_by_id(rows, n);
    for (i = 0; i < n; i += 1) {
        print_task(rows[i]);
    }
}

static void report_one_emp(Store *st, const char *tok) {
    long long value = 0;
    int eid = 0;
    int load = 0;
    int n = 0;
    int i = 0;
    Task *rows[MAX_TASKS];
    Employee *emp = NULL;

    if (!parse_int(tok, &value)) {
        printf("ERR PARSE\n");
        return;
    }
    eid = (int)value;
    emp = find_emp(st, eid);
    if (emp == NULL) {
        printf("ERR NO_EMP\n");
        return;
    }
    load = emp_load(st, eid);
    printf("EMP %d %s load=%d/%d tasks=%d\n", eid, emp->name, load, emp->cap,
           emp_active_count(st, eid));
    for (i = 0; i < st->task_count; i += 1) {
        if (st->tasks[i].emp == eid) {
            rows[n] = &st->tasks[i];
            n += 1;
        }
    }
    sort_tasks_emp_view(rows, n);
    for (i = 0; i < n; i += 1) {
        print_task(rows[i]);
    }
}

static void report_overdue(Store *st, const char *tok) {
    long long value = 0;
    int day = 0;
    int n = 0;
    int i = 0;
    Task *rows[MAX_TASKS];

    if (!parse_int(tok, &value)) {
        printf("ERR PARSE\n");
        return;
    }
    if (!in_range(value, 0, 100000)) {
        printf("ERR RANGE\n");
        return;
    }
    day = (int)value;
    for (i = 0; i < st->task_count; i += 1) {
        if (st->tasks[i].pct < 100 && st->tasks[i].deadline < day) {
            rows[n] = &st->tasks[i];
            n += 1;
        }
    }
    sort_tasks_overdue(rows, n);
    printf("OVERDUE %d count=%d\n", day, n);
    for (i = 0; i < n; i += 1) {
        print_task(rows[i]);
    }
}

static void report_search(Store *st, const char *tok) {
    int n = 0;
    int i = 0;
    Task *rows[MAX_TASKS];

    if (!is_word(tok, MAX_SKILL_LEN)) {
        printf("ERR PARSE\n");
        return;
    }
    for (i = 0; i < st->task_count; i += 1) {
        if (strcmp(st->tasks[i].skill, tok) == 0) {
            rows[n] = &st->tasks[i];
            n += 1;
        }
    }
    sort_tasks_search(rows, n);
    printf("SEARCH %s count=%d\n", tok, n);
    for (i = 0; i < n; i += 1) {
        print_task(rows[i]);
    }
}

void report(Store *st, char **args, int argc) {
    long long value = 0;

    if (argc < 1) {
        printf("ERR PARSE\n");
        return;
    }
    if (strcmp(args[0], "EMP") == 0) {
        if (argc == 1) {
            report_emps(st);
            return;
        }
        if (argc == 2) {
            report_one_emp(st, args[1]);
            return;
        }
        printf("ERR PARSE\n");
        return;
    }
    if (strcmp(args[0], "TASKS") == 0 && argc == 1) {
        report_tasks(st);
        return;
    }
    if (strcmp(args[0], "OVERDUE") == 0 && argc == 2) {
        report_overdue(st, args[1]);
        return;
    }
    if (strcmp(args[0], "RANK") == 0 && argc == 2) {
        if (!parse_int(args[1], &value)) {
            printf("ERR PARSE\n");
            return;
        }
        if (!in_range(value, 1, 1000)) {
            printf("ERR RANGE\n");
            return;
        }
        rank_emps(st, (int)value);
        return;
    }
    if (strcmp(args[0], "STATS") == 0 && argc == 2) {
        if (!parse_int(args[1], &value)) {
            printf("ERR PARSE\n");
            return;
        }
        if (!in_range(value, 0, 100000)) {
            printf("ERR RANGE\n");
            return;
        }
        print_stats(st, (int)value);
        return;
    }
    if (strcmp(args[0], "SEARCH") == 0 && argc == 2) {
        report_search(st, args[1]);
        return;
    }
    printf("ERR UNKNOWN\n");
}
