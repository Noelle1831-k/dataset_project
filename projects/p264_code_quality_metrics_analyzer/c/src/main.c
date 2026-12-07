#include "app.h"

static void make_args(const Tokens *tokens, Tokens *args) {
    args->count = 0;
    int index = 1;
    while (index < tokens->count && args->count < MAX_TOKENS) {
        snprintf(args->tok[args->count], MAX_TOKEN, "%s", tokens->tok[index]);
        args->count += 1;
        index += 1;
    }
}

static void route(Store *store, History *history, const Tokens *tokens) {
    Tokens args;
    make_args(tokens, &args);
    char command[MAX_TOKEN];
    upper_copy(tokens->tok[0], command);
    if (strcmp(command, "ADD") == 0) {
        char line[256];
        do_add(store, history, &args, line, sizeof(line));
        printf("%s\n", line);
    } else if (strcmp(command, "UPDATE") == 0) {
        char line[256];
        do_update(store, history, &args, line, sizeof(line));
        printf("%s\n", line);
    } else if (strcmp(command, "DEL") == 0 || strcmp(command, "REMOVE") == 0) {
        char line[256];
        do_delete(store, history, &args, line, sizeof(line));
        printf("%s\n", line);
    } else if (strcmp(command, "UNDO") == 0) {
        char line[256];
        do_undo(store, history, &args, line, sizeof(line));
        printf("%s\n", line);
    } else if (strcmp(command, "SHOW") == 0) {
        if (args.count != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        const Item *item = store_find(store, args.tok[0]);
        if (item == NULL) {
            printf("ERR NO_ENTITY\n");
            return;
        }
        char line[256];
        format_mod(item, line, sizeof(line));
        printf("%s\n", line);
    } else if (strcmp(command, "LIST") == 0) {
        print_list(store, &args);
    } else if (strcmp(command, "RANK") == 0) {
        print_rank(store, &args);
    } else if (strcmp(command, "STATS") == 0) {
        print_stats(store, &args);
    } else if (strcmp(command, "SCAN") == 0) {
        print_scan(store, &args);
    } else if (strcmp(command, "RECOMMEND") == 0) {
        print_recommend(store, &args);
    } else if (strcmp(command, "REPORT") == 0) {
        print_report(store, &args);
    } else {
        printf("ERR SYNTAX\n");
    }
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (is_blank(line)) {
            continue;
        }
        Tokens tokens;
        split_fields(line, &tokens);
        if (tokens.count <= 0) {
            continue;
        }
        char command[MAX_TOKEN];
        upper_copy(tokens.tok[0], command);
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        route(&store, &history, &tokens);
    }
    return 0;
}
