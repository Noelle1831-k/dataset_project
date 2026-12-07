#include "app.h"

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

static int run_command(Store *store, char *line) {
    char *tokens[80];
    int count = line_split(line, tokens, 80);
    if (count == 0) {
        return 1;
    }
    const char *command = tokens[0];
    if (strcmp(command, "QUIT") == 0) {
        if (count == 1) {
            return 0;
        }
        fail("ARGS");
        return 1;
    }
    if (strcmp(command, "INIT") == 0) {
        if (count < 2) {
            fail("ARGS");
            return 1;
        }
        if (!valid_id(tokens[1])) {
            fail("BAD_ID");
            return 1;
        }
        if (count < 4) {
            fail("ARGS");
            return 1;
        }
        int rows = parse_int(tokens[2], 1, 50);
        int cols = parse_int(tokens[3], 1, 50);
        if (rows < 1 || cols < 1 || rows * cols > 2500 || count != 4 + rows) {
            fail("ARGS");
            return 1;
        }
        char *cells[MAX_DIM];
        const char *allowed = "._#PE*T";
        int y;
        for (y = 0; y < rows; y += 1) {
            char *row = tokens[4 + y];
            if ((int)strlen(row) != cols) {
                fail("ARGS");
                return 1;
            }
            int x;
            for (x = 0; x < cols; x += 1) {
                if (strchr(allowed, row[x]) == NULL) {
                    fail("ARGS");
                    return 1;
                }
            }
            cells[y] = row;
        }
        if (store_find(store, tokens[1]) != NULL) {
            fail("EXISTS");
            return 1;
        }
        int added = store_add(store, tokens[1], rows, cols, cells);
        if (added == 1) {
            fail("BAD_LEVEL");
        } else if (added == 2) {
            fail("LIMIT");
        } else {
            printf("OK INIT %s\n", tokens[1]);
        }
        return 1;
    }
    if (strcmp(command, "MOVE") == 0) {
        if (count != 4) {
            fail("ARGS");
            return 1;
        }
        Level *level = store_find(store, tokens[1]);
        char direction = (char)parse_dir(tokens[2]);
        int steps = parse_int(tokens[3], 1, 99);
        if (level == NULL) {
            fail("NO_LEVEL");
        } else if (direction == 0) {
            fail("BAD_DIR");
        } else if (steps < 0) {
            fail("RANGE");
        } else if (level->status == 1) {
            fail("SOLVED");
        } else {
            apply_move(level, direction, steps);
            const char *status = level->status == 1 ? "SOLVED" : "PLAYING";
            printf("OK MOVE %s %d %d %d %d %s\n", level->id, level->px,
                   level->py, level->moves, level->score, status);
        }
        return 1;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (count != 2) {
            fail("ARGS");
            return 1;
        }
        Level *level = store_find(store, tokens[1]);
        if (level == NULL) {
            fail("NO_LEVEL");
        } else if (!history_undo(level)) {
            fail("NO_HISTORY");
        } else {
            printf("OK UNDO %s\n", level->id);
        }
        return 1;
    }
    if (strcmp(command, "STATE") == 0) {
        if (count != 2) {
            fail("ARGS");
            return 1;
        }
        Level *level = store_find(store, tokens[1]);
        if (level == NULL) {
            fail("NO_LEVEL");
        } else {
            print_state(level);
        }
        return 1;
    }
    if (strcmp(command, "RANK") == 0) {
        if (count != 2) {
            fail("ARGS");
            return 1;
        }
        int top_k = parse_int(tokens[1], 1, 100);
        if (top_k < 0) {
            fail("RANGE");
            return 1;
        }
        print_rank(store, top_k);
        return 1;
    }
    if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            fail("ARGS");
        } else {
            print_stats(store);
        }
        return 1;
    }
    if (strcmp(command, "DELETE") == 0) {
        if (count != 2) {
            fail("ARGS");
            return 1;
        }
        if (!store_delete(store, tokens[1])) {
            fail("NO_LEVEL");
        } else {
            printf("OK DELETE %s\n", tokens[1]);
        }
        return 1;
    }
    fail("UNKNOWN");
    return 1;
}

int main(void) {
    Store *store = store_new();
    if (store == NULL) {
        return 1;
    }
    char line[4096];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        if (!run_command(store, line)) {
            break;
        }
    }
    store_free(store);
    return 0;
}
