#include "app.h"

static void handle_command(Store *store, History *hist, const char *cmd, const Args *args,
                           Lines *out) {
    char upper[MAX_TOKEN_LEN];
    strncpy(upper, cmd, MAX_TOKEN_LEN - 1);
    upper[MAX_TOKEN_LEN - 1] = '\0';
    to_upper(upper);
    if (dispatch_mutation(store, hist, upper, args, out)) {
        return;
    }
    if (strcmp(upper, "SCHEDULE") == 0) {
        if (args->count != 0) {
            lines_addf(out, "ERR E_ARG");
            return;
        }
        render_plan(store, out);
        return;
    }
    if (strcmp(upper, "UNDO") == 0) {
        if (args->count != 0) {
            lines_addf(out, "ERR E_ARG");
            return;
        }
        char label[16];
        if (history_undo(hist, store, label)) {
            lines_addf(out, "OK %s", label);
        } else {
            lines_addf(out, "ERR E_EMPTY");
        }
        return;
    }
    if (strcmp(upper, "QUERY") == 0) {
        run_query(store, args, out);
        return;
    }
    if (strcmp(upper, "STATS") == 0) {
        if (args->count == 0) {
            char buf[MAX_LINE_LEN];
            stats_line(store, buf);
            lines_addf(out, "%s", buf);
            return;
        }
        char mode[MAX_TOKEN_LEN];
        strncpy(mode, args->items[0], MAX_TOKEN_LEN - 1);
        mode[MAX_TOKEN_LEN - 1] = '\0';
        to_upper(mode);
        if (args->count == 1 && strcmp(mode, "LOAD") == 0) {
            render_stats(store, "LOAD", out);
            return;
        }
        lines_addf(out, "ERR E_ARG");
        return;
    }
    if (strcmp(upper, "HIST") == 0) {
        if (args->count != 0) {
            lines_addf(out, "ERR E_ARG");
            return;
        }
        char buf[MAX_LINE_LEN];
        hist_line(store, hist, buf);
        lines_addf(out, "%s", buf);
        return;
    }
    if (strcmp(upper, "TOPK") == 0) {
        int val = 0;
        if (args->count != 1 || !to_int(args->items[0], &val) || val < 0) {
            lines_addf(out, "ERR E_ARG");
            return;
        }
        Task picked[MAX_TASKS];
        int count = top_k(store, val, picked);
        lines_addf(out, "K %d", count);
        int i = 0;
        while (i < count) {
            lines_addf(out, "T %d %s %d %d %d", picked[i].tid, picked[i].name,
                       picked[i].dur, picked[i].prio, picked[i].fixed);
            i += 1;
        }
        return;
    }
    lines_addf(out, "ERR E_CMD");
}

int main(void) {
    static Store store;
    static History hist;
    static Lines out;
    char line[1024];
    store_init(&store);
    history_init(&hist);
    lines_init(&out);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Args toks;
        int count = split_args(line, &toks);
        if (count == 0) {
            continue;
        }
        char head[MAX_TOKEN_LEN];
        strncpy(head, toks.items[0], MAX_TOKEN_LEN - 1);
        head[MAX_TOKEN_LEN - 1] = '\0';
        to_upper(head);
        if (count == 1 && strcmp(head, "QUIT") == 0) {
            break;
        }
        Args args;
        args.count = 0;
        int i = 1;
        while (i < count && args.count < MAX_TOKENS) {
            strncpy(args.items[args.count], toks.items[i], MAX_TOKEN_LEN - 1);
            args.items[args.count][MAX_TOKEN_LEN - 1] = '\0';
            args.count += 1;
            i += 1;
        }
        handle_command(&store, &hist, head, &args, &out);
    }
    int i = 0;
    while (i < out.count) {
        fputs(out.text[i], stdout);
        fputc('\n', stdout);
        i += 1;
    }
    return 0;
}
