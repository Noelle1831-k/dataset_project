#include "app.h"

static const long long MAX_MINUTE = 1000000;
static const long long MAX_CLOCK = 1440;

static const char *handle_add(Store *st, char **tokens, int count) {
    if (count != 6) {
        return "SYNTAX";
    }
    const char *id = tokens[1];
    const char *title = tokens[2];
    if (!valid_id(id) || !valid_title(title)) {
        return "ARG";
    }
    long long priority = 0;
    long long duration = 0;
    long long deadline = 0;
    if (!parse_int(tokens[3], 1, 5, &priority)) {
        return "ARG";
    }
    if (!parse_int(tokens[4], 1, MAX_CLOCK, &duration)) {
        return "ARG";
    }
    if (!parse_int(tokens[5], 0, MAX_MINUTE, &deadline)) {
        return "ARG";
    }
    const char *err = add_task(st, id, title, priority, duration, deadline);
    if (err != NULL) {
        return err;
    }
    printf("OK ADD %s\n", id);
    return NULL;
}

static const char *handle_sched(Store *st, char **tokens, int count) {
    if (count != 3) {
        return "SYNTAX";
    }
    const char *id = tokens[1];
    long long start = 0;
    if (!valid_id(id) || !parse_int(tokens[2], 0, MAX_MINUTE, &start)) {
        return "ARG";
    }
    const char *err = place_task(st, id, start, "SCHED");
    if (err != NULL) {
        return err;
    }
    Task *task = find_task(st, id);
    printf("OK SCHED %s %lld %lld\n", id, start, start + task->duration);
    long long overrun = overrun_minutes(task);
    if (overrun > 0) {
        printf("LATE %s %lld\n", id, overrun);
    }
    return NULL;
}

static const char *handle_auto(Store *st, char **tokens, int count) {
    if (count != 2) {
        return "SYNTAX";
    }
    const char *id = tokens[1];
    if (!valid_id(id)) {
        return "ARG";
    }
    Task *task = find_task(st, id);
    if (task == NULL) {
        return "NOENT";
    }
    if (task->start >= 0) {
        return "STATE";
    }
    long long slot = find_earliest_slot(st, task);
    if (slot < 0) {
        return "FULL";
    }
    const char *err = place_task(st, id, slot, "AUTO");
    if (err != NULL) {
        return err;
    }
    printf("OK AUTO %s %lld %lld\n", id, slot, slot + task->duration);
    return NULL;
}

static const char *handle_query(Store *st, char **tokens, int count) {
    if (count != 3) {
        return "SYNTAX";
    }
    long long low = 0;
    long long high = 0;
    if (!parse_int(tokens[1], 0, MAX_MINUTE, &low)) {
        return "ARG";
    }
    if (!parse_int(tokens[2], 0, MAX_MINUTE, &high)) {
        return "ARG";
    }
    if (low > high) {
        return "ARG";
    }
    Task *rows[MAX_TASKS];
    int total = range_query(st, low, high, rows, MAX_TASKS);
    printf("Q %d\n", total);
    for (int i = 0; i < total; i += 1) {
        Task *task = rows[i];
        printf("Q %s %lld %lld %lld\n", task->id, task->start, task->start + task->duration, task->priority);
    }
    return NULL;
}

static const char *handle_rank(Store *st, char **tokens, int count) {
    if (count != 2) {
        return "SYNTAX";
    }
    long long want = 0;
    if (!parse_int(tokens[1], 1, 1000, &want)) {
        return "ARG";
    }
    RankRow rows[MAX_TASKS];
    int total = rank_pending(st, want, rows, MAX_TASKS);
    printf("R %d\n", total);
    for (int i = 0; i < total; i += 1) {
        printf("R %d %s %lld\n", rows[i].pos, rows[i].task->id, rows[i].score);
    }
    return NULL;
}

static const char *handle_hours(Store *st, char **tokens, int count) {
    if (count != 3) {
        return "SYNTAX";
    }
    long long open_min = 0;
    long long close_min = 0;
    if (!parse_int(tokens[1], 0, MAX_CLOCK, &open_min)) {
        return "ARG";
    }
    if (!parse_int(tokens[2], 0, MAX_CLOCK, &close_min)) {
        return "ARG";
    }
    const char *err = set_hours(st, open_min, close_min);
    if (err != NULL) {
        return err;
    }
    printf("OK HOURS %lld %lld\n", open_min, close_min);
    return NULL;
}

static const char *handle_break(Store *st, char **tokens, int count) {
    if (count != 3) {
        return "SYNTAX";
    }
    long long start = 0;
    long long end = 0;
    if (!parse_int(tokens[1], 0, MAX_CLOCK, &start)) {
        return "ARG";
    }
    if (!parse_int(tokens[2], 0, MAX_CLOCK, &end)) {
        return "ARG";
    }
    const char *err = add_break(st, start, end);
    if (err != NULL) {
        return err;
    }
    printf("OK BREAK %lld %lld\n", start, end);
    return NULL;
}

static const char *handle(Store *st, char **tokens, int count) {
    const char *cmd = tokens[0];
    if (strcmp(cmd, "ADD") == 0) {
        return handle_add(st, tokens, count);
    }
    if (strcmp(cmd, "DEL") == 0) {
        if (count != 2) {
            return "SYNTAX";
        }
        if (!valid_id(tokens[1])) {
            return "ARG";
        }
        const char *err = delete_task(st, tokens[1]);
        if (err != NULL) {
            return err;
        }
        printf("OK DEL %s\n", tokens[1]);
        return NULL;
    }
    if (strcmp(cmd, "SCHED") == 0) {
        return handle_sched(st, tokens, count);
    }
    if (strcmp(cmd, "AUTO") == 0) {
        return handle_auto(st, tokens, count);
    }
    if (strcmp(cmd, "QUERY") == 0) {
        return handle_query(st, tokens, count);
    }
    if (strcmp(cmd, "RANK") == 0) {
        return handle_rank(st, tokens, count);
    }
    if (strcmp(cmd, "HOURS") == 0) {
        return handle_hours(st, tokens, count);
    }
    if (strcmp(cmd, "BREAK") == 0) {
        return handle_break(st, tokens, count);
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (count != 1) {
            return "SYNTAX";
        }
        char buffer[256];
        stats_line(st, buffer, sizeof(buffer));
        printf("%s\n", buffer);
        return NULL;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (count != 1) {
            return "SYNTAX";
        }
        const char *op = undo_last(st);
        if (op == NULL) {
            return "EMPTY";
        }
        printf("OK UNDO %s\n", op);
        return NULL;
    }
    return "SYNTAX";
}

int main(void) {
    static Store st;
    init_store(&st);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = split_tokens(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0 || strcmp(tokens[0], "EOF") == 0) {
            break;
        }
        const char *err = handle(&st, tokens, count);
        if (err != NULL) {
            printf("ERR %s\n", err);
        }
    }
    return 0;
}
