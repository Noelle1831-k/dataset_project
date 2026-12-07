#include "app.h"

void cmd_add(Store *store, History *hist, const Tokens *args, Lines *out) {
    long long size = 0;
    if (args->count < 3) {
        lines_push(out, "ERR MISSING_ARG");
        return;
    }
    if (args->count > 3) {
        lines_push(out, "ERR BAD_ARG");
        return;
    }
    const char *fid = args->items[0];
    const char *path = args->items[2];
    if (!valid_id(fid) || !parse_size(args->items[1], &size) || !valid_path(path)) {
        lines_push(out, "ERR BAD_ARG");
        return;
    }
    if (store_find(store, fid) >= 0) {
        lines_push(out, "ERR DUP_ID");
        return;
    }
    if (store_is_full(store)) {
        lines_push(out, "ERR FULL");
        return;
    }
    if (!store_insert(store, fid, size, path)) {
        lines_push(out, "ERR FULL");
        return;
    }
    history_record(hist, "ADD", fid, size, path);
    lines_pushf(out, "OK ADD %s %lld", fid, size);
}

void cmd_update(Store *store, History *hist, const Tokens *args, Lines *out) {
    long long size = 0;
    long long previous = 0;
    if (args->count < 2) {
        lines_push(out, "ERR MISSING_ARG");
        return;
    }
    if (args->count > 2) {
        lines_push(out, "ERR BAD_ARG");
        return;
    }
    const char *fid = args->items[0];
    if (!valid_id(fid) || !parse_size(args->items[1], &size)) {
        lines_push(out, "ERR BAD_ARG");
        return;
    }
    if (!store_update_size(store, fid, size, &previous)) {
        lines_push(out, "ERR NO_ID");
        return;
    }
    int index = store_find(store, fid);
    history_record(hist, "UPDATE", fid, previous, store->items[index].path);
    lines_pushf(out, "OK UPDATE %s %lld", fid, size);
}

void cmd_del(Store *store, History *hist, const Tokens *args, Lines *out) {
    Record removed;
    if (args->count < 1) {
        lines_push(out, "ERR MISSING_ARG");
        return;
    }
    if (args->count > 1) {
        lines_push(out, "ERR BAD_ARG");
        return;
    }
    const char *fid = args->items[0];
    if (!valid_id(fid)) {
        lines_push(out, "ERR BAD_ARG");
        return;
    }
    if (!store_remove(store, fid, &removed)) {
        lines_push(out, "ERR NO_ID");
        return;
    }
    history_record(hist, "DEL", fid, removed.size, removed.path);
    lines_pushf(out, "OK DEL %s %lld", fid, removed.size);
}

void cmd_cap(Store *store, History *hist, const Tokens *args, Lines *out) {
    long long capacity = 0;
    (void)hist;
    if (args->count < 1) {
        lines_push(out, "ERR MISSING_ARG");
        return;
    }
    if (args->count > 1) {
        lines_push(out, "ERR BAD_ARG");
        return;
    }
    if (!parse_count(args->items[0], &capacity)) {
        lines_push(out, "ERR BAD_ARG");
        return;
    }
    store_set_capacity(store, capacity);
    lines_pushf(out, "OK CAP %lld", capacity);
}

void cmd_undo(Store *store, History *hist, const Tokens *args, Lines *out) {
    long long steps = 1;
    long long value = 0;
    if (args->count > 1) {
        lines_push(out, "ERR BAD_ARG");
        return;
    }
    if (args->count == 1) {
        if (!parse_integer(args->items[0], &value) || value < 1) {
            lines_push(out, "ERR BAD_ARG");
            return;
        }
        steps = value;
    }
    if (!history_can_undo(hist, steps) || steps == 0) {
        lines_push(out, "ERR EMPTY_HISTORY");
        return;
    }
    lines_pushf(out, "OK UNDO %lld", steps);
    history_undo(hist, store, steps, out);
}
