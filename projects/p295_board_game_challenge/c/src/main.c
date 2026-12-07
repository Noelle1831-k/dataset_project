#include "app.h"

#define MAX_TOKENS 32

static bool is_known_verb(const char *verb) {
    static const char *known[] = {"INIT", "PLACE", "MOVE", "UNDO",
                                  "QUERY", "PATH", "RANK", "STATS", "QUIT"};
    int total = (int)(sizeof(known) / sizeof(known[0]));
    int i = 0;
    while (i < total) {
        if (strcmp(verb, known[i]) == 0) {
            return true;
        }
        i += 1;
    }
    return false;
}

static void dispatch(Board *board, History *hist, char (*tokens)[MAX_TOKEN],
                     int count, char *out, size_t cap) {
    char verb[MAX_TOKEN];
    int args[4];
    verb_of(tokens, count, verb, sizeof(verb));
    if (!is_known_verb(verb)) {
        snprintf(out, cap, "ERR CMD");
        return;
    }
    if (strcmp(verb, "INIT") == 0) {
        if (!parse_args(&tokens[1], count - 1, 3, args)) {
            snprintf(out, cap, "ERR ARGS");
            return;
        }
        init_command(board, hist, args[0], args[1], args[2], out, cap);
        return;
    }
    if (board->rows <= 0 || board->cols <= 0) {
        snprintf(out, cap, "ERR NOINIT");
        return;
    }
    if (strcmp(verb, "PLACE") == 0) {
        if (!parse_args(&tokens[1], count - 1, 3, args)) {
            snprintf(out, cap, "ERR ARGS");
            return;
        }
        do_place(board, hist, args[0], args[1], args[2], out, cap);
        return;
    }
    if (strcmp(verb, "MOVE") == 0) {
        if (!parse_args(&tokens[1], count - 1, 2, args)) {
            snprintf(out, cap, "ERR ARGS");
            return;
        }
        do_move(board, hist, args[0], args[1], out, cap);
        return;
    }
    if (strcmp(verb, "UNDO") == 0) {
        if (count != 1) {
            snprintf(out, cap, "ERR ARGS");
            return;
        }
        history_undo(hist, board, out, cap);
        return;
    }
    if (strcmp(verb, "QUERY") == 0) {
        if (!parse_args(&tokens[1], count - 1, 4, args)) {
            snprintf(out, cap, "ERR ARGS");
            return;
        }
        range_query(board, args[0], args[1], args[2], args[3], out, cap);
        return;
    }
    if (strcmp(verb, "PATH") == 0) {
        if (!parse_args(&tokens[1], count - 1, 2, args)) {
            snprintf(out, cap, "ERR ARGS");
            return;
        }
        shortest_path(board, args[0], args[1], out, cap);
        return;
    }
    if (strcmp(verb, "RANK") == 0) {
        if (!parse_args(&tokens[1], count - 1, 1, args)) {
            snprintf(out, cap, "ERR ARGS");
            return;
        }
        rank_query(board, args[0], out, cap);
        return;
    }
    if (count != 1) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    stats_line(board, out, cap);
}

int main(void) {
    Board board;
    History hist;
    char line[4096];
    char tokens[MAX_TOKENS][MAX_TOKEN];
    char reply[REPLY_CAP];
    memset(&board, 0, sizeof(board));
    memset(&hist, 0, sizeof(hist));
    if (!history_init(&hist)) {
        return 1;
    }
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count <= 0) {
            continue;
        }
        char verb[MAX_TOKEN];
        verb_of(tokens, count, verb, sizeof(verb));
        if (strcmp(verb, "QUIT") == 0) {
            break;
        }
        dispatch(&board, &hist, tokens, count, reply, sizeof(reply));
        printf("%s\n", reply);
    }
    history_free(&hist);
    return 0;
}
