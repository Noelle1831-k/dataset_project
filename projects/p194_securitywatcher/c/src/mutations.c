#include "app.h"

void do_add(Store *store, History *history, char **args, int argc, OutBuf *out) {
    int risk = 0;
    char line[OUT_CAP];
    if (argc != 4) {
        out_push(out, "ERR ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        out_push(out, "ERR BAD_ID");
        return;
    }
    if (!valid_kind(args[1])) {
        out_push(out, "ERR BAD_KIND");
        return;
    }
    if (!parse_bounded(args[2], 0, 100, &risk)) {
        out_push(out, "ERR BAD_RISK");
        return;
    }
    if (!valid_name(args[3])) {
        out_push(out, "ERR BAD_NAME");
        return;
    }
    if (store_find(store, args[0]) != NULL) {
        out_push(out, "ERR DUPLICATE");
        return;
    }
    store_insert(store, args[0], args[1], risk, args[3]);
    history_push_add(history, args[0]);
    snprintf(line, OUT_CAP, "OK ADD %s", args[0]);
    out_push(out, line);
}

void do_observe(Store *store, History *history, char **args, int argc,
                OutBuf *out) {
    int delta = 0;
    char line[OUT_CAP];
    if (argc != 2) {
        out_push(out, "ERR ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        out_push(out, "ERR BAD_ID");
        return;
    }
    if (!parse_bounded(args[1], -50, 50, &delta)) {
        out_push(out, "ERR BAD_DELTA");
        return;
    }
    Item *item = store_find(store, args[0]);
    if (item == NULL) {
        out_push(out, "ERR NOENT");
        return;
    }
    if (strcmp(item->status, "open") != 0) {
        out_push(out, "ERR BADSTATE");
        return;
    }
    history_push_item(history, "OBSERVE", item);
    item->obs += 1;
    item->risk += delta;
    if (item->risk < 0) {
        item->risk = 0;
    } else if (item->risk > 100) {
        item->risk = 100;
    }
    if (item->risk >= 90) {
        snprintf(item->status, STATUS_CAP, "%s", "quarantined");
        snprintf(line, OUT_CAP, "OK OBSERVE %s quarantine", item->id);
        out_push(out, line);
        return;
    }
    snprintf(line, OUT_CAP, "OK OBSERVE %s %d", item->id, item->risk);
    out_push(out, line);
}

void do_quarantine(Store *store, History *history, char **args, int argc,
                   OutBuf *out) {
    char line[OUT_CAP];
    if (argc != 1) {
        out_push(out, "ERR ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        out_push(out, "ERR BAD_ID");
        return;
    }
    Item *item = store_find(store, args[0]);
    if (item == NULL) {
        out_push(out, "ERR NOENT");
        return;
    }
    if (strcmp(item->status, "open") != 0) {
        out_push(out, "ERR BADSTATE");
        return;
    }
    history_push_item(history, "QUARANTINE", item);
    snprintf(item->status, STATUS_CAP, "%s", "quarantined");
    snprintf(line, OUT_CAP, "OK QUARANTINE %s", item->id);
    out_push(out, line);
}

void do_purge(Store *store, History *history, char **args, int argc,
              OutBuf *out) {
    Item *rows[OUT_MAX];
    char line[OUT_CAP];
    int threshold = 0;
    if (argc != 1) {
        out_push(out, "ERR ARGS");
        return;
    }
    if (!parse_bounded(args[0], 0, 100, &threshold)) {
        out_push(out, "ERR BAD_THRESHOLD");
        return;
    }
    int n = store_collect(store, "ALL", rows, OUT_MAX);
    int touched = 0;
    for (int i = 0; i < n; i += 1) {
        if (strcmp(rows[i]->status, "removed") != 0 &&
            rows[i]->risk >= threshold) {
            rows[touched] = rows[i];
            touched += 1;
        }
    }
    if (touched > 0) {
        history_push_purge(history, rows, touched);
        for (int i = 0; i < touched; i += 1) {
            snprintf(rows[i]->status, STATUS_CAP, "%s", "removed");
        }
    }
    snprintf(line, OUT_CAP, "OK PURGE %d", touched);
    out_push(out, line);
}
