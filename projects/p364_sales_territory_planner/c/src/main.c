#include "app.h"

static void print_error(int code) {
    printf("ERR %s\n", error_name(code));
}

static void dispatch(Store *store, History *history, Decoded *decoded) {
    char out[MAX_LINE];
    int code = ERR_NONE;
    if (strcmp(decoded->command, "ADD") == 0) {
        code = add_territory(store, history, decoded->args, decoded->argc, out, sizeof(out));
    } else if (strcmp(decoded->command, "ASSIGN") == 0) {
        code = assign_rep(store, history, decoded->args, decoded->argc, out, sizeof(out));
    } else if (strcmp(decoded->command, "UPDATE") == 0) {
        code = update_quota(store, history, decoded->args, decoded->argc, out, sizeof(out));
    } else if (strcmp(decoded->command, "RECORD") == 0) {
        code = record_sales(store, history, decoded->args, decoded->argc, out, sizeof(out));
    } else if (strcmp(decoded->command, "DELETE") == 0) {
        code = delete_territory(store, history, decoded->args, decoded->argc, out, sizeof(out));
    } else if (strcmp(decoded->command, "UNDO") == 0) {
        code = undo_last(store, history, decoded->args, decoded->argc, out, sizeof(out));
    } else if (strcmp(decoded->command, "LIST") == 0) {
        int count = 0;
        code = list_query(store, decoded->args, decoded->argc, &count);
        if (code == ERR_NONE) {
            printf("END LIST %d\n", count);
            return;
        }
    } else if (strcmp(decoded->command, "RANK") == 0) {
        int count = 0;
        code = rank_query(store, decoded->args, decoded->argc, &count);
        if (code == ERR_NONE) {
            printf("END RANK %d\n", count);
            return;
        }
    } else if (strcmp(decoded->command, "STATS") == 0) {
        if (decoded->argc != 0) {
            code = ERR_SYNTAX;
        } else {
            stats_lines(store);
            return;
        }
    } else {
        code = ERR_SYNTAX;
    }
    if (code == ERR_NONE) {
        printf("%s\n", out);
    } else {
        print_error(code);
    }
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Decoded decoded;
        if (!decode_command(line, &decoded)) {
            continue;
        }
        if (!decoded.valid) {
            print_error(ERR_SYNTAX);
            continue;
        }
        if (strcmp(decoded.command, "QUIT") == 0) {
            break;
        }
        dispatch(&store, &history, &decoded);
    }
    return 0;
}
