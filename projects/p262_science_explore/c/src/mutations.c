#include "app.h"

void cmd_add(Store *store, int argc, char **argv, char *out, size_t cap) {
    if (argc != 4) {
        out_append(out, cap, "ERR ARG");
        return;
    }
    const char *ident = argv[0];
    if (!valid_id(ident)) {
        out_append(out, cap, "ERR ARG");
        return;
    }
    int field = field_index(argv[1]);
    if (field < 0) {
        out_append(out, cap, "ERR FIELD");
        return;
    }
    int cost = 0;
    int quality = 0;
    if (!parse_bounded(argv[2], 0, 100000, &cost) ||
        !parse_bounded(argv[3], 0, 100, &quality)) {
        out_append(out, cap, "ERR RANGE");
        return;
    }
    if (find_item(store, ident) != NULL) {
        out_append(out, cap, "ERR EXISTS");
        return;
    }
    record_action(store, "ADD", ident, 0, 0, 0, 0, -1);
    Item item;
    memset(&item, 0, sizeof(Item));
    snprintf(item.id, sizeof(item.id), "%s", ident);
    item.field = field;
    item.cost = cost;
    item.quality = quality;
    add_item(store, &item);
    out_append(out, cap, "OK ADD %s", ident);
}

void cmd_update(Store *store, int argc, char **argv, char *out, size_t cap) {
    if (argc != 3) {
        out_append(out, cap, "ERR ARG");
        return;
    }
    const char *ident = argv[0];
    if (!valid_id(ident)) {
        out_append(out, cap, "ERR ARG");
        return;
    }
    int cost = 0;
    int quality = 0;
    if (!parse_bounded(argv[1], 0, 100000, &cost) ||
        !parse_bounded(argv[2], 0, 100, &quality)) {
        out_append(out, cap, "ERR RANGE");
        return;
    }
    Item *item = find_item(store, ident);
    if (item == NULL) {
        out_append(out, cap, "ERR NOTFOUND");
        return;
    }
    record_action(store, "SET", ident, item->cost, item->quality,
                  item->runs, item->last, item->field);
    item->cost = cost;
    item->quality = quality;
    out_append(out, cap, "OK SET %s", ident);
}

void cmd_delete(Store *store, int argc, char **argv, char *out, size_t cap) {
    if (argc != 1) {
        out_append(out, cap, "ERR ARG");
        return;
    }
    const char *ident = argv[0];
    if (!valid_id(ident)) {
        out_append(out, cap, "ERR ARG");
        return;
    }
    Item *item = find_item(store, ident);
    if (item == NULL) {
        out_append(out, cap, "ERR NOTFOUND");
        return;
    }
    record_action(store, "DEL", ident, item->cost, item->quality,
                  item->runs, item->last, item->field);
    remove_item(store, ident);
    out_append(out, cap, "OK DEL %s", ident);
}

void cmd_run(Store *store, int argc, char **argv, char *out, size_t cap) {
    if (argc != 2) {
        out_append(out, cap, "ERR ARG");
        return;
    }
    const char *ident = argv[0];
    if (!valid_id(ident)) {
        out_append(out, cap, "ERR ARG");
        return;
    }
    int samples = 0;
    if (!parse_bounded(argv[1], 1, 1000, &samples)) {
        out_append(out, cap, "ERR RANGE");
        return;
    }
    Item *item = find_item(store, ident);
    if (item == NULL) {
        out_append(out, cap, "ERR NOTFOUND");
        return;
    }
    record_action(store, "RUN", ident, item->cost, item->quality,
                  item->runs, item->last, item->field);
    int value = (item->quality * 1000) / (item->cost + 10) + samples;
    item->runs += 1;
    item->last = value;
    out_append(out, cap, "RESULT %s %d", ident, value);
}
