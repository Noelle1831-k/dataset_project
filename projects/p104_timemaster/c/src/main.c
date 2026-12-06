#include "app.h"

static void print_error(const char *code) {
    printf("ERR %s\n", code);
}

void dispatch(Store *db, char tokens[][TOKEN_CAP], int ntokens) {
    const char *cmd = tokens[0];
    char (*args)[TOKEN_CAP] = tokens + 1;
    int nargs = ntokens - 1;
    if (strcmp(cmd, "ADD") == 0) {
        const char *problem = add_task(db, args, nargs);
        if (problem != NULL) {
            print_error(problem);
            return;
        }
        printf("OK ADDED %s %d\n", args[0], task_count(db));
        return;
    }
    if (strcmp(cmd, "UPDATE") == 0) {
        const char *problem = update_task(db, args, nargs);
        if (problem != NULL) {
            print_error(problem);
            return;
        }
        printf("OK UPDATED %s %d\n", args[0], task_count(db));
        return;
    }
    if (strcmp(cmd, "DEL") == 0) {
        const char *problem = delete_task(db, args, nargs);
        if (problem != NULL) {
            print_error(problem);
            return;
        }
        printf("OK DELETED %s %d\n", args[0], task_count(db));
        return;
    }
    if (strcmp(cmd, "LIST") == 0) {
        if (nargs != 1) {
            print_error("ARGS");
            return;
        }
        int minimum = 0;
        if (!parse_ranged(args[0], 1, 5, &minimum)) {
            print_error("RANGE");
            return;
        }
        Task picked[MAX_TASKS];
        int total = filter_tasks(db, minimum, picked);
        printf("LIST %d\n", total);
        int index = 0;
        while (index < total) {
            printf("TASK %s %d %d %d %s\n", picked[index].id, picked[index].priority, picked[index].duration, picked[index].slot, picked[index].name);
            index += 1;
        }
        return;
    }
    if (strcmp(cmd, "SCHEDULE") == 0) {
        if (nargs != 0) {
            print_error("ARGS");
            return;
        }
        ScheduleItem items[MAX_TASKS];
        int total = 0;
        int makespan = 0;
        plan_tasks(db, items, &total, &makespan);
        printf("SCHEDULE %d %d\n", total, makespan);
        int index = 0;
        while (index < total) {
            printf("ITEM %s %d %d\n", items[index].id, items[index].start, items[index].end);
            index += 1;
        }
        return;
    }
    if (strcmp(cmd, "TOP") == 0) {
        if (nargs != 1) {
            print_error("ARGS");
            return;
        }
        int limit = 0;
        if (!parse_ranged(args[0], 1, 64, &limit)) {
            print_error("RANGE");
            return;
        }
        Task rows[MAX_TASKS];
        int total = top_k(db, limit, rows);
        printf("TOP %d\n", total);
        int index = 0;
        while (index < total) {
            printf("RANK %d %s %d %d\n", index + 1, rows[index].id, rows[index].priority, rows[index].duration);
            index += 1;
        }
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (nargs != 1) {
            print_error("ARGS");
            return;
        }
        long long parsed = 0;
        if (!parse_int(args[0], &parsed)) {
            print_error("RANGE");
            return;
        }
        int done = 0;
        const char *problem = undo_actions(db, (int)parsed, &done);
        if (problem != NULL) {
            print_error(problem);
            return;
        }
        printf("OK UNDO %d %d\n", done, task_count(db));
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (nargs != 0) {
            print_error("ARGS");
            return;
        }
        char lines[REPORT_LINES][LINE_CAP];
        int total = 0;
        stats_lines(db, lines, &total);
        int index = 0;
        while (index < total) {
            printf("%s\n", lines[index]);
            index += 1;
        }
        return;
    }
    print_error("UNKNOWN");
}

int run(void) {
    Store db;
    store_init(&db);
    char buffer[LINE_CAP];
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        char line[LINE_CAP];
        trim_text(buffer, line);
        if (line[0] == '\0') {
            continue;
        }
        char tokens[MAX_TOKENS][TOKEN_CAP];
        int ntokens = split_tokens(line, tokens);
        if (ntokens == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&db, tokens, ntokens);
    }
    return 0;
}

int main(void) {
    return run();
}
