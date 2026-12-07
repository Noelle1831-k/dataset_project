#include "app.h"

int main(void) {
    Store store;
    static History history;
    store_init(&store);
    history_init(&history);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[16];
        int count = tokenize_line(line, tokens, 16);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (count == 1) {
                break;
            }
            printf("ERR ARGS\n");
            continue;
        }
        char output[8192];
        if (strcmp(tokens[0], "ADD") == 0 || strcmp(tokens[0], "SET") == 0 ||
            strcmp(tokens[0], "DEL") == 0) {
            Store snapshot;
            store_copy(&store, &snapshot);
            const char *error = apply_mutation(&store, tokens, count, output,
                                               sizeof(output));
            if (error != NULL) {
                printf("ERR %s\n", error);
            } else {
                history_push(&history, &snapshot);
                printf("%s\n", output);
            }
            continue;
        }
        const char *error = NULL;
        if (strcmp(tokens[0], "UNDO") == 0) {
            if (count != 1) {
                error = "ARGS";
            } else {
                error = undo_last(&store, &history, output, sizeof(output));
            }
        } else if (strcmp(tokens[0], "BLEND") == 0) {
            int pos;
            if (count != 2) {
                error = "ARGS";
            } else {
                error = parse_int(tokens[1], 0, 1000, &pos);
            }
            if (error == NULL) {
                int color[4];
                if (!blend_color(&store, pos, color)) {
                    error = "EMPTY";
                } else {
                    snprintf(output, sizeof(output), "OK BLEND %d %d %d %d",
                             color[0], color[1], color[2], color[3]);
                }
            }
        } else if (strcmp(tokens[0], "LIST") == 0) {
            if (count != 1) {
                error = "ARGS";
            } else {
                print_listing(&store);
                continue;
            }
        } else if (strcmp(tokens[0], "TOP") == 0) {
            int top_count;
            if (count != 2) {
                error = "ARGS";
            } else {
                error = parse_int(tokens[1], 1, 50, &top_count);
            }
            if (error == NULL) {
                error = format_top(&store, top_count, output, sizeof(output));
            }
        } else if (strcmp(tokens[0], "STATS") == 0) {
            if (count != 1) {
                error = "ARGS";
            } else {
                error = format_stats(&store, output, sizeof(output));
            }
        } else {
            error = "CMD";
        }
        if (error != NULL) {
            printf("ERR %s\n", error);
        } else {
            printf("%s\n", output);
        }
    }
    return 0;
}
