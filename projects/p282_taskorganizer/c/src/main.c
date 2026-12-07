#include "app.h"

static int run_list(Store *store, char tokens[][TOKEN_LEN], int nargs, char lines[][MAX_LINE]) {
    Task picked[MAX_TASKS];
    int picked_count = 0;
    const char *err = NULL;
    if (!select_tasks(store, tokens, nargs, picked, MAX_TASKS, &picked_count, &err)) {
        snprintf(lines[0], MAX_LINE, "%s", err);
        return 1;
    }
    snprintf(lines[0], MAX_LINE, "COUNT %d", picked_count);
    int count = 1;
    int index = 0;
    while (index < picked_count) {
        task_row(&picked[index], lines[count], MAX_LINE);
        count += 1;
        index += 1;
    }
    return count;
}

static int run_rank(Store *store, char tokens[][TOKEN_LEN], int nargs, char lines[][MAX_LINE]) {
    if (nargs != 1) {
        snprintf(lines[0], MAX_LINE, "ERR ARG");
        return 1;
    }
    int limit = 0;
    if (!parse_int(tokens[0], &limit)) {
        snprintf(lines[0], MAX_LINE, "ERR SYNTAX");
        return 1;
    }
    if (limit < 1 || limit > 100) {
        snprintf(lines[0], MAX_LINE, "ERR RANGE");
        return 1;
    }
    Task ordered[MAX_TASKS];
    int total = rank_tasks(store, limit, ordered, MAX_TASKS);
    snprintf(lines[0], MAX_LINE, "COUNT %d", total);
    int count = 1;
    int index = 0;
    while (index < total) {
        snprintf(lines[count], MAX_LINE, "%d %s %d", index + 1, ordered[index].id, score_of(&ordered[index]));
        count += 1;
        index += 1;
    }
    return count;
}

static int run_plan(Store *store, char tokens[][TOKEN_LEN], int nargs, char lines[][MAX_LINE]) {
    if (nargs != 0) {
        (void)tokens;
        snprintf(lines[0], MAX_LINE, "ERR ARG");
        return 1;
    }
    PlanEntry plan[MAX_TASKS];
    int total = plan_slots(store, plan, MAX_TASKS);
    snprintf(lines[0], MAX_LINE, "PLAN %d", total);
    int count = 1;
    int index = 0;
    while (index < total) {
        snprintf(lines[count], MAX_LINE, "%s %d %d %d", plan[index].id, plan[index].eff_start, plan[index].eff_end, plan[index].slack);
        count += 1;
        index += 1;
    }
    return count;
}

int dispatch(Store *store, Journal *journal, char tokens[][TOKEN_LEN], int ntokens, char lines[][MAX_LINE]) {
    const char *command = tokens[0];
    char status[MAX_LINE];
    if (strcmp(command, "ADD") == 0) {
        handle_add(store, journal, tokens + 1, ntokens - 1, status, MAX_LINE);
        snprintf(lines[0], MAX_LINE, "%s", status);
        return 1;
    }
    if (strcmp(command, "UPD") == 0) {
        handle_update(store, journal, tokens + 1, ntokens - 1, status, MAX_LINE);
        snprintf(lines[0], MAX_LINE, "%s", status);
        return 1;
    }
    if (strcmp(command, "PROG") == 0) {
        handle_progress(store, journal, tokens + 1, ntokens - 1, status, MAX_LINE);
        snprintf(lines[0], MAX_LINE, "%s", status);
        return 1;
    }
    if (strcmp(command, "DEL") == 0) {
        handle_delete(store, journal, tokens + 1, ntokens - 1, status, MAX_LINE);
        snprintf(lines[0], MAX_LINE, "%s", status);
        return 1;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (ntokens != 1) {
            snprintf(lines[0], MAX_LINE, "ERR ARG");
            return 1;
        }
        char undo_id[20];
        if (!undo_last(store, journal, undo_id, 20)) {
            snprintf(lines[0], MAX_LINE, "ERR UNDERFLOW");
            return 1;
        }
        snprintf(lines[0], MAX_LINE, "OK UNDO %s", undo_id);
        return 1;
    }
    if (strcmp(command, "LIST") == 0) {
        return run_list(store, tokens + 1, ntokens - 1, lines);
    }
    if (strcmp(command, "RANK") == 0) {
        return run_rank(store, tokens + 1, ntokens - 1, lines);
    }
    if (strcmp(command, "PLAN") == 0) {
        return run_plan(store, tokens + 1, ntokens - 1, lines);
    }
    if (strcmp(command, "STATS") == 0) {
        if (ntokens != 1) {
            snprintf(lines[0], MAX_LINE, "ERR ARG");
            return 1;
        }
        int count = 0;
        stats_lines(store, lines, &count);
        return count;
    }
    snprintf(lines[0], MAX_LINE, "ERR SYNTAX");
    return 1;
}

int main(void) {
    static Store store;
    static Journal journal;
    static char lines[MAX_TASKS + 2][MAX_LINE];
    char line[MAX_LINE + 256];
    char tokens[MAX_TOKENS][TOKEN_LEN];
    memset(&store, 0, sizeof(store));
    memset(&journal, 0, sizeof(journal));
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int ntokens = split_line(line, tokens, MAX_TOKENS);
        if (ntokens == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        int count = dispatch(&store, &journal, tokens, ntokens, lines);
        int index = 0;
        while (index < count) {
            fputs(lines[index], stdout);
            fputs("\n", stdout);
            index += 1;
        }
    }
    return 0;
}
