#include "app.h"

static void dispatch(char *toks[], int n, Board *b, History *h, Stats *s) {
    char out[OUT_SIZE];
    const char *cmd = toks[0];
    int no_args;
    if (strcmp(cmd, "INIT") == 0) {
        int rows = 0;
        int cols = 0;
        if (n != 3 || !parse_int(toks[1], &rows) || !parse_int(toks[2], &cols)) {
            printf("ERR ARG\n");
            return;
        }
        do_init(b, h, s, rows, cols, out);
        printf("%s\n", out);
        return;
    }
    if (strcmp(cmd, "SET") == 0) {
        int r = 0;
        int c = 0;
        int value = 0;
        if (n != 4 || !parse_int(toks[1], &r) || !parse_int(toks[2], &c) ||
            !parse_int(toks[3], &value)) {
            printf("ERR ARG\n");
            return;
        }
        do_set(b, h, s, r, c, value, out);
        printf("%s\n", out);
        return;
    }
    if (strcmp(cmd, "CLICK") == 0) {
        int r = 0;
        int c = 0;
        if (n != 3 || !parse_int(toks[1], &r) || !parse_int(toks[2], &c)) {
            printf("ERR ARG\n");
            return;
        }
        do_click(b, h, s, r, c, out);
        printf("%s\n", out);
        return;
    }
    no_args = strcmp(cmd, "UNDO") == 0 || strcmp(cmd, "SOLVE") == 0 ||
              strcmp(cmd, "STATE") == 0 || strcmp(cmd, "COUNT") == 0 ||
              strcmp(cmd, "EVAL") == 0 || strcmp(cmd, "STATS") == 0;
    if (no_args && n != 1) {
        printf("ERR ARG\n");
        return;
    }
    if (!b->active) {
        printf("ERR STATE\n");
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        do_undo(b, h, s, out);
        printf("%s\n", out);
    } else if (strcmp(cmd, "SOLVE") == 0) {
        PressList presses;
        int i;
        s->solves += 1;
        if (!solve_board(b, &presses)) {
            printf("SOLVE NONE\n");
            return;
        }
        printf("SOLVE %d\n", presses.size);
        for (i = 0; i < presses.size; i += 1) {
            printf("PRESS %d %d\n", presses.items[i].r, presses.items[i].c);
        }
    } else if (strcmp(cmd, "STATE") == 0) {
        query_render_state(b);
    } else if (strcmp(cmd, "COUNT") == 0) {
        query_count_report(b, out);
        printf("%s\n", out);
    } else if (strcmp(cmd, "EVAL") == 0) {
        analytics_eval_report(b, out);
        printf("%s\n", out);
    } else if (strcmp(cmd, "STATS") == 0) {
        analytics_stats_report(b, h, s, out);
        printf("%s\n", out);
    } else {
        printf("ERR CMD\n");
    }
}

int main(void) {
    Board board;
    History hist;
    Stats stats;
    char line[1024];
    memset(&board, 0, sizeof(board));
    hist_clear(&hist);
    stats_reset(&stats);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *toks[MAX_TOK];
        int n = tokenize(line, toks, MAX_TOK);
        if (n == 0) {
            continue;
        }
        if (strcmp(toks[0], "QUIT") == 0) {
            if (n != 1) {
                printf("ERR ARG\n");
                continue;
            }
            break;
        }
        dispatch(toks, n, &board, &hist, &stats);
    }
    return 0;
}
