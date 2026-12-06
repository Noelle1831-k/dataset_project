#include "app.h"

static void handle_add(Store *store, char *tokens[], int count) {
    int rows = 0;
    int cols = 0;
    int seed = 0;
    Puzzle *created;
    if (count != 6) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parser_valid_id(tokens[1]) || !parser_valid_category(tokens[2])) {
        printf("ERR ARG\n");
        return;
    }
    if (!parser_int(tokens[3], &rows) || !parser_in_range(rows, 1, MAX_SIDE)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parser_int(tokens[4], &cols) || !parser_in_range(cols, 1, MAX_SIDE)) {
        printf("ERR ARG\n");
        return;
    }
    if (rows * cols > MAX_CELLS) {
        printf("ERR DOMAIN\n");
        return;
    }
    if (!parser_int(tokens[5], &seed) || !parser_in_range(seed, 0, 1000000)) {
        printf("ERR ARG\n");
        return;
    }
    if (store_find(store, tokens[1]) != NULL) {
        printf("ERR EXISTS\n");
        return;
    }
    created = store_add(store, tokens[1], tokens[2], rows, cols, seed);
    if (created == NULL) {
        printf("ERR EXISTS\n");
        return;
    }
    printf("ADD %s %d %d\n", created->id, created->n,
           analytics_completion_pct(created));
}

static void handle_swap(Store *store, char *tokens[], int count) {
    Puzzle *puzzle;
    int first = 0;
    int second = 0;
    if (count != 4) {
        printf("ERR ARGS\n");
        return;
    }
    puzzle = store_find(store, tokens[1]);
    if (puzzle == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    if (!parser_int(tokens[2], &first) || !parser_in_range(first, 0, puzzle->n - 1)) {
        printf("ERR RANGE\n");
        return;
    }
    if (!parser_int(tokens[3], &second) || !parser_in_range(second, 0, puzzle->n - 1)) {
        printf("ERR RANGE\n");
        return;
    }
    if (first == second) {
        printf("ERR SAME\n");
        return;
    }
    mutations_swap(puzzle, first, second);
    printf("SWAP %s %d\n", puzzle->id, analytics_completion_pct(puzzle));
}

static void handle_rotate(Store *store, char *tokens[], int count) {
    Puzzle *puzzle;
    int slot = 0;
    int degrees = 0;
    if (count != 4) {
        printf("ERR ARGS\n");
        return;
    }
    puzzle = store_find(store, tokens[1]);
    if (puzzle == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    if (!parser_int(tokens[2], &slot) || !parser_in_range(slot, 0, puzzle->n - 1)) {
        printf("ERR RANGE\n");
        return;
    }
    if (!parser_int(tokens[3], &degrees) ||
        (degrees != 90 && degrees != 180 && degrees != 270)) {
        printf("ERR ARG\n");
        return;
    }
    mutations_rotate(puzzle, slot, degrees);
    printf("ROTATE %s %d\n", puzzle->id, analytics_completion_pct(puzzle));
}

static void handle_hint(Store *store, char *tokens[], int count) {
    Puzzle *puzzle;
    int kind = 0;
    int first = 0;
    int second = 0;
    int gain = 0;
    if (count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    puzzle = store_find(store, tokens[1]);
    if (puzzle == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    mutations_hint(puzzle, &kind, &first, &second, &gain);
    if (kind == 1) {
        printf("HINT ROTATE %d %d\n", first, gain);
    } else if (kind == 2) {
        printf("HINT SWAP %d %d %d\n", first, second, gain);
    } else {
        printf("HINT NONE\n");
    }
}

static void handle_solve(Store *store, char *tokens[], int count) {
    Puzzle *puzzle;
    int moves;
    if (count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    puzzle = store_find(store, tokens[1]);
    if (puzzle == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    moves = mutations_solve(puzzle);
    printf("SOLVE %s %d %d\n", puzzle->id, moves,
           analytics_completion_pct(puzzle));
}

static void handle_undo(Store *store, char *tokens[], int count) {
    Puzzle *puzzle;
    int steps = 0;
    if (count != 3) {
        printf("ERR ARGS\n");
        return;
    }
    puzzle = store_find(store, tokens[1]);
    if (puzzle == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    if (!parser_int(tokens[2], &steps) || !parser_in_range(steps, 0, 100000)) {
        printf("ERR ARG\n");
        return;
    }
    if (steps > puzzle->history_length) {
        printf("ERR RANGE\n");
        return;
    }
    history_undo(puzzle, steps);
    printf("UNDO %s %d %d\n", puzzle->id, steps,
           analytics_completion_pct(puzzle));
}

static void handle_list(Store *store, char *tokens[], int count) {
    int limit = 0;
    int has_limit = 0;
    if (count != 2 && count != 3) {
        printf("ERR ARGS\n");
        return;
    }
    if (strcmp(tokens[1], "*") != 0 && !parser_valid_category(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    if (count == 3) {
        if (!parser_int(tokens[2], &limit) || !parser_in_range(limit, 0, 100)) {
            printf("ERR ARG\n");
            return;
        }
        has_limit = 1;
    }
    query_print_list(store, tokens[1], has_limit, limit);
}

static void handle_stats(Store *store, int count) {
    int puzzle_count = 0;
    int category_count = 0;
    int piece_count = 0;
    int solved_count = 0;
    int mean = 0;
    int median = 0;
    if (count != 1) {
        printf("ERR ARGS\n");
        return;
    }
    analytics_stats(store, &puzzle_count, &category_count, &piece_count,
                    &solved_count, &mean, &median);
    printf("STATS %d %d %d %d %d %d\n", puzzle_count, category_count,
           piece_count, solved_count, mean, median);
}

static void dispatch(Store *store, char *tokens[], int count) {
    if (strcmp(tokens[0], "ADD") == 0) {
        handle_add(store, tokens, count);
    } else if (strcmp(tokens[0], "SWAP") == 0) {
        handle_swap(store, tokens, count);
    } else if (strcmp(tokens[0], "ROTATE") == 0) {
        handle_rotate(store, tokens, count);
    } else if (strcmp(tokens[0], "HINT") == 0) {
        handle_hint(store, tokens, count);
    } else if (strcmp(tokens[0], "SOLVE") == 0) {
        handle_solve(store, tokens, count);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        handle_undo(store, tokens, count);
    } else if (strcmp(tokens[0], "LIST") == 0) {
        handle_list(store, tokens, count);
    } else if (strcmp(tokens[0], "STATS") == 0) {
        handle_stats(store, count);
    } else {
        printf("ERR UNKNOWN_CMD\n");
    }
}

int main(void) {
    Store *store = (Store *)malloc(sizeof(Store));
    char line[8192];
    char *tokens[10];
    if (store == NULL) {
        return 0;
    }
    store_init(store);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = parser_split(line, tokens, 10);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(store, tokens, count);
    }
    free(store);
    return 0;
}
