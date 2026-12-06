#include "app.h"

int main(void) {
    Store empire;
    store_init(&empire, 0, 0);
    char line[1024];
    char *tokens[16];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_line(line, tokens, 16);
        if (count < 0) {
            print_error("SYNTAX");
            continue;
        }
        if (count == 0) {
            continue;
        }
        uppercase_text(tokens[0]);
        if (strcmp(tokens[0], "INIT") == 0) {
            if (count != 3) {
                print_error("SYNTAX");
                continue;
            }
            int gold = 0;
            int food = 0;
            if (!parse_nonneg(tokens[1], &gold) || gold > 1000000000) {
                print_error("ARG");
                continue;
            }
            if (!parse_nonneg(tokens[2], &food) || food > 1000000000) {
                print_error("ARG");
                continue;
            }
            store_init(&empire, gold, food);
            printf("OK INIT %d %d 0\n", gold, food);
        } else if (strcmp(tokens[0], "ADD") == 0) {
            mutations_add(&empire, tokens, count);
        } else if (strcmp(tokens[0], "TRAIN") == 0) {
            mutations_train(&empire, tokens, count);
        } else if (strcmp(tokens[0], "ATTACK") == 0) {
            mutations_attack(&empire, tokens, count);
        } else if (strcmp(tokens[0], "RAZE") == 0) {
            mutations_raze(&empire, tokens, count);
        } else if (strcmp(tokens[0], "UNDO") == 0) {
            if (count != 2) {
                print_error("SYNTAX");
                continue;
            }
            int steps = 0;
            if (!parse_int(tokens[1], &steps) || steps < 1 || steps > 1000000) {
                print_error("ARG");
                continue;
            }
            int actual = history_undo(&empire, steps);
            if (actual == 0) {
                print_error("HISTORY");
            } else {
                printf("OK UNDO %d %d\n", actual, history_size(&empire));
            }
        } else if (strcmp(tokens[0], "QUERY") == 0) {
            query_run(&empire, tokens, count);
        } else if (strcmp(tokens[0], "RANK") == 0) {
            ranking_run(&empire, tokens, count);
        } else if (strcmp(tokens[0], "STATS") == 0) {
            analytics_run(&empire, count);
        } else if (strcmp(tokens[0], "QUIT") == 0) {
            if (count != 1) {
                print_error("SYNTAX");
                continue;
            }
            break;
        } else {
            print_error("COMMAND");
        }
    }
    return 0;
}
