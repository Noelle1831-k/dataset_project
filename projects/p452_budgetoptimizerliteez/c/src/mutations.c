#include "app.h"

static HistRecord blank_record(int tag) {
    HistRecord record;
    memset(&record, 0, sizeof(record));
    record.tag = tag;
    return record;
}

void handle_add(Store *st, char tokens[][MAX_TOKEN], int count) {
    if (count != 6) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long raw_id = parse_integer(tokens[1]);
    if (raw_id < 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_id(raw_id)) {
        printf("ERR BAD_ID\n");
        return;
    }
    char kind = parse_kind(tokens[2]);
    if (kind == '\0') {
        printf("ERR BAD_KIND\n");
        return;
    }
    if (!valid_cat(tokens[3])) {
        printf("ERR BAD_CAT\n");
        return;
    }
    long long cents = parse_integer(tokens[4]);
    if (cents < 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_amount(cents)) {
        printf("ERR BAD_AMOUNT\n");
        return;
    }
    long long day = parse_integer(tokens[5]);
    if (day < 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_day(day)) {
        printf("ERR BAD_DAY\n");
        return;
    }
    if (store_find(st, (int)raw_id) != NULL) {
        printf("ERR ID_EXISTS\n");
        return;
    }
    if (st->n_items >= MAX_ITEMS) {
        printf("ERR CAPACITY\n");
        return;
    }
    HistRecord record = blank_record(0);
    record.id = (int)raw_id;
    if (!push_history(st, &record)) {
        printf("ERR CAPACITY\n");
        return;
    }
    Item item;
    memset(&item, 0, sizeof(item));
    item.id = (int)raw_id;
    item.kind = kind;
    snprintf(item.cat, MAX_CAT, "%s", tokens[3]);
    item.cents = cents;
    item.day = (int)day;
    store_add(st, &item);
    printf("OK ADD %lld %d\n", raw_id, st->n_items);
}

void handle_upd(Store *st, char tokens[][MAX_TOKEN], int count) {
    if (count != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long raw_id = parse_integer(tokens[1]);
    if (raw_id < 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_id(raw_id)) {
        printf("ERR BAD_ID\n");
        return;
    }
    long long cents = parse_integer(tokens[2]);
    if (cents < 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_amount(cents)) {
        printf("ERR BAD_AMOUNT\n");
        return;
    }
    long long day = parse_integer(tokens[3]);
    if (day < 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_day(day)) {
        printf("ERR BAD_DAY\n");
        return;
    }
    Item *entry = store_find(st, (int)raw_id);
    if (entry == NULL) {
        printf("ERR ID_MISSING\n");
        return;
    }
    HistRecord record = blank_record(1);
    record.id = (int)raw_id;
    record.old_cents = entry->cents;
    record.old_day = entry->day;
    if (!push_history(st, &record)) {
        printf("ERR CAPACITY\n");
        return;
    }
    entry->cents = cents;
    entry->day = (int)day;
    printf("OK UPD %lld %d\n", raw_id, st->n_items);
}

void handle_del(Store *st, char tokens[][MAX_TOKEN], int count) {
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long raw_id = parse_integer(tokens[1]);
    if (raw_id < 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_id(raw_id)) {
        printf("ERR BAD_ID\n");
        return;
    }
    Item *entry = store_find(st, (int)raw_id);
    if (entry == NULL) {
        printf("ERR ID_MISSING\n");
        return;
    }
    HistRecord record = blank_record(2);
    record.snapshot = *entry;
    if (!push_history(st, &record)) {
        printf("ERR CAPACITY\n");
        return;
    }
    Item discarded;
    store_remove(st, (int)raw_id, &discarded);
    printf("OK DEL %lld %d\n", raw_id, st->n_items);
}

void handle_goal(Store *st, char tokens[][MAX_TOKEN], int count) {
    if (count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_cat(tokens[1])) {
        printf("ERR BAD_CAT\n");
        return;
    }
    long long limit = parse_integer(tokens[2]);
    if (limit < 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_limit(limit)) {
        printf("ERR BAD_LIMIT\n");
        return;
    }
    int pos = goal_index(st, tokens[1]);
    if (pos < 0 && st->n_goals >= MAX_GOALS) {
        printf("ERR CAPACITY\n");
        return;
    }
    HistRecord record = blank_record(3);
    snprintf(record.cat, MAX_CAT, "%s", tokens[1]);
    record.had_goal = pos >= 0 ? 1 : 0;
    record.old_limit = pos >= 0 ? st->goals[pos].limit : 0;
    if (!push_history(st, &record)) {
        printf("ERR CAPACITY\n");
        return;
    }
    set_goal(st, tokens[1], limit);
    printf("OK GOAL %s %lld %d\n", tokens[1], limit, st->n_goals);
}
