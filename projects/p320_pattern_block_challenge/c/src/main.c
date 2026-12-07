#include "app.h"

static AppState game;

static void print_error(const char *code) {
    printf("ERR %s\n", code);
}

static void run_init(char *tokens[], int count) {
    if (count != 3) {
        print_error("ARGS");
        return;
    }
    int width = 0;
    int height = 0;
    if (!parse_int_token(tokens[1], &width) ||
        !parse_int_token(tokens[2], &height)) {
        print_error("ARGS");
        return;
    }
    if (width < 1 || width > 40 || height < 1 || height > 40) {
        print_error("RANGE");
        return;
    }
    reset_state(&game, width, height);
    printf("OK INIT %d %d\n", width, height);
}

static void run_add(char *tokens[], int count) {
    if (count != 4) {
        print_error("ARGS");
        return;
    }
    if (!valid_id(tokens[1])) {
        print_error("ID");
        return;
    }
    if (!valid_shape(tokens[2])) {
        print_error("SHAPE");
        return;
    }
    int size = 0;
    if (!parse_int_token(tokens[3], &size)) {
        print_error("ARGS");
        return;
    }
    cmd_add(&game, tokens[1], tokens[2], size);
}

static void run_place(char *tokens[], int count) {
    if (count != 5) {
        print_error("ARGS");
        return;
    }
    int x = 0;
    int y = 0;
    int rot = 0;
    if (!parse_int_token(tokens[2], &x) || !parse_int_token(tokens[3], &y) ||
        !parse_int_token(tokens[4], &rot)) {
        print_error("ARGS");
        return;
    }
    cmd_place(&game, tokens[1], x, y, rot);
}

static void run_remove(char *tokens[], int count) {
    if (count != 2) {
        print_error("ARGS");
        return;
    }
    cmd_remove(&game, tokens[1]);
}

static void run_undo(char *tokens[], int count) {
    if (count > 2) {
        print_error("ARGS");
        return;
    }
    int steps = 1;
    if (count == 2 && !parse_int_token(tokens[1], &steps)) {
        print_error("ARGS");
        return;
    }
    if (steps < 1) {
        print_error("RANGE");
        return;
    }
    int done = undo_many(&game, steps);
    printf("OK UNDO %d\n", done);
}

static void run_query(char *tokens[], int count) {
    if (count < 2) {
        print_error("ARGS");
        return;
    }
    const char *topic = tokens[1];
    if (strcmp(topic, "BOARD") == 0) {
        if (count != 2) {
            print_error("ARGS");
            return;
        }
        query_board(&game);
    } else if (strcmp(topic, "PIECE") == 0) {
        if (count != 3) {
            print_error("ARGS");
            return;
        }
        query_piece(&game, tokens[2]);
    } else if (strcmp(topic, "FREE") == 0) {
        if (count != 2) {
            print_error("ARGS");
            return;
        }
        query_free(&game);
    } else if (strcmp(topic, "TOP") == 0) {
        if (count != 3) {
            print_error("ARGS");
            return;
        }
        int limit = 0;
        if (!parse_int_token(tokens[2], &limit)) {
            print_error("ARGS");
            return;
        }
        if (limit < 1) {
            print_error("RANGE");
            return;
        }
        query_top(&game, limit);
    } else if (strcmp(topic, "HINT") == 0) {
        if (count != 2) {
            print_error("ARGS");
            return;
        }
        query_hint(&game);
    } else {
        print_error("CMD");
    }
}

int main(void) {
    char line[1024];
    char *tokens[MAX_TOKENS];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (count != 1) {
                print_error("ARGS");
                continue;
            }
            break;
        }
        if (strcmp(tokens[0], "INIT") == 0) {
            run_init(tokens, count);
            continue;
        }
        if (!game.initialized) {
            print_error("STATE");
            continue;
        }
        if (strcmp(tokens[0], "ADD") == 0) {
            run_add(tokens, count);
        } else if (strcmp(tokens[0], "PLACE") == 0) {
            run_place(tokens, count);
        } else if (strcmp(tokens[0], "REMOVE") == 0) {
            run_remove(tokens, count);
        } else if (strcmp(tokens[0], "UNDO") == 0) {
            run_undo(tokens, count);
        } else if (strcmp(tokens[0], "QUERY") == 0) {
            run_query(tokens, count);
        } else if (strcmp(tokens[0], "STATS") == 0) {
            if (count != 1) {
                print_error("ARGS");
            } else {
                cmd_stats(&game);
            }
        } else {
            print_error("CMD");
        }
    }
    return 0;
}
