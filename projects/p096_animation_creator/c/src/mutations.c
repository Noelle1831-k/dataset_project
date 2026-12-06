#include "app.h"

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

void cmd_def(Store *store, History *history, char **args, int argc) {
    int id = 0;
    Track track;
    UndoAction action;
    if (argc != 3) {
        fail("ARG");
        return;
    }
    if (!is_digit_token(args[0])) {
        fail("TYPE");
        return;
    }
    if (!parse_id(args[0], &id)) {
        fail("ID");
        return;
    }
    if (!valid_name(args[1])) {
        fail("NAME");
        return;
    }
    if (kind_code(args[2]) < 0) {
        fail("KIND");
        return;
    }
    if (store_find(store, id) != NULL) {
        fail("DUP");
        return;
    }
    memset(&track, 0, sizeof(Track));
    track.id = id;
    snprintf(track.name, MAX_NAME, "%s", args[1]);
    snprintf(track.kind, sizeof(track.kind), "%s", args[2]);
    track.key_count = 0;
    if (!store_add(store, &track)) {
        fail("FULL");
        return;
    }
    action.op = 0;
    action.id = id;
    action.frame = 0;
    memset(&action.snapshot, 0, sizeof(Track));
    history_record(history, &action);
    printf("OK DEF %d\n", id);
}

void cmd_key(Store *store, History *history, char **args, int argc) {
    int id = 0;
    long long frame = 0;
    long long x = 0;
    long long y = 0;
    int ease = 0;
    int count = 0;
    Track *track = NULL;
    UndoAction action;
    if (argc != 5) {
        fail("ARG");
        return;
    }
    for (int i = 0; i < 4; i++) {
        if (!is_digit_token(args[i])) {
            fail("TYPE");
            return;
        }
    }
    if (!parse_id(args[0], &id)) {
        fail("ID");
        return;
    }
    if (!parse_frame(args[1], &frame)) {
        fail("FRAME");
        return;
    }
    if (!parse_coord(args[2], &x) || !parse_coord(args[3], &y)) {
        fail("RANGE");
        return;
    }
    ease = ease_code(args[4]);
    if (ease < 0) {
        fail("EASE");
        return;
    }
    track = store_find(store, id);
    if (track == NULL) {
        fail("NOTFOUND");
        return;
    }
    count = track->key_count;
    if (count >= MAX_KEYS) {
        fail("FULL");
        return;
    }
    if (!key_insert(track, frame, x, y, ease)) {
        fail("FRAME");
        return;
    }
    action.op = 1;
    action.id = id;
    action.frame = frame;
    memset(&action.snapshot, 0, sizeof(Track));
    history_record(history, &action);
    printf("OK KEY %d %lld %d\n", id, frame, count + 1);
}

void cmd_del(Store *store, History *history, char **args, int argc) {
    int id = 0;
    int index = 0;
    Track track;
    UndoAction action;
    if (argc != 1) {
        fail("ARG");
        return;
    }
    if (!is_digit_token(args[0])) {
        fail("TYPE");
        return;
    }
    if (!parse_id(args[0], &id)) {
        fail("ID");
        return;
    }
    index = store_find_index(store, id);
    if (index < 0) {
        fail("NOTFOUND");
        return;
    }
    memset(&track, 0, sizeof(Track));
    if (!store_remove_at(store, index, &track)) {
        fail("NOTFOUND");
        return;
    }
    action.op = 2;
    action.id = id;
    action.frame = 0;
    action.snapshot = track;
    history_record(history, &action);
    printf("OK DEL %d %d\n", id, track.key_count);
}
