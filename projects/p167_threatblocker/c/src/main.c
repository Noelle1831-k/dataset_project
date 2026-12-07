#include "app.h"

void dispatch(Store *store, const char *keep, char *tokens[], int ntokens, char *out, int cap) {
    if (ntokens <= 0) {
        out[0] = '\0';
        return;
    }
    if (equals_ci(tokens[0], "ADDRULE")) {
        cmd_add(store, tokens, ntokens, out, cap);
        return;
    }
    if (equals_ci(tokens[0], "UPD")) {
        cmd_upd(store, tokens, ntokens, out, cap);
        return;
    }
    if (equals_ci(tokens[0], "DEL")) {
        cmd_del(store, tokens, ntokens, out, cap);
        return;
    }
    if (equals_ci(tokens[0], "TOG")) {
        cmd_tog(store, tokens, ntokens, out, cap);
        return;
    }
    if (equals_ci(tokens[0], "SCAN")) {
        char payload[2048];
        trim_copy(keep + strlen(tokens[0]), payload, (int)sizeof(payload));
        cmd_scan(store, payload, out, cap);
        return;
    }
    if (equals_ci(tokens[0], "LIST")) {
        if (ntokens != 1) {
            snprintf(out, (size_t)cap, "ERR ARGS");
            return;
        }
        cmd_list(store, out, cap);
        return;
    }
    if (equals_ci(tokens[0], "TOP")) {
        if (ntokens != 2) {
            snprintf(out, (size_t)cap, "ERR ARGS");
            return;
        }
        int k = 0;
        if (!parse_positive(tokens[1], &k)) {
            snprintf(out, (size_t)cap, "ERR BAD_K");
            return;
        }
        cmd_top(store, k, out, cap);
        return;
    }
    if (equals_ci(tokens[0], "STATS")) {
        if (ntokens != 1) {
            snprintf(out, (size_t)cap, "ERR ARGS");
            return;
        }
        cmd_stats(store, out, cap);
        return;
    }
    if (equals_ci(tokens[0], "UNDO")) {
        if (ntokens != 1) {
            snprintf(out, (size_t)cap, "ERR ARGS");
            return;
        }
        cmd_undo(store, out, cap);
        return;
    }
    snprintf(out, (size_t)cap, "ERR UNKNOWN");
}

int main(void) {
    static Store store;
    store_init(&store);
    char line[2048];
    char keep[2048];
    char work[2048];
    char *tokens[MAX_TOKENS];
    char out[OUT_CAP];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        trim_copy(line, keep, (int)sizeof(keep));
        if (keep[0] == '\0') {
            continue;
        }
        if (equals_ci(keep, "QUIT")) {
            break;
        }
        int ntokens = split_tokens(line, work, (int)sizeof(work), tokens, MAX_TOKENS);
        dispatch(&store, keep, tokens, ntokens, out, OUT_CAP);
        if (out[0] != '\0') {
            printf("%s\n", out);
        }
    }
    return 0;
}
