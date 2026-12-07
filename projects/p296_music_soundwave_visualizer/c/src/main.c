#include "app.h"

#include <ctype.h>

static void upper_text(char *text) {
    for (int index = 0; text[index] != '\0'; index += 1) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}

static void dispatch(Store *store, History *history, int argc, char **argv) {
    char out[OUT_LEN];
    char command[ID_LEN];
    if (argc < 1 || strlen(argv[0]) >= sizeof(command)) {
        printf("ERR UNKNOWN_CMD\n");
        return;
    }
    strcpy(command, argv[0]);
    upper_text(command);
    int count = argc - 1;
    char **args = argv + 1;
    if (strcmp(command, "DEF") == 0) {
        op_def(store, history, count, args, out);
        printf("%s\n", out);
    } else if (strcmp(command, "PUSH") == 0) {
        op_push(store, history, count, args, out);
        printf("%s\n", out);
    } else if (strcmp(command, "VIEW") == 0) {
        op_view(store, history, count, args, out);
        printf("%s\n", out);
    } else if (strcmp(command, "DROP") == 0) {
        op_drop(store, history, count, args, out);
        printf("%s\n", out);
    } else if (strcmp(command, "SHOW") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
        } else {
            Track *track = store_find(store, args[0]);
            if (track == NULL) {
                printf("ERR NOT_FOUND\n");
            } else {
                show_lines(track, out);
                printf("%s\n", out);
            }
        }
    } else if (strcmp(command, "TOP") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
        } else {
            int k = 0;
            if (!parse_int(args[0], &k) || !in_range(k, 1, 1000)) {
                printf("ERR RANGE\n");
            } else {
                const Track *ordered[MAX_TRACKS];
                int total = rank_all(store, ordered);
                int limit = k < total ? k : total;
                printf("TOP %d\n", limit);
                for (int index = 0; index < limit; index += 1) {
                    Summary summary;
                    track_summary(ordered[index], &summary);
                    printf("%d %s %s energy=%lld peak=%d rms=%d\n", index + 1,
                           ordered[index]->id, ordered[index]->title,
                           summary.energy, summary.peak, summary.rms);
                }
            }
        }
    } else if (strcmp(command, "STATS") == 0) {
        if (count != 0) {
            printf("ERR SYNTAX\n");
        } else {
            stats_line(store, out);
            printf("%s\n", out);
        }
    } else if (strcmp(command, "UNDO") == 0) {
        if (count != 0) {
            printf("ERR SYNTAX\n");
        } else {
            undo(store, history, out);
            printf("%s\n", out);
        }
    } else {
        printf("ERR UNKNOWN_CMD\n");
    }
}

int main(void) {
    Store store;
    History history;
    char line[1024];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[TOKEN_MAX];
        int argc = split_tokens(line, tokens, TOKEN_MAX);
        if (argc == 0) {
            continue;
        }
        char command[ID_LEN];
        if (strlen(tokens[0]) < sizeof(command)) {
            strcpy(command, tokens[0]);
            upper_text(command);
            if (strcmp(command, "QUIT") == 0) {
                break;
            }
        }
        dispatch(&store, &history, argc, tokens);
    }
    return 0;
}
