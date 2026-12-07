#include "app.h"

static const char *const TYPES[] = {"linear", "radial"};
static const char *const FIELDS[] = {"type", "angle", "opacity"};

void handle_def(Store *store, History *hist, char **args, int argc, Out *out) {
    int type;
    int angle = 0;
    int opacity = 0;
    if (argc != 4) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!valid_id(args[0])) {
        out_push(out, "ERR ID");
        return;
    }
    type = pick_option(args[1], TYPES, 2);
    if (type < 0) {
        out_push(out, "ERR TYPE");
        return;
    }
    if (!parse_int(args[2], &angle) || !in_range(angle, 0, 360)) {
        out_push(out, "ERR RANGE");
        return;
    }
    if (!parse_int(args[3], &opacity) || !in_range(opacity, 0, 100)) {
        out_push(out, "ERR RANGE");
        return;
    }
    if (gradient_find(store, args[0]) >= 0) {
        out_push(out, "ERR EXISTS");
        return;
    }
    if (store->count >= MAX_GRADIENTS) {
        out_push(out, "ERR CAP");
        return;
    }
    history_push(hist, store);
    store_create(store, args[0], type, angle, opacity);
    out_pushf(out, "OK DEF %s", args[0]);
}

void handle_stop(Store *store, History *hist, char **args, int argc, Out *out) {
    int idx;
    int pos = 0;
    char hx[7];
    if (argc != 3) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!valid_id(args[0])) {
        out_push(out, "ERR ID");
        return;
    }
    idx = gradient_find(store, args[0]);
    if (idx < 0) {
        out_push(out, "ERR NOID");
        return;
    }
    if (!parse_int(args[1], &pos) || !in_range(pos, 0, 100)) {
        out_push(out, "ERR RANGE");
        return;
    }
    if (!norm_hex(args[2], hx)) {
        out_push(out, "ERR HEX");
        return;
    }
    if (stop_index(&store->items[idx], pos) < 0 && stop_count(&store->items[idx]) >= MAX_STOPS) {
        out_push(out, "ERR FULL");
        return;
    }
    history_push(hist, store);
    put_stop(&store->items[idx], pos, hx);
    out_pushf(out, "OK STOP %s %d %d", args[0], pos, store->items[idx].stop_count);
}

void handle_set(Store *store, History *hist, char **args, int argc, Out *out) {
    int idx;
    int field;
    int value = 0;
    if (argc != 3) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!valid_id(args[0])) {
        out_push(out, "ERR ID");
        return;
    }
    idx = gradient_find(store, args[0]);
    if (idx < 0) {
        out_push(out, "ERR NOID");
        return;
    }
    field = pick_option(args[1], FIELDS, 3);
    if (field < 0) {
        out_push(out, "ERR FIELD");
        return;
    }
    if (field == 0) {
        int type = pick_option(args[2], TYPES, 2);
        if (type < 0) {
            out_push(out, "ERR TYPE");
            return;
        }
        history_push(hist, store);
        store->items[idx].type = type;
        out_pushf(out, "OK SET %s type %s", args[0], TYPES[type]);
        return;
    }
    if (field == 1) {
        if (!parse_int(args[2], &value) || !in_range(value, 0, 360)) {
            out_push(out, "ERR RANGE");
            return;
        }
        history_push(hist, store);
        store->items[idx].angle = value;
        out_pushf(out, "OK SET %s angle %d", args[0], value);
        return;
    }
    if (!parse_int(args[2], &value) || !in_range(value, 0, 100)) {
        out_push(out, "ERR RANGE");
        return;
    }
    history_push(hist, store);
    store->items[idx].opacity = value;
    out_pushf(out, "OK SET %s opacity %d", args[0], value);
}

void handle_del(Store *store, History *hist, char **args, int argc, Out *out) {
    if (argc != 1) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!valid_id(args[0])) {
        out_push(out, "ERR ID");
        return;
    }
    if (gradient_find(store, args[0]) < 0) {
        out_push(out, "ERR NOID");
        return;
    }
    history_push(hist, store);
    store_remove(store, args[0]);
    out_pushf(out, "OK DEL %s", args[0]);
}
