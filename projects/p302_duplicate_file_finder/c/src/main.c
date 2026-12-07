#include "app.h"

static const char *kind_name(int kind) {
    if (kind == HIST_ADD) {
        return "ADD";
    }
    if (kind == HIST_UPDATE) {
        return "UPDATE";
    }
    return "DELETE";
}

int main(void) {
    FileStore store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[8192];
    char *args[12];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t argc = tokenize(line, args, 12);
        if (argc == 0) {
            continue;
        }
        if (strcmp(args[0], "QUIT") == 0) {
            if (argc > 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        if (strcmp(args[0], "ADD") == 0) {
            char out[64];
            add_file(&store, &history, args + 1, argc - 1, out, sizeof(out));
            printf("%s\n", out);
        } else if (strcmp(args[0], "UPDATE") == 0) {
            char out[64];
            update_file(&store, &history, args + 1, argc - 1, out, sizeof(out));
            printf("%s\n", out);
        } else if (strcmp(args[0], "DELETE") == 0) {
            char out[64];
            delete_file(&store, &history, args + 1, argc - 1, out, sizeof(out));
            printf("%s\n", out);
        } else if (strcmp(args[0], "UNDO") == 0) {
            if (argc != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            int kind = 0;
            int id = 0;
            if (!history_undo(&history, &store, &kind, &id)) {
                printf("ERR EMPTY\n");
            } else {
                printf("OK UNDO %s %d\n", kind_name(kind), id);
            }
        } else if (strcmp(args[0], "LIST") == 0) {
            long long low = 0;
            long long high = 0;
            if (argc != 3) {
                printf("ERR SYNTAX\n");
            } else if (!parse_size(args[1], &low) || !parse_size(args[2], &high)) {
                printf("ERR ARG\n");
            } else if (low > high) {
                printf("ERR RANGE\n");
            } else {
                print_list(&store, low, high);
            }
        } else if (strcmp(args[0], "DUPS") == 0) {
            if (argc != 2) {
                printf("ERR SYNTAX\n");
            } else if (!valid_kind(args[1])) {
                printf("ERR ARG\n");
            } else {
                print_duplicates(store.files, store.count, args[1]);
            }
        } else if (strcmp(args[0], "STATS") == 0) {
            if (argc != 1) {
                printf("ERR SYNTAX\n");
            } else {
                print_stats(&store);
            }
        } else {
            printf("ERR CMD\n");
        }
    }
    return 0;
}
