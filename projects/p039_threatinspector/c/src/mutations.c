#include "app.h"

void cmd_add(const TokenList *tokens, Store *st, History *hist) {
    if (!arity(tokens, 7)) {
        emit_error("ARG_COUNT");
        return;
    }
    char fid[MAX_ID + 1];
    if (!parse_id(tokens->tokens[1], fid)) {
        emit_error("BAD_ID");
        return;
    }
    if (store_has(st, fid)) {
        emit_error("DUP_ID");
        return;
    }
    if (store_at_capacity(st)) {
        emit_error("CAPACITY");
        return;
    }
    char name[MAX_NAME + 1];
    if (!parse_name(tokens->tokens[2], name)) {
        emit_error("BAD_NAME");
        return;
    }
    int score = 0;
    if (!parse_int(tokens->tokens[3], 0, 100, &score)) {
        emit_error("BAD_INT");
        return;
    }
    int size = 0;
    if (!parse_int(tokens->tokens[4], 0, 1000000, &size)) {
        emit_error("BAD_INT");
        return;
    }
    char cls[MAX_CLASS];
    if (!parse_class(tokens->tokens[5], cls)) {
        emit_error("BAD_CLASS");
        return;
    }
    int flags = 0;
    if (!parse_flags(tokens->tokens[6], &flags)) {
        emit_error("BAD_INT");
        return;
    }
    Rec rec;
    record_init(&rec, fid, name, score, size, cls, flags);
    store_insert(st, &rec);
    Entry entry;
    strcpy(entry.kind, "ADD");
    strcpy(entry.id, fid);
    entry.snap = rec;
    history_push(hist, &entry);
    printf("OK ADD %s %d\n", fid, threat_of(&rec));
}

void cmd_update(const TokenList *tokens, Store *st, History *hist) {
    if (!arity(tokens, 5)) {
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
    int score = 0;
    if (!parse_int(tokens->tokens[2], 0, 100, &score)) {
        emit_error("BAD_INT");
        return;
    }
    char cls[MAX_CLASS];
    if (!parse_class(tokens->tokens[3], cls)) {
        emit_error("BAD_CLASS");
        return;
    }
    int flags = 0;
    if (!parse_flags(tokens->tokens[4], &flags)) {
        emit_error("BAD_INT");
        return;
    }
    Rec *rec = store_at(st, idx);
    Entry entry;
    strcpy(entry.kind, "UPDATE");
    strcpy(entry.id, fid);
    entry.snap = *rec;
    history_push(hist, &entry);
    rec->score = score;
    strcpy(rec->cls, cls);
    rec->flags = flags;
    printf("OK UPDATE %s %d\n", fid, threat_of(rec));
}

void cmd_remove(const TokenList *tokens, Store *st, History *hist) {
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
    Rec *rec = store_at(st, idx);
    Entry entry;
    strcpy(entry.kind, "REMOVE");
    strcpy(entry.id, fid);
    entry.snap = *rec;
    history_push(hist, &entry);
    store_erase(st, fid);
    printf("OK REMOVE %s\n", fid);
}

void cmd_quarantine(const TokenList *tokens, Store *st, History *hist) {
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
    Rec *rec = store_at(st, idx);
    if (rec->quarantined) {
        emit_error("ALREADY_QUAR");
        return;
    }
    int threat = threat_of(rec);
    if (threat < 65) {
        emit_error("LOW_THREAT");
        return;
    }
    Entry entry;
    strcpy(entry.kind, "QUARANTINE");
    strcpy(entry.id, fid);
    entry.snap = *rec;
    history_push(hist, &entry);
    rec->quarantined = true;
    printf("OK QUARANTINE %s %d\n", fid, threat);
}
