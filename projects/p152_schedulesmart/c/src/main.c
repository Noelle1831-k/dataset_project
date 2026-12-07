#include "app.h"

static void print_plan(const Store *store) {
    static PlanResult result;
    plan_schedule(store, DAY_CAPACITY, &result);
    printf("SCHED %d %d %d\n", result.assign_count, result.late_count, result.used_days);
    for (int i = 0; i < result.assign_count; i += 1) {
        const Slot *row = &result.assignments[i];
        printf("A %s %d %d %d\n", row->id, row->day, row->start, row->end);
    }
    for (int i = 0; i < result.late_count; i += 1) {
        const Task *task = &result.late[i];
        printf("L %s %d\n", task->id, task->deadline);
    }
}

static void print_rank(const Store *store, int limit) {
    Scored pairs[MAX_TASKS];
    int count = 0;
    ranked(store, limit, pairs, &count);
    printf("RANK %d\n", count);
    for (int i = 0; i < count; i += 1) {
        printf("%d %s %d\n", i + 1, pairs[i].id, pairs[i].score);
    }
}

void dispatch_command(Store *store, History *history, const Tokens *tokens) {
    const char *verb = tokens->items[0];
    if (strcmp(verb, "ADD") == 0) {
        cmd_add(store, history, tokens);
        return;
    }
    if (strcmp(verb, "UPD") == 0) {
        cmd_update(store, history, tokens);
        return;
    }
    if (strcmp(verb, "DEL") == 0) {
        cmd_delete(store, history, tokens);
        return;
    }
    if (strcmp(verb, "UNDO") == 0) {
        cmd_undo(store, history, tokens);
        return;
    }
    if (strcmp(verb, "SCHED") == 0) {
        if (tokens->count != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        print_plan(store);
        return;
    }
    if (strcmp(verb, "RANK") == 0) {
        int limit = 0;
        if (tokens->count != 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!parse_strict_int(tokens->items[1], &limit)) {
            printf("ERR ARG\n");
            return;
        }
        if (!in_range(limit, 1, 1000)) {
            printf("ERR RANGE\n");
            return;
        }
        print_rank(store, limit);
        return;
    }
    if (strcmp(verb, "STATS") == 0) {
        if (tokens->count != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        print_stats(store);
        return;
    }
    printf("ERR SYNTAX\n");
}

int main(void) {
    static Store store;
    static History history;
    static Tokens tokens;
    static char line[1024];
    store_init(&store);
    history_clear(&history);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        tokenize_line(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (strcmp(tokens.items[0], "QUIT") == 0) {
            break;
        }
        dispatch_command(&store, &history, &tokens);
    }
    return 0;
}
