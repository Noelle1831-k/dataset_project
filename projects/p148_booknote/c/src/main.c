#include "app.h"

static void list_command(Store *store, char (*args)[MAX_RAW_LEN], int argc) {
    if (argc != 1) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    if (!valid_id(args[0])) {
        printf("ERR BAD_ID\n");
        return;
    }
    list_notes(store, args[0]);
}

static void search_command(Store *store, char (*args)[MAX_RAW_LEN], int argc) {
    if (argc != 2) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    if (!valid_id(args[0])) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (!valid_token(args[1])) {
        printf("ERR BAD_TOKEN\n");
        return;
    }
    search_notes(store, args[0], args[1]);
}

static void rank_command(Store *store, char (*args)[MAX_RAW_LEN], int argc) {
    if (argc != 2) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    if (!valid_id(args[0])) {
        printf("ERR BAD_ID\n");
        return;
    }
    int k = 0;
    if (!parse_uint(args[1], 1, MAX_UNDO, &k)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    rank_notes(store, args[0], k);
}

static void stats_command(Store *store, char (*args)[MAX_RAW_LEN], int argc) {
    if (argc != 1) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    if (!valid_id(args[0])) {
        printf("ERR BAD_ID\n");
        return;
    }
    stats_line(store, args[0]);
}

static void tops_command(Store *store, char (*args)[MAX_RAW_LEN], int argc) {
    if (argc != 1) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    int k = 0;
    if (!parse_uint(args[0], 1, MAX_UNDO, &k)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    top_books(store, k);
}

int dispatch(Store *store, char tokens[][MAX_RAW_LEN], int count) {
    char command[MAX_RAW_LEN];
    upper_copy(tokens[0], command, sizeof(command));
    char (*args)[MAX_RAW_LEN] = tokens + 1;
    int argc = count - 1;
    if (strcmp(command, "BOOK") == 0) {
        handle_book(store, args, argc);
    } else if (strcmp(command, "NOTE") == 0) {
        handle_note(store, args, argc);
    } else if (strcmp(command, "REVISE") == 0) {
        handle_revise(store, args, argc);
    } else if (strcmp(command, "DEL") == 0) {
        handle_del(store, args, argc);
    } else if (strcmp(command, "UNDO") == 0) {
        handle_undo(store, args, argc);
    } else if (strcmp(command, "LIST") == 0) {
        list_command(store, args, argc);
    } else if (strcmp(command, "SEARCH") == 0) {
        search_command(store, args, argc);
    } else if (strcmp(command, "RANK") == 0) {
        rank_command(store, args, argc);
    } else if (strcmp(command, "STATS") == 0) {
        stats_command(store, args, argc);
    } else if (strcmp(command, "TOPS") == 0) {
        tops_command(store, args, argc);
    } else if (strcmp(command, "QUIT") == 0) {
        return 0;
    } else {
        printf("ERR UNKNOWN_CMD\n");
    }
    return 1;
}

int main(void) {
    Store *store = (Store *)calloc(1, sizeof(Store));
    if (store == NULL) {
        return 0;
    }
    char line[2048];
    char tokens[MAX_TOKENS][MAX_RAW_LEN];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        int keep = dispatch(store, tokens, count);
        if (keep == 0) {
            break;
        }
    }
    free(store);
    return 0;
}
