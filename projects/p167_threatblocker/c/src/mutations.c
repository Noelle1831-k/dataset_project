#include "app.h"

void cmd_add(Store *store, char *tokens[], int ntokens, char *out, int cap) {
    if (ntokens != 6) {
        snprintf(out, (size_t)cap, "ERR ARGS");
        return;
    }
    int rid = 0;
    if (!parse_positive(tokens[1], &rid)) {
        snprintf(out, (size_t)cap, "ERR BAD_ID");
        return;
    }
    char name[NAME_LEN];
    if (!parse_name(tokens[2], name)) {
        snprintf(out, (size_t)cap, "ERR BAD_NAME");
        return;
    }
    int sev = 0;
    if (!in_range(tokens[3], 1, 100, &sev)) {
        snprintf(out, (size_t)cap, "ERR BAD_SEV");
        return;
    }
    int cat = 0;
    if (!in_range(tokens[4], 1, 5, &cat)) {
        snprintf(out, (size_t)cap, "ERR BAD_CAT");
        return;
    }
    int hits = 0;
    if (!parse_uint(tokens[5], &hits)) {
        snprintf(out, (size_t)cap, "ERR BAD_HITS");
        return;
    }
    if (store_find(store, rid) >= 0) {
        snprintf(out, (size_t)cap, "ERR DUP_ID");
        return;
    }
    if (store_size(store) >= CAPACITY) {
        snprintf(out, (size_t)cap, "ERR FULL");
        return;
    }
    store_snapshot(store);
    Rule rule;
    rule.rid = rid;
    snprintf(rule.name, NAME_LEN, "%s", name);
    rule.sev = sev;
    rule.cat = cat;
    rule.hits = hits;
    rule.en = 1;
    store_insert(store, &rule);
    snprintf(out, (size_t)cap, "OK ADD %d", rid);
}

void cmd_upd(Store *store, char *tokens[], int ntokens, char *out, int cap) {
    if (ntokens != 5) {
        snprintf(out, (size_t)cap, "ERR ARGS");
        return;
    }
    int rid = 0;
    if (!parse_positive(tokens[1], &rid)) {
        snprintf(out, (size_t)cap, "ERR BAD_ID");
        return;
    }
    int sev = 0;
    if (!in_range(tokens[2], 1, 100, &sev)) {
        snprintf(out, (size_t)cap, "ERR BAD_SEV");
        return;
    }
    int cat = 0;
    if (!in_range(tokens[3], 1, 5, &cat)) {
        snprintf(out, (size_t)cap, "ERR BAD_CAT");
        return;
    }
    int hits = 0;
    if (!parse_uint(tokens[4], &hits)) {
        snprintf(out, (size_t)cap, "ERR BAD_HITS");
        return;
    }
    int found = store_find(store, rid);
    if (found < 0) {
        snprintf(out, (size_t)cap, "ERR NO_ID");
        return;
    }
    store_snapshot(store);
    Rule *rule = &store->current.rules[found];
    rule->sev = sev;
    rule->cat = cat;
    rule->hits = hits;
    snprintf(out, (size_t)cap, "OK UPD %d", rid);
}

void cmd_del(Store *store, char *tokens[], int ntokens, char *out, int cap) {
    if (ntokens != 2) {
        snprintf(out, (size_t)cap, "ERR ARGS");
        return;
    }
    int rid = 0;
    if (!parse_positive(tokens[1], &rid)) {
        snprintf(out, (size_t)cap, "ERR BAD_ID");
        return;
    }
    if (store_find(store, rid) < 0) {
        snprintf(out, (size_t)cap, "ERR NO_ID");
        return;
    }
    store_snapshot(store);
    store_remove(store, rid);
    snprintf(out, (size_t)cap, "OK DEL %d", rid);
}

void cmd_tog(Store *store, char *tokens[], int ntokens, char *out, int cap) {
    if (ntokens != 3) {
        snprintf(out, (size_t)cap, "ERR ARGS");
        return;
    }
    int rid = 0;
    if (!parse_positive(tokens[1], &rid)) {
        snprintf(out, (size_t)cap, "ERR BAD_ID");
        return;
    }
    int flag = 0;
    if (!in_range(tokens[2], 0, 1, &flag)) {
        snprintf(out, (size_t)cap, "ERR BAD_FLAG");
        return;
    }
    int found = store_find(store, rid);
    if (found < 0) {
        snprintf(out, (size_t)cap, "ERR NO_ID");
        return;
    }
    store_snapshot(store);
    store->current.rules[found].en = flag;
    snprintf(out, (size_t)cap, "OK TOG %d %d", rid, flag);
}
