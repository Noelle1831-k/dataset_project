#include "app.h"

static int comes_before(const Entry *left, const Entry *right) {
    if (left->ms != right->ms) {
        return left->ms < right->ms;
    }
    return strcmp(left->cid, right->cid) < 0;
}

static int rank_entries(const Entry *entries, int count, Entry *ranked) {
    int used = 0;
    for (int i = 0; i < count; i += 1) {
        Entry entry = entries[i];
        int slot = used;
        while (slot > 0 && comes_before(&entry, &ranked[slot - 1])) {
            ranked[slot] = ranked[slot - 1];
            slot -= 1;
        }
        ranked[slot] = entry;
        used += 1;
    }
    return used;
}

void cmd_best(Store *store, UndoStack *stack, const TokenList *tokens, Reply *reply) {
    (void)stack;
    reply->count = 0;
    if (tokens->count != 2) {
        reply_line(reply, "ERR ARGS");
        return;
    }
    char tid[ID_MAX_LEN + 1];
    const char *err = parse_id_arg(tokens, 1, tid);
    if (err != NULL) {
        reply_line(reply, err);
        return;
    }
    if (find_track(store, tid) == NULL) {
        reply_line(reply, "ERR NO_TRACK");
        return;
    }
    Entry entries[MAX_LAPS];
    Entry ranked[MAX_LAPS];
    int count = track_entries(store, tid, entries, MAX_LAPS);
    int used = rank_entries(entries, count, ranked);
    reply_format(reply, "BEST %s %d", tid, used);
    for (int place = 0; place < used; place += 1) {
        if (place >= TOP_LIMIT) {
            break;
        }
        reply_format(reply, "R %d %s %lld", place + 1, ranked[place].cid, ranked[place].ms);
    }
}
