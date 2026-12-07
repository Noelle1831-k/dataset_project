#include "app.h"

static const int DEFAULT_CAP = 4;

static void handle_init(Store *store, char *args[], int count) {
    if (count > 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    int cap = DEFAULT_CAP;
    if (count == 1) {
        int value = 0;
        if (!parse_int_arg(args[0], &value)) {
            printf("ERR ARG\n");
            return;
        }
        if (value < 1 || value > 12) {
            printf("ERR RANGE\n");
            return;
        }
        cap = value;
    }
    store_reset(store, cap);
    printf("OK INIT cap=%d\n", cap);
}

static int dispatch(Store *store, char *line) {
    char *tokens[MAX_TOKENS];
    int count = split_line(line, tokens, MAX_TOKENS);
    if (count == 0) {
        return 0;
    }
    char command[32];
    store_copy_text(command, sizeof(command), tokens[0]);
    for (size_t index = 0; command[index] != '\0'; index += 1) {
        char ch = command[index];
        if (ch >= 'a' && ch <= 'z') {
            command[index] = (char)(ch - 'a' + 'A');
        }
    }
    char *args[MAX_TOKENS];
    int arg_count = count - 1;
    for (int index = 0; index < arg_count; index += 1) {
        args[index] = tokens[index + 1];
    }
    if (strcmp(command, "QUIT") == 0) {
        return 1;
    }
    if (strcmp(command, "INIT") == 0) {
        handle_init(store, args, arg_count);
        return 0;
    }
    if (strcmp(command, "ADDCLASS") == 0) {
        mutation_add(store, args, arg_count);
        return 0;
    }
    if (strcmp(command, "UPDATE") == 0) {
        mutation_update(store, args, arg_count);
        return 0;
    }
    if (strcmp(command, "PICK") == 0) {
        mutation_pick(store, args, arg_count);
        return 0;
    }
    if (strcmp(command, "DROP") == 0) {
        mutation_drop(store, args, arg_count);
        return 0;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (arg_count != 0) {
            printf("ERR SYNTAX\n");
        } else {
            history_undo(store);
        }
        return 0;
    }
    if (strcmp(command, "EVAL") == 0) {
        if (arg_count != 0) {
            printf("ERR SYNTAX\n");
        } else {
            analytics_eval(store);
        }
        return 0;
    }
    if (strcmp(command, "QUERY") == 0) {
        if (arg_count != 1) {
            printf("ERR SYNTAX\n");
            return 0;
        }
        const char *role = canonical_role(args[0]);
        if (role == NULL) {
            printf("ERR ROLE\n");
        } else {
            query_role(store, role);
        }
        return 0;
    }
    if (strcmp(command, "RANK") == 0) {
        if (arg_count != 1) {
            printf("ERR SYNTAX\n");
            return 0;
        }
        int k = 0;
        if (!parse_int_arg(args[0], &k)) {
            printf("ERR ARG\n");
            return 0;
        }
        if (k < 1) {
            printf("ERR RANGE\n");
            return 0;
        }
        ranking_top(store, k);
        return 0;
    }
    if (strcmp(command, "STATS") == 0) {
        if (arg_count != 0) {
            printf("ERR SYNTAX\n");
        } else {
            analytics_stats(store);
        }
        return 0;
    }
    printf("ERR UNKNOWN\n");
    return 0;
}

void run_stream(Store *store, FILE *source) {
    char line[4096];
    while (fgets(line, sizeof(line), source) != NULL) {
        if (dispatch(store, line)) {
            break;
        }
    }
}

int main(void) {
    Store store;
    store_init(&store, DEFAULT_CAP);
    run_stream(&store, stdin);
    return 0;
}
