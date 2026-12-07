#include "app.h"

void dispatch(Store *store, UndoStack *hist, char tokens[][TOKEN_MAX], int n) {
    const char *cmd = tokens[0];
    if (strcmp(cmd, "ASSET") == 0) {
        cmd_asset(store, hist, tokens, n);
        return;
    }
    if (strcmp(cmd, "VULN") == 0) {
        cmd_vuln(store, hist, tokens, n);
        return;
    }
    if (strcmp(cmd, "PATCH") == 0) {
        cmd_patch(store, hist, tokens, n);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (n != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        undo_apply(store, hist);
        return;
    }
    if (strcmp(cmd, "LIST") == 0) {
        if (n != 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        int min_sev = 0;
        if (!parse_bounded(tokens[1], 0, 4, &min_sev)) {
            printf("ERR ARG\n");
            return;
        }
        list_findings(store, min_sev);
        return;
    }
    if (strcmp(cmd, "RANK") == 0) {
        if (n != 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        int k = 0;
        if (!parse_bounded(tokens[1], 1, 1000000, &k)) {
            printf("ERR ARG\n");
            return;
        }
        rank_assets(store, k);
        return;
    }
    if (strcmp(cmd, "AUDIT") == 0) {
        if (n != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        audit_summary(store);
        return;
    }
    printf("ERR SYNTAX\n");
}

int main(void) {
    Store store;
    UndoStack hist;
    char tokens[MAX_TOKENS][TOKEN_MAX];
    char line[512];
    store_init(&store);
    hist.count = 0;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int n = tokenize(line, tokens, MAX_TOKENS);
        if (n == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, &hist, tokens, n);
    }
    return 0;
}
