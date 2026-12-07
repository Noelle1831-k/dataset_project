#include "app.h"

void cmd_asset(Store *store, UndoStack *hist, char tokens[][TOKEN_MAX], int n) {
    if (n != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!is_id(tokens[1]) || !is_id(tokens[2])) {
        printf("ERR ARG\n");
        return;
    }
    int tier = 0;
    if (!parse_bounded(tokens[3], 1, 5, &tier)) {
        printf("ERR ARG\n");
        return;
    }
    if (store_asset(store, tokens[1]) != NULL) {
        printf("ERR EXISTS\n");
        return;
    }
    Asset asset;
    strcpy(asset.aid, tokens[1]);
    strcpy(asset.name, tokens[2]);
    asset.tier = tier;
    store_add_asset(store, &asset);
    undo_push(hist, "ASSET", tokens[1]);
    printf("OK ASSET %s\n", tokens[1]);
}

void cmd_vuln(Store *store, UndoStack *hist, char tokens[][TOKEN_MAX], int n) {
    if (n != 5) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!is_id(tokens[1]) || !is_id(tokens[2])) {
        printf("ERR ARG\n");
        return;
    }
    int severity = 0;
    int score_bp = 0;
    if (!parse_bounded(tokens[3], 1, 4, &severity)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_bounded(tokens[4], 0, 10000, &score_bp)) {
        printf("ERR ARG\n");
        return;
    }
    if (store_vuln(store, tokens[1]) != NULL) {
        printf("ERR EXISTS\n");
        return;
    }
    if (store_asset(store, tokens[2]) == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    Vuln vuln;
    strcpy(vuln.vid, tokens[1]);
    strcpy(vuln.aid, tokens[2]);
    vuln.severity = severity;
    vuln.score_bp = score_bp;
    vuln.patched = 0;
    store_add_vuln(store, &vuln);
    undo_push(hist, "VULN", tokens[1]);
    printf("OK VULN %s\n", tokens[1]);
}

void cmd_patch(Store *store, UndoStack *hist, char tokens[][TOKEN_MAX], int n) {
    if (n != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!is_id(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    Vuln *vuln = store_vuln(store, tokens[1]);
    if (vuln == NULL) {
        printf("ERR NOT_FOUND\n");
        return;
    }
    if (vuln->patched == 1) {
        printf("ERR ALREADY_PATCHED\n");
        return;
    }
    vuln->patched = 1;
    undo_push(hist, "PATCH", tokens[1]);
    printf("OK PATCH %s\n", tokens[1]);
}
