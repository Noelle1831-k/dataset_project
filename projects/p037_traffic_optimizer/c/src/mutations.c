#include "app.h"

void cmd_add(struct Store *store, struct History *history, char **args, int argc,
             char *out, size_t cap) {
    if (!argument_count(argc, 7)) {
        set_output(out, cap, "ERR ARGS");
        return;
    }
    long long values[7];
    if (!parse_ints(args, argc, values)) {
        set_output(out, cap, "ERR ARGS");
        return;
    }
    bool valid = in_range(values[0], 1, 100000) && in_range(values[1], 1, MAX_NODE) &&
                 in_range(values[2], 1, MAX_NODE) && in_range(values[3], 1, 1000000) &&
                 in_range(values[4], 1, 1000) && in_range(values[5], 0, 10) &&
                 in_range(values[6], 0, 20);
    if (!valid) {
        set_output(out, cap, "ERR RANGE");
        return;
    }
    if (store_find(store, (int)values[0]) >= 0) {
        set_output(out, cap, "ERR DUP");
        return;
    }
    if (store->count >= MAX_ROADS) {
        set_output(out, cap, "ERR LIMIT");
        return;
    }
    struct Road road;
    road.road_id = (int)values[0];
    road.src = (int)values[1];
    road.dst = (int)values[2];
    road.distance = (int)values[3];
    road.speed = (int)values[4];
    road.congestion = (int)values[5];
    road.accidents = (int)values[6];
    road.active = true;
    int index = store_add(store, &road);
    if (index < 0) {
        set_output(out, cap, "ERR LIMIT");
        return;
    }
    history_record_add(history, index);
    append_output(out, cap, "OK ADD %lld", values[0]);
}

void cmd_update(struct Store *store, struct History *history, char **args, int argc,
                char *out, size_t cap) {
    if (!argument_count(argc, 3)) {
        set_output(out, cap, "ERR ARGS");
        return;
    }
    long long values[3];
    if (!parse_ints(args, argc, values)) {
        set_output(out, cap, "ERR ARGS");
        return;
    }
    if (!in_range(values[0], 1, 100000)) {
        set_output(out, cap, "ERR RANGE");
        return;
    }
    if (!in_range(values[1], 0, 10) || !in_range(values[2], 0, 20)) {
        set_output(out, cap, "ERR RANGE");
        return;
    }
    int index = store_find(store, (int)values[0]);
    if (index < 0) {
        set_output(out, cap, "ERR NOTFOUND");
        return;
    }
    struct Road *road = &store->roads[index];
    history_record_update(history, index, road->congestion, road->accidents);
    road->congestion = (int)values[1];
    road->accidents = (int)values[2];
    append_output(out, cap, "OK UPDATE %lld", values[0]);
}

void cmd_del(struct Store *store, struct History *history, char **args, int argc,
             char *out, size_t cap) {
    if (!argument_count(argc, 1)) {
        set_output(out, cap, "ERR ARGS");
        return;
    }
    long long value = 0;
    if (!parse_int_token(args[0], &value)) {
        set_output(out, cap, "ERR ARGS");
        return;
    }
    if (!in_range(value, 1, 100000)) {
        set_output(out, cap, "ERR RANGE");
        return;
    }
    int index = store_find(store, (int)value);
    if (index < 0) {
        set_output(out, cap, "ERR NOTFOUND");
        return;
    }
    history_record_delete(history, index);
    store_deactivate(store, index);
    append_output(out, cap, "OK DEL %lld", value);
}

void cmd_undo(struct Store *store, struct History *history, char *out, size_t cap) {
    int action = history_undo(history, store);
    if (action == 0) {
        set_output(out, cap, "ERR EMPTY");
        return;
    }
    if (action == 1) {
        append_output(out, cap, "OK UNDO ADD");
    } else if (action == 2) {
        append_output(out, cap, "OK UNDO UPDATE");
    } else {
        append_output(out, cap, "OK UNDO DEL");
    }
}
