#include "app.h"

void out_init(Output *out) {
    out->count = 0;
}

void out_add(Output *out, const char *text) {
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    strncpy(out->lines[out->count], text, MAX_OUT_WIDTH - 1);
    out->lines[out->count][MAX_OUT_WIDTH - 1] = '\0';
    out->count += 1;
}

static void cmd_list(const TaskStore *store, int argc, char **argv, Output *out) {
    if (argc != 2) {
        out_add(out, "ERR ARG");
        return;
    }
    int start = 0;
    int end = 0;
    if (!parse_int(argv[0], &start) || !parse_int(argv[1], &end)) {
        out_add(out, "ERR PARSE");
        return;
    }
    if (!check_window(start, end)) {
        out_add(out, "ERR RANGE");
        return;
    }
    Task *rows = (Task *)malloc(sizeof(Task) * (size_t)MAX_TASKS);
    if (rows == NULL) {
        out_add(out, "ERR STATE");
        return;
    }
    int count = list_window(store, start, end, rows, MAX_TASKS);
    char buf[MAX_OUT_WIDTH];
    snprintf(buf, sizeof(buf), "LIST %d", count);
    out_add(out, buf);
    int i = 0;
    while (i < count) {
        snprintf(buf, sizeof(buf), "TASK %s %s %d %d %d", rows[i].id, rows[i].title,
                 rows[i].priority, rows[i].start, end_of(&rows[i]));
        out_add(out, buf);
        i += 1;
    }
    free(rows);
}

static void cmd_rank(const TaskStore *store, int argc, char **argv, Output *out) {
    if (argc != 1) {
        out_add(out, "ERR ARG");
        return;
    }
    int k = 0;
    if (!parse_int(argv[0], &k)) {
        out_add(out, "ERR PARSE");
        return;
    }
    if (k < 1 || k > 1000) {
        out_add(out, "ERR RANGE");
        return;
    }
    Task *rows = (Task *)malloc(sizeof(Task) * (size_t)MAX_TASKS);
    if (rows == NULL) {
        out_add(out, "ERR STATE");
        return;
    }
    int count = rank_topk(store, k, rows, MAX_TASKS);
    char buf[MAX_OUT_WIDTH];
    snprintf(buf, sizeof(buf), "RANK %d", count);
    out_add(out, buf);
    int i = 0;
    while (i < count) {
        snprintf(buf, sizeof(buf), "TOP %d %s %d", i + 1, rows[i].id, task_score(&rows[i]));
        out_add(out, buf);
        i += 1;
    }
    free(rows);
}

static void cmd_plan(const TaskStore *store, int argc, char **argv, Output *out) {
    if (argc != 2) {
        out_add(out, "ERR ARG");
        return;
    }
    int start = 0;
    int end = 0;
    if (!parse_int(argv[0], &start) || !parse_int(argv[1], &end)) {
        out_add(out, "ERR PARSE");
        return;
    }
    if (!check_window(start, end)) {
        out_add(out, "ERR RANGE");
        return;
    }
    PlanResult *result = (PlanResult *)malloc(sizeof(PlanResult));
    if (result == NULL) {
        out_add(out, "ERR STATE");
        return;
    }
    plan_window(store, start, end, result);
    size_t need = (size_t)result->chosen_count * (MAX_ID_LEN + 2) + 32;
    char *ids = (char *)malloc(need);
    char *text = (char *)malloc(need + 64);
    if (ids == NULL || text == NULL) {
        free(result);
        free(ids);
        free(text);
        out_add(out, "ERR STATE");
        return;
    }
    ids[0] = '\0';
    int i = 0;
    while (i < result->chosen_count) {
        if (i > 0) {
            strcat(ids, ",");
        }
        strcat(ids, result->chosen[i].id);
        i += 1;
    }
    snprintf(text, need + 64, "PLAN %d %d %s", result->total, result->chosen_count, ids);
    out_add(out, text);
    free(result);
    free(ids);
    free(text);
}

static void cmd_conflict(const TaskStore *store, Output *out) {
    int capacity = MAX_OUT_LINES;
    IdPair *pairs = (IdPair *)malloc(sizeof(IdPair) * (size_t)capacity);
    if (pairs == NULL) {
        out_add(out, "ERR STATE");
        return;
    }
    int count = conflict_pairs(store, pairs, capacity);
    char buf[MAX_OUT_WIDTH];
    snprintf(buf, sizeof(buf), "CONFLICT %d", count);
    out_add(out, buf);
    int i = 0;
    while (i < count) {
        snprintf(buf, sizeof(buf), "PAIR %s %s", pairs[i].left, pairs[i].right);
        out_add(out, buf);
        i += 1;
    }
    free(pairs);
}

void handle_line(TaskStore *store, HistoryStack *hist, char *line, Output *out) {
    char *tokens[MAX_ARGS];
    int argc = tokenize_line(line, tokens, MAX_ARGS);
    if (argc <= 0) {
        return;
    }
    const char *cmd = tokens[0];
    if (strcmp(cmd, "QUIT") == 0) {
        exit(0);
    }
    char **args = &tokens[1];
    int nargs = argc - 1;
    if (strcmp(cmd, "ADD") == 0) {
        do_add(store, hist, nargs, args, out);
    } else if (strcmp(cmd, "UPDATE") == 0) {
        do_update(store, hist, nargs, args, out);
    } else if (strcmp(cmd, "DEL") == 0) {
        do_delete(store, hist, nargs, args, out);
    } else if (strcmp(cmd, "UNDO") == 0) {
        do_undo(store, hist, out);
    } else if (strcmp(cmd, "LIST") == 0) {
        cmd_list(store, nargs, args, out);
    } else if (strcmp(cmd, "RANK") == 0) {
        cmd_rank(store, nargs, args, out);
    } else if (strcmp(cmd, "CONFLICT") == 0) {
        cmd_conflict(store, out);
    } else if (strcmp(cmd, "STATS") == 0) {
        stats_line(store, out);
    } else if (strcmp(cmd, "PLAN") == 0) {
        cmd_plan(store, nargs, args, out);
    } else {
        out_add(out, "ERR CMD");
    }
}

int main(void) {
    TaskStore *store = (TaskStore *)calloc(1, sizeof(TaskStore));
    HistoryStack *hist = (HistoryStack *)calloc(1, sizeof(HistoryStack));
    Output *out = (Output *)calloc(1, sizeof(Output));
    if (store == NULL || hist == NULL || out == NULL) {
        return 1;
    }
    store_init(store);
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        out_init(out);
        handle_line(store, hist, line, out);
        int i = 0;
        while (i < out->count) {
            printf("%s\n", out->lines[i]);
            i += 1;
        }
    }
    free(store);
    free(hist);
    free(out);
    return 0;
}
