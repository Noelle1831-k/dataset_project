#include "app.h"

static void handle_init(Store *store, History *history, char **tokens, int count) {
    if (count != 4) {
        print_err(ERR_SYNTAX);
        return;
    }
    char athlete[32];
    char sport[32];
    int capacity = 0;
    if (!parse_name(tokens[1], MAX_ITEM_NAME, athlete)) {
        print_err(ERR_ARG);
        return;
    }
    if (!parse_name(tokens[2], MAX_ITEM_NAME, sport)) {
        print_err(ERR_ARG);
        return;
    }
    if (!parse_bounded(tokens[3], MIN_CAPACITY, MAX_CAPACITY, &capacity)) {
        print_err(ERR_ARG);
        return;
    }
    store_reset(store, athlete, sport, capacity);
    history_clear(history);
    printf("OK INIT\n");
}

static void handle_report(Store *store, History *history, const char *cmd, int count) {
    if (count != 1) {
        print_err(ERR_SYNTAX);
        return;
    }
    if (!store->ready) {
        print_err(ERR_NOINIT);
        return;
    }
    if (strcmp(cmd, "STATE") == 0) {
        print_state(store);
    } else if (strcmp(cmd, "STATS") == 0) {
        print_stats(store);
    } else {
        history_undo(store, history);
    }
}

static void handle_list(Store *store, char **tokens, int count) {
    if (count < 1 || count > 2) {
        print_err(ERR_SYNTAX);
        return;
    }
    if (!store->ready) {
        print_err(ERR_NOINIT);
        return;
    }
    int min_cost = 0;
    if (count == 2) {
        if (!parse_bounded(tokens[1], 0, MAX_CAPACITY, &min_cost)) {
            print_err(ERR_ARG);
            return;
        }
    }
    print_list(store, min_cost);
}

static void handle_top(Store *store, char **tokens, int count) {
    if (count != 2) {
        print_err(ERR_SYNTAX);
        return;
    }
    if (!store->ready) {
        print_err(ERR_NOINIT);
        return;
    }
    int limit = 0;
    if (!parse_bounded(tokens[1], 1, 1000, &limit)) {
        print_err(ERR_ARG);
        return;
    }
    print_top(store, limit);
}

static void handle_del(Store *store, History *history, char **tokens, int count) {
    if (count != 2) {
        print_err(ERR_SYNTAX);
        return;
    }
    if (!store->ready) {
        print_err(ERR_NOINIT);
        return;
    }
    int item_id = 0;
    if (!parse_id(tokens[1], &item_id)) {
        print_err(ERR_ARG);
        return;
    }
    delete_item(store, history, item_id);
}

static void handle_field_edit(Store *store, History *history, const char *cmd, char **tokens, int count) {
    if (count != 5) {
        print_err(ERR_SYNTAX);
        return;
    }
    if (!store->ready) {
        print_err(ERR_NOINIT);
        return;
    }
    int item_id = 0;
    char name[32];
    bool is_add = strcmp(cmd, "ADD") == 0;
    if (is_add) {
        if (!parse_name(tokens[1], MAX_ITEM_NAME, name)) {
            print_err(ERR_ARG);
            return;
        }
    } else if (!parse_id(tokens[1], &item_id)) {
        print_err(ERR_ARG);
        return;
    }
    int sets = 0;
    int reps = 0;
    int load = 0;
    bool ok = parse_bounded(tokens[2], 1, 20, &sets);
    ok = parse_bounded(tokens[3], 1, 100, &reps) && ok;
    ok = parse_bounded(tokens[4], 0, 500, &load) && ok;
    if (!ok) {
        print_err(ERR_ARG);
        return;
    }
    if (is_add) {
        add_item(store, history, name, sets, reps, load);
    } else {
        update_item(store, history, item_id, sets, reps, load);
    }
}

static void dispatch(Store *store, History *history, char **tokens, int count) {
    char cmd[32];
    upper_copy(cmd, tokens[0]);
    if (strcmp(cmd, "INIT") == 0) {
        handle_init(store, history, tokens, count);
    } else if (strcmp(cmd, "ADD") == 0 || strcmp(cmd, "UPDATE") == 0) {
        handle_field_edit(store, history, cmd, tokens, count);
    } else if (strcmp(cmd, "DEL") == 0) {
        handle_del(store, history, tokens, count);
    } else if (strcmp(cmd, "LIST") == 0) {
        handle_list(store, tokens, count);
    } else if (strcmp(cmd, "TOP") == 0) {
        handle_top(store, tokens, count);
    } else if (strcmp(cmd, "STATS") == 0 || strcmp(cmd, "STATE") == 0 || strcmp(cmd, "UNDO") == 0) {
        handle_report(store, history, cmd, count);
    } else {
        print_err(ERR_SYNTAX);
    }
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char cmd[32];
        upper_copy(cmd, tokens[0]);
        if (strcmp(cmd, "QUIT") == 0) {
            break;
        }
        dispatch(&store, &history, tokens, count);
    }
    return 0;
}
