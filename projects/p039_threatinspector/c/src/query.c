#include "app.h"

static int compare_ids(const void *left, const void *right) {
    const Rec *a = (const Rec *)left;
    const Rec *b = (const Rec *)right;
    return strcmp(a->fid, b->fid);
}

void cmd_scan(const TokenList *tokens, const Store *st) {
    if (!arity(tokens, 2)) {
        emit_error("ARG_COUNT");
        return;
    }
    char fid[MAX_ID + 1];
    if (!parse_id(tokens->tokens[1], fid)) {
        emit_error("BAD_ID");
        return;
    }
    int idx = store_find(st, fid);
    if (idx < 0) {
        emit_error("NOT_FOUND");
        return;
    }
    const Rec *rec = &st->items[idx];
    int threat = threat_of(rec);
    printf("SCAN %s %d %s %s\n", fid, threat, verdict_of(threat),
           action_of(threat));
}

void cmd_list(const TokenList *tokens, const Store *st) {
    if (!arity(tokens, 3)) {
        emit_error("ARG_COUNT");
        return;
    }
    char cls_token[MAX_CLASS];
    const char *raw_class = tokens->tokens[1];
    if (strcmp(raw_class, "ALL") != 0) {
        if (!parse_class(raw_class, cls_token)) {
            emit_error("BAD_CLASS");
            return;
        }
    } else {
        strcpy(cls_token, "ALL");
    }
    int min_score = 0;
    if (!parse_int(tokens->tokens[2], 0, 100, &min_score)) {
        emit_error("BAD_INT");
        return;
    }
    Rec *rows = (Rec *)malloc(sizeof(Rec) * STORE_CAPACITY);
    if (rows == NULL) {
        emit_error("CAPACITY");
        return;
    }
    int n = store_copy(st, rows);
    qsort(rows, (size_t)n, sizeof(Rec), compare_ids);
    int printed = 0;
    for (int i = 0; i < n; i += 1) {
        const Rec *rec = &rows[i];
        if (strcmp(cls_token, "ALL") != 0 && strcmp(rec->cls, cls_token) != 0) {
            continue;
        }
        if (rec->score < min_score) {
            continue;
        }
        printf("ITEM %s %s %d %s %d %d\n", rec->fid, rec->name, rec->score,
               rec->cls, rec->flags, threat_of(rec));
        printed += 1;
    }
    if (printed == 0) {
        printf("EMPTY\n");
    }
    free(rows);
}
