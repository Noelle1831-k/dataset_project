#include "app.h"

static Store g_store;
static History g_journal;
static HistoryEntry g_entry;
static OutBuf g_out;

static void emit_error(OutBuf *out, int code) {
    char scratch[LINE_LEN];
    snprintf(scratch, sizeof(scratch), "ERR %s", err_name(code));
    out_add(out, scratch);
}

int dispatch_command(Store *store, History *journal, const char *cmd,
                     char (*tok)[TOK_LEN], int nt, OutBuf *out) {
    int err = ERR_NONE;
    char kind[8];
    if (strcmp(cmd, "QUIT") == 0) {
        return 1;
    }
    if (strcmp(cmd, "ADD") == 0) {
        err = add_item(store, tok, nt, &g_entry, out);
        if (err != ERR_NONE) {
            emit_error(out, err);
            return 0;
        }
        history_push(journal, &g_entry);
        return 0;
    }
    if (strcmp(cmd, "UPDATE") == 0) {
        err = update_item(store, tok, nt, &g_entry, out);
        if (err != ERR_NONE) {
            emit_error(out, err);
            return 0;
        }
        history_push(journal, &g_entry);
        return 0;
    }
    if (strcmp(cmd, "REMOVE") == 0) {
        err = remove_item(store, tok, nt, &g_entry, out);
        if (err != ERR_NONE) {
            emit_error(out, err);
            return 0;
        }
        history_push(journal, &g_entry);
        return 0;
    }
    if (strcmp(cmd, "TICK") == 0) {
        err = tick_items(store, tok, nt, &g_entry, out);
        if (err != ERR_NONE) {
            emit_error(out, err);
            return 0;
        }
        history_push(journal, &g_entry);
        return 0;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (nt != 0) {
            emit_error(out, ERR_ARG);
            return 0;
        }
        if (!history_undo(journal, store, kind, (int)sizeof(kind), &err)) {
            emit_error(out, err);
            return 0;
        }
        {
            char scratch[LINE_LEN];
            snprintf(scratch, sizeof(scratch), "OK UNDO %s", kind);
            out_add(out, scratch);
        }
        return 0;
    }
    if (strcmp(cmd, "LIST") == 0) {
        err = query_run_list(store, tok, nt, out);
        if (err != ERR_NONE) {
            emit_error(out, err);
        }
        return 0;
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (nt != 0) {
            emit_error(out, ERR_ARG);
            return 0;
        }
        ana_stats(store, out);
        return 0;
    }
    emit_error(out, ERR_CMD);
    return 0;
}

int main(void) {
    char line[8192];
    char tok[MAX_TOK][TOK_LEN];
    int stop = 0;
    store_init(&g_store);
    history_init(&g_journal);
    out_reset(&g_out);
    while (stop == 0 && fgets(line, (int)sizeof(line), stdin) != NULL) {
        int count = p_tokenize(line, tok, MAX_TOK);
        if (count == 0) {
            continue;
        }
        p_upper(tok[0]);
        out_reset(&g_out);
        stop = dispatch_command(&g_store, &g_journal, tok[0], &tok[1], count - 1, &g_out);
        out_flush(&g_out);
    }
    return 0;
}
