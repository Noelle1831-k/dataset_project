#include "app.h"

static void err(const char *code) {
    printf("ERR %s\n", code);
}

static void commit(Store *st, History *h) {
    Snapshot snap;
    if (store_snapshot(st, &snap)) {
        if (!hist_push(h, &snap)) {
            snapshot_free(&snap);
        }
    }
}

static void read_fields(const char *rest, int want, char fields[][MAX_FIELD_LEN], char *tail, int *count) {
    *count = prs_split_fields(rest, want, fields, MAX_FIELDS, tail, MAX_TAIL_LEN);
}

void mut_add_rep(Store *st, History *h, const char *rest) {
    char fields[MAX_FIELDS][MAX_FIELD_LEN];
    char tail[MAX_TAIL_LEN];
    int count = 0;
    read_fields(rest, 1, fields, tail, &count);
    if (count != 1) {
        err("ARGS");
        return;
    }
    if (!prs_valid_id(fields[0])) {
        err("SYNTAX");
        return;
    }
    if (!prs_valid_name(tail)) {
        err("ARGS");
        return;
    }
    if (store_find_rep(st, fields[0]) != NULL) {
        err("DUP");
        return;
    }
    commit(st, h);
    if (!store_add_rep(st, fields[0], tail)) {
        err("DOMAIN");
        return;
    }
    printf("OK REP %s\n", fields[0]);
}

void mut_add_terr(Store *st, History *h, const char *rest) {
    char fields[MAX_FIELDS][MAX_FIELD_LEN];
    char tail[MAX_TAIL_LEN];
    int count = 0;
    long long quota = 0;
    int quota_ok = 0;
    read_fields(rest, 3, fields, tail, &count);
    if (count != 3) {
        err("ARGS");
        return;
    }
    if (!prs_valid_id(fields[0])) {
        err("SYNTAX");
        return;
    }
    quota_ok = prs_parse_non_negative(fields[1], &quota);
    if (!quota_ok || !prs_valid_region(fields[2])) {
        err("ARGS");
        return;
    }
    if (!prs_valid_name(tail)) {
        err("ARGS");
        return;
    }
    if (store_find_terr(st, fields[0]) != NULL) {
        err("DUP");
        return;
    }
    commit(st, h);
    if (!store_add_terr(st, fields[0], tail, quota, fields[2])) {
        err("DOMAIN");
        return;
    }
    printf("OK TERR %s\n", fields[0]);
}

void mut_assign(Store *st, History *h, const char *rest) {
    char fields[MAX_FIELDS][MAX_FIELD_LEN];
    char tail[MAX_TAIL_LEN];
    int count = 0;
    Terr *terr;
    Rep *rep;
    read_fields(rest, 2, fields, tail, &count);
    if (count != 2 || tail[0] != '\0') {
        err("ARGS");
        return;
    }
    terr = store_find_terr(st, fields[0]);
    if (terr == NULL) {
        err("NOENT");
        return;
    }
    rep = store_find_rep(st, fields[1]);
    if (rep == NULL) {
        err("NOENT");
        return;
    }
    if (!rep->active) {
        err("INACTIVE");
        return;
    }
    if (terr->rep[0] != '\0') {
        err("CONFLICT");
        return;
    }
    commit(st, h);
    app_copy_str(terr->rep, MAX_ID_LEN + 1, rep->rid);
    printf("OK ASSIGN %s %s\n", terr->tid, rep->rid);
}

void mut_record(Store *st, History *h, const char *rest) {
    char fields[MAX_FIELDS][MAX_FIELD_LEN];
    char tail[MAX_TAIL_LEN];
    int count = 0;
    long long amount = 0;
    long long total = 0;
    Terr *terr;
    read_fields(rest, 2, fields, tail, &count);
    if (count != 2 || tail[0] != '\0') {
        err("ARGS");
        return;
    }
    terr = store_find_terr(st, fields[0]);
    if (terr == NULL) {
        err("NOENT");
        return;
    }
    if (!prs_parse_int(fields[1], &amount)) {
        err("ARGS");
        return;
    }
    total = terr->sales + amount;
    if (total < 0 || total > MAX_SALES) {
        err("DOMAIN");
        return;
    }
    commit(st, h);
    terr->sales = total;
    printf("OK RECORD %s %lld\n", terr->tid, total);
}

void mut_unassign(Store *st, History *h, const char *rest) {
    char fields[MAX_FIELDS][MAX_FIELD_LEN];
    char tail[MAX_TAIL_LEN];
    int count = 0;
    Terr *terr;
    read_fields(rest, 1, fields, tail, &count);
    if (count != 1 || tail[0] != '\0') {
        err("ARGS");
        return;
    }
    terr = store_find_terr(st, fields[0]);
    if (terr == NULL || terr->rep[0] == '\0') {
        err("NOENT");
        return;
    }
    commit(st, h);
    terr->rep[0] = '\0';
    printf("OK UNASSIGN %s\n", terr->tid);
}

void mut_set_active(Store *st, History *h, const char *rest) {
    char fields[MAX_FIELDS][MAX_FIELD_LEN];
    char tail[MAX_TAIL_LEN];
    int count = 0;
    long long flag = 0;
    Rep *rep;
    read_fields(rest, 2, fields, tail, &count);
    if (count != 2 || tail[0] != '\0') {
        err("ARGS");
        return;
    }
    rep = store_find_rep(st, fields[0]);
    if (rep == NULL) {
        err("NOENT");
        return;
    }
    if (!prs_parse_non_negative(fields[1], &flag) || flag > 1) {
        err("DOMAIN");
        return;
    }
    if (flag == 0 && rep->active && store_assigned_count(st, rep->rid) > 0) {
        err("CONFLICT");
        return;
    }
    commit(st, h);
    rep->active = flag == 1;
    printf("OK ACTIVE %s %lld\n", rep->rid, flag);
}

void mut_del_rep(Store *st, History *h, const char *rest) {
    char fields[MAX_FIELDS][MAX_FIELD_LEN];
    char tail[MAX_TAIL_LEN];
    char rid[MAX_ID_LEN + 1];
    int count = 0;
    Rep *rep;
    read_fields(rest, 1, fields, tail, &count);
    if (count != 1 || tail[0] != '\0') {
        err("ARGS");
        return;
    }
    rep = store_find_rep(st, fields[0]);
    if (rep == NULL) {
        err("NOENT");
        return;
    }
    if (store_assigned_count(st, rep->rid) > 0) {
        err("CONFLICT");
        return;
    }
    app_copy_str(rid, MAX_ID_LEN + 1, rep->rid);
    commit(st, h);
    store_drop_rep(st, rid);
    printf("OK DEL %s\n", rid);
}
