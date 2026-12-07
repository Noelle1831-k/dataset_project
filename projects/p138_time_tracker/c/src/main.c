#include "app.h"

typedef enum {
    OP_NONE,
    OP_CREATE,
    OP_DELETE,
    OP_START,
    OP_STOP,
    OP_ALARM
} Operation;

static Operation find_operation(const char *command) {
    if (strcmp(command, "TASK") == 0) {
        return OP_CREATE;
    }
    if (strcmp(command, "DEL") == 0) {
        return OP_DELETE;
    }
    if (strcmp(command, "START") == 0) {
        return OP_START;
    }
    if (strcmp(command, "STOP") == 0) {
        return OP_STOP;
    }
    if (strcmp(command, "ALARM") == 0) {
        return OP_ALARM;
    }
    return OP_NONE;
}

static int apply_operation(Operation op, Store *store,
                           char tokens[][TOKEN_LEN], int count) {
    int changed = 0;
    switch (op) {
        case OP_CREATE:
            changed = cmd_create(store, tokens, count);
            break;
        case OP_DELETE:
            changed = cmd_delete(store, tokens, count);
            break;
        case OP_START:
            changed = cmd_start(store, tokens, count);
            break;
        case OP_STOP:
            changed = cmd_stop(store, tokens, count);
            break;
        case OP_ALARM:
            changed = cmd_alarm(store, tokens, count);
            break;
        default:
            changed = 0;
            break;
    }
    return changed;
}

int run_engine(FILE *input) {
    Store store;
    store_init(&store);
    History *history = (History *)malloc(sizeof(History));
    if (history == NULL) {
        return 0;
    }
    history_init(history);
    char line[512];
    char tokens[MAX_TOKENS][TOKEN_LEN];
    while (fgets(line, (int)sizeof(line), input) != NULL) {
        int count = 0;
        tokenize_line(line, tokens, &count);
        if (count == 0) {
            continue;
        }
        const char *command = tokens[0];
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        if (strcmp(command, "UNDO") == 0) {
            history_undo(history, &store);
            continue;
        }
        Operation op = find_operation(command);
        if (op != OP_NONE) {
            Store snapshot = store;
            int ok = apply_operation(op, &store, tokens, count);
            if (ok) {
                history_push(history, &snapshot);
            }
            continue;
        }
        if (strcmp(command, "QUERY") == 0) {
            cmd_query(&store, tokens, count);
        } else if (strcmp(command, "RANK") == 0) {
            cmd_rank(&store, tokens, count);
        } else if (strcmp(command, "STATS") == 0) {
            cmd_stats(&store, tokens, count);
        } else {
            printf("ERR CMD\n");
        }
    }
    free(history);
    return 0;
}

int main(void) {
    return run_engine(stdin);
}
