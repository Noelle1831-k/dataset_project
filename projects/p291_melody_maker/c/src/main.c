#include "app.h"

static int err_line(char *out, int cap, const char *code)
{
    sb_add(out, cap, 0, "ERR %s", code);
    return -1;
}

int dispatch(Store *st, History *hist, char **tokens, int argc, char *out, int cap)
{
    char cmd[16];
    int code;
    int k;
    upper_copy(tokens[0], cmd, 16);
    if (strcmp(cmd, "LOAD") == 0) {
        if (argc != 2) {
            return err_line(out, cap, "SYNTAX");
        }
        return mut_load(st, hist, tokens[1], out, cap);
    }
    if (strcmp(cmd, "ADD") == 0) {
        if (argc != 5) {
            return err_line(out, cap, "SYNTAX");
        }
        return mut_add(st, hist, tokens[1], tokens[2], tokens[3], tokens[4], out, cap);
    }
    if (strcmp(cmd, "SET") == 0) {
        if (argc != 4) {
            return err_line(out, cap, "SYNTAX");
        }
        return mut_set(st, hist, tokens[1], tokens[2], tokens[3], out, cap);
    }
    if (strcmp(cmd, "DEL") == 0) {
        if (argc != 2) {
            return err_line(out, cap, "SYNTAX");
        }
        return mut_del(st, hist, tokens[1], out, cap);
    }
    if (strcmp(cmd, "COPY") == 0) {
        if (argc != 3) {
            return err_line(out, cap, "SYNTAX");
        }
        return mut_copy(st, hist, tokens[1], tokens[2], out, cap);
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (argc != 1) {
            return err_line(out, cap, "SYNTAX");
        }
        return history_undo(st, hist, out, cap);
    }
    if (strcmp(cmd, "LIST") == 0) {
        int rows[MAX_EVENTS];
        int n = 0;
        if (argc != 1 && argc != 3) {
            return err_line(out, cap, "SYNTAX");
        }
        code = argc == 1 ? query_select(st, 0, "", "", rows, MAX_EVENTS, &n)
                         : query_select(st, 1, tokens[1], tokens[2], rows, MAX_EVENTS, &n);
        if (code == 1) {
            return err_line(out, cap, "SYNTAX");
        }
        if (code == 2) {
            return err_line(out, cap, "RANGE");
        }
        query_render(st, rows, n, out, cap);
        return 0;
    }
    if (strcmp(cmd, "RANK") == 0) {
        RankRow rows[MAX_EVENTS];
        int n;
        int i;
        int used;
        k = 3;
        if (argc != 1 && argc != 2) {
            return err_line(out, cap, "SYNTAX");
        }
        if (argc == 2) {
            if (!parse_int(tokens[1], &k)) {
                return err_line(out, cap, "SYNTAX");
            }
            if (k <= 0 || k > 1000) {
                return err_line(out, cap, "RANGE");
            }
        }
        n = rank_notes(st, k, rows, MAX_EVENTS);
        used = sb_add(out, cap, 0, "TOPK %d", n);
        for (i = 0; i < n; i += 1) {
            used = sb_add(out, cap, used, "\nRK %d %s %lld", i + 1, rows[i].id, rows[i].score);
        }
        return 0;
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (argc != 1) {
            return err_line(out, cap, "SYNTAX");
        }
        stats_line(st, out, cap);
        return 0;
    }
    return err_line(out, cap, "UNKNOWN_CMD");
}

int main(void)
{
    Store st;
    History hist;
    char line[LINE_CAP];
    char scratch[LINE_CAP];
    char *tokens[MAX_TOKENS];
    char out[OUT_CAP];
    char cmd[16];
    store_init(&st);
    hist.count = 0;
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int argc = tokenize(line, scratch, tokens, MAX_TOKENS);
        if (argc == 0) {
            continue;
        }
        upper_copy(tokens[0], cmd, 16);
        if (strcmp(cmd, "QUIT") == 0) {
            break;
        }
        out[0] = '\0';
        dispatch(&st, &hist, tokens, argc, out, OUT_CAP);
        printf("%s\n", out);
    }
    return 0;
}
