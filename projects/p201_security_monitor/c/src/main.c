#include "app.h"

void dispatch(Store *store, Journal *journal, const Tokens *tokens, Buffer *out) {
    const char *cmd = tokens->items[0];
    if (strcmp(cmd, "ADD") == 0) {
        MutationResult result;
        add_flow(store, journal, tokens, &result);
        if (result.error[0] != '\0') {
            buf_line(out, "%s", result.error);
        } else {
            buf_line(out, "OK ADD %d %d", result.id, result.score);
        }
        return;
    }
    if (strcmp(cmd, "UPD") == 0) {
        MutationResult result;
        update_flow(store, journal, tokens, &result);
        if (result.error[0] != '\0') {
            buf_line(out, "%s", result.error);
        } else {
            buf_line(out, "OK UPD %d %d", result.id, result.score);
        }
        return;
    }
    if (strcmp(cmd, "DEL") == 0) {
        MutationResult result;
        delete_flow(store, journal, tokens, &result);
        if (result.error[0] != '\0') {
            buf_line(out, "%s", result.error);
        } else {
            buf_line(out, "OK DEL %d", result.id);
        }
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (tokens->count != 1) {
            buf_line(out, "ERR ARGS");
            return;
        }
        UndoResult result;
        journal_undo(journal, store, &result);
        if (result.error[0] != '\0') {
            buf_line(out, "%s", result.error);
        } else {
            buf_line(out, "OK UNDO %s %d %d", result.op, result.id, result.score);
        }
        return;
    }
    if (strcmp(cmd, "SHOW") == 0) {
        show_flow(store, tokens, out);
        return;
    }
    if (strcmp(cmd, "TOP") == 0) {
        top_flows(store, tokens, out);
        return;
    }
    if (strcmp(cmd, "Q") == 0) {
        filter_flows(store, tokens, out);
        return;
    }
    if (strcmp(cmd, "STAT") == 0) {
        if (tokens->count != 1) {
            buf_line(out, "ERR ARGS");
            return;
        }
        stat_report(store, out);
        return;
    }
    buf_line(out, "ERR SYNTAX");
}

int run_stream(void) {
    Store store;
    Journal journal;
    store_init(&store);
    journal_init(&journal);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        if (tokenize(line, &tokens) == 0) {
            continue;
        }
        if (strcmp(tokens.items[0], "QUIT") == 0) {
            break;
        }
        Buffer out;
        buf_init(&out);
        dispatch(&store, &journal, &tokens, &out);
        if (out.data != NULL) {
            fputs(out.data, stdout);
        }
        buf_free(&out);
    }
    journal_free(&journal);
    store_free(&store);
    return 0;
}

int main(void) {
    return run_stream();
}
