#include "app.h"

static Store g_store;
static History g_hist;
static Output g_out;
static Entry hist_buf[MAX_HIST];
static Pair rank_buf[MAX_VARS];

static void upper_copy(char *dst, const char *src, size_t cap) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        dst[i] = (char)toupper((unsigned char)src[i]);
        i += 1;
    }
    dst[i] = '\0';
}

static void handle_hist(char *args[], int argc) {
    char line[OUT_LINE];
    if (argc > 1) {
        out_add(&g_out, "ERR ARG HIST");
        return;
    }
    int limit = hist_size(&g_hist);
    if (argc == 1) {
        long long bound = 0;
        if (!parse_bound(args[0], 0, 100000, &bound)) {
            snprintf(line, sizeof(line), "ERR BADARG %s", args[0]);
            out_add(&g_out, line);
            return;
        }
        limit = (int)bound;
    }
    int n = history_window(&g_hist, limit, hist_buf, MAX_HIST);
    snprintf(line, sizeof(line), "OK HIST %d", n);
    out_add(&g_out, line);
    describe(hist_buf, n, &g_out);
}

static void handle_stats(char *args[], int argc) {
    char line[OUT_LINE];
    if (argc > 1) {
        out_add(&g_out, "ERR ARG STATS");
        return;
    }
    long long top = -1;
    if (argc == 1) {
        long long bound = 0;
        if (!parse_bound(args[0], 0, 100, &bound)) {
            snprintf(line, sizeof(line), "ERR BADARG %s", args[0]);
            out_add(&g_out, line);
            return;
        }
        top = bound;
    }
    Stats stats;
    summary(&g_store, &stats);
    format_stats(&stats, line, sizeof(line));
    out_add(&g_out, line);
    if (top >= 0) {
        int n = rank_top(&g_store, (int)top, rank_buf, MAX_VARS);
        int i = 0;
        while (i < n) {
            snprintf(line, sizeof(line), "R %d %s %lld", i + 1, rank_buf[i].name, rank_buf[i].value);
            out_add(&g_out, line);
            i += 1;
        }
    }
}

static void dispatch(Tokens *tokens) {
    char line[OUT_LINE];
    char cmd[TOKEN_LIMIT];
    upper_copy(cmd, tokens->items[0], sizeof(cmd));
    char *args[MAX_TOKENS];
    int argc = 0;
    int i = 1;
    while (i < tokens->count) {
        args[argc] = tokens->items[i];
        argc += 1;
        i += 1;
    }
    if (strcmp(cmd, "SET") == 0) {
        cmd_set(&g_store, &g_hist, args, argc, &g_out);
        return;
    }
    if (strcmp(cmd, "DEL") == 0) {
        cmd_del(&g_store, &g_hist, args, argc, &g_out);
        return;
    }
    if (strcmp(cmd, "CALC") == 0) {
        cmd_calc(&g_store, &g_hist, args, argc, &g_out);
        return;
    }
    if (strcmp(cmd, "CONV") == 0) {
        cmd_conv(&g_store, &g_hist, args, argc, &g_out);
        return;
    }
    if (strcmp(cmd, "HIST") == 0) {
        handle_hist(args, argc);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (argc != 0) {
            out_add(&g_out, "ERR ARG UNDO");
            return;
        }
        char kind[8];
        char name[NAME_LIMIT + 1];
        if (!hist_undo(&g_hist, &g_store, kind, name)) {
            out_add(&g_out, "ERR EMPTY");
            return;
        }
        snprintf(line, sizeof(line), "OK UNDO %s %s", kind, name);
        out_add(&g_out, line);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        handle_stats(args, argc);
        return;
    }
    snprintf(line, sizeof(line), "ERR CMD %s", tokens->items[0]);
    out_add(&g_out, line);
}

int main(void) {
    store_init(&g_store);
    hist_init(&g_hist);
    g_out.count = 0;
    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        Tokens tokens;
        parse_line(buffer, &tokens);
        if (is_comment(&tokens)) {
            continue;
        }
        char cmd[TOKEN_LIMIT];
        upper_copy(cmd, tokens.items[0], sizeof(cmd));
        if (strcmp(cmd, "EOF") == 0 || strcmp(cmd, "QUIT") == 0) {
            break;
        }
        dispatch(&tokens);
    }
    int i = 0;
    while (i < g_out.count) {
        printf("%s\n", g_out.lines[i]);
        i += 1;
    }
    return 0;
}
