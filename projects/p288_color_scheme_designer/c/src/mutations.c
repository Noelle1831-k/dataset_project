#include "app.h"

void add_item(Store *store, const Args *args, Output *out) {
    char id[ID_MAX + 1];
    char name[NAME_MAX + 1];
    long long hue = 0;
    long long sat = 0;
    long long bri = 0;
    if (args->count != 5) {
        out_push(out, "ERR SYNTAX");
        return;
    }
    if (!parse_id(args->tok[0], id)) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!parse_int_strict(args->tok[1], &hue) || !parse_int_strict(args->tok[2], &sat) ||
        !parse_int_strict(args->tok[3], &bri)) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!in_range(hue, 0, 359)) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!in_range(sat, 0, 1000) || !in_range(bri, 0, 1000)) {
        out_push(out, "ERR ARG");
        return;
    }
    if (store_has(store, id)) {
        out_push(out, "ERR DUP_ID");
        return;
    }
    if (!can_add(store)) {
        out_push(out, "ERR CAPACITY");
        return;
    }
    if (!parse_name(args->tok[4], name)) {
        out_push(out, "ERR ARG");
        return;
    }
    Item item;
    memset(&item, 0, sizeof(item));
    strcpy(item.id, id);
    item.hue = (int)hue;
    item.sat = (int)sat;
    item.bri = (int)bri;
    strcpy(item.name, name);
    store_insert(store, &item);
    HistoryRecord record;
    memset(&record, 0, sizeof(record));
    strcpy(record.op, "ADD");
    strcpy(record.id, id);
    record.has_prev = 0;
    record.prev = item;
    push_history(store, &record);
    out_push(out, "OK ADD %s %d", id, score_of(&item));
}

void set_item(Store *store, const Args *args, Output *out) {
    char id[ID_MAX + 1];
    char field[TOKEN_MAX];
    long long value = 0;
    if (args->count != 3) {
        out_push(out, "ERR SYNTAX");
        return;
    }
    if (!parse_id(args->tok[0], id)) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!parse_field(args->tok[1], field)) {
        out_push(out, "ERR ARG");
        return;
    }
    Item *item = store_get(store, id);
    if (item == NULL) {
        out_push(out, "ERR NOT_FOUND");
        return;
    }
    Item prev = *item;
    char text_value[NAME_MAX + 1];
    if (strcmp(field, "name") == 0) {
        char name[NAME_MAX + 1];
        if (!parse_name(args->tok[2], name)) {
            out_push(out, "ERR ARG");
            return;
        }
        strcpy(item->name, name);
        strcpy(text_value, name);
    } else {
        long long limit = strcmp(field, "hue") == 0 ? 359 : 1000;
        if (!parse_int_strict(args->tok[2], &value) || !in_range(value, 0, limit)) {
            out_push(out, "ERR ARG");
            return;
        }
        if (strcmp(field, "hue") == 0) {
            item->hue = (int)value;
        } else if (strcmp(field, "sat") == 0) {
            item->sat = (int)value;
        } else {
            item->bri = (int)value;
        }
        snprintf(text_value, sizeof(text_value), "%lld", value);
    }
    HistoryRecord record;
    memset(&record, 0, sizeof(record));
    strcpy(record.op, "SET");
    strcpy(record.id, id);
    record.has_prev = 1;
    record.prev = prev;
    push_history(store, &record);
    out_push(out, "OK SET %s %s %s %d", id, field, text_value, score_of(item));
}

void del_item(Store *store, const Args *args, Output *out) {
    char id[ID_MAX + 1];
    Item removed;
    if (args->count != 1) {
        out_push(out, "ERR SYNTAX");
        return;
    }
    if (!parse_id(args->tok[0], id)) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!store_has(store, id)) {
        out_push(out, "ERR NOT_FOUND");
        return;
    }
    if (!store_remove(store, id, &removed)) {
        out_push(out, "ERR NOT_FOUND");
        return;
    }
    HistoryRecord record;
    memset(&record, 0, sizeof(record));
    strcpy(record.op, "DEL");
    strcpy(record.id, id);
    record.has_prev = 1;
    record.prev = removed;
    push_history(store, &record);
    out_push(out, "OK DEL %s", id);
}
