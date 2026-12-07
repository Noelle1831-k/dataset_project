#include "app.h"

static void print_row(const Task *task) {
    const char *state = task->since >= 0 ? "R" : "S";
    printf("T %d %s %lld %lld %s\n", task->tid, task->name, task->elapsed,
           usage_bps(task), state);
}

int cmd_query(Store *store, char tokens[][TOKEN_LEN], int count) {
    if (count < 2) {
        printf("ERR ARGS\n");
        return 0;
    }
    const char *mode = tokens[1];
    int printed = 0;
    if (strcmp(mode, "ALL") == 0 && count == 2) {
        for (int index = 0; index < store->count; index += 1) {
            print_row(&store->items[index]);
            printed += 1;
        }
    } else if (strcmp(mode, "RUNNING") == 0 && count == 2) {
        for (int index = 0; index < store->count; index += 1) {
            Task *task = &store->items[index];
            if (task->since >= 0) {
                print_row(task);
                printed += 1;
            }
        }
    } else if (strcmp(mode, "NAME") == 0 && count == 3) {
        for (int index = 0; index < store->count; index += 1) {
            Task *task = &store->items[index];
            if (strstr(task->name, tokens[2]) != NULL) {
                print_row(task);
                printed += 1;
            }
        }
    } else if (strcmp(mode, "OVER") == 0 && count == 3) {
        long long limit = 0;
        const char *error = NULL;
        if (!parse_range(tokens[2], 0, 10000, &limit, &error)) {
            printf("%s\n", error);
            return 0;
        }
        for (int index = 0; index < store->count; index += 1) {
            Task *task = &store->items[index];
            if (task->budget > 0 && usage_bps(task) >= limit) {
                print_row(task);
                printed += 1;
            }
        }
    } else {
        printf("ERR ARGS\n");
        return 0;
    }
    printf("END %d\n", printed);
    return 1;
}
