#include "app.h"

static const long long HASH_MAX = 1000000000LL;
static const long long TIME_MAX = 1000000000LL;
static const long long OFFSET_LIMIT = 1000000LL;

void cmd_load(Store *store, UndoLog *log, TokenList *args) {
    if (args->count != 4) {
        printf("ERR ARGS\n");
        return;
    }
    char tid[ID_LEN];
    long long video_hash = 0;
    long long fps = 0;
    long long cap = 0;
    if (!parse_ident(args->items[0], tid)) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_bounded(args->items[1], 1, HASH_MAX, &video_hash)) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_bounded(args->items[2], 1, 120, &fps)) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_bounded(args->items[3], 0, 2000, &cap)) {
        printf("ERR ARGS\n");
        return;
    }
    if (store_exists(store, tid)) {
        printf("ERR DUP\n");
        return;
    }
    Track *track = store_acquire(store, tid, video_hash, (int)fps, (int)cap);
    if (track == NULL) {
        printf("ERR CAP\n");
        return;
    }
    undo_push(log, "load", tid, 0, 0);
    printf("OK %s\n", tid);
}

void cmd_cue(Store *store, UndoLog *log, TokenList *args) {
    if (args->count != 4) {
        printf("ERR ARGS\n");
        return;
    }
    char tid[ID_LEN];
    long long start = 0;
    long long end = 0;
    long long text = 0;
    if (!parse_ident(args->items[0], tid)) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_bounded(args->items[1], 0, TIME_MAX, &start)) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_bounded(args->items[2], 1, TIME_MAX, &end)) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_bounded(args->items[3], 1, HASH_MAX, &text)) {
        printf("ERR ARGS\n");
        return;
    }
    if (start >= end) {
        printf("ERR RANGE\n");
        return;
    }
    Track *track = store_find(store, tid);
    if (track == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    if (track->cue_count >= track->cap) {
        printf("ERR CAP\n");
        return;
    }
    Cue *cue = &track->cues[track->cue_count];
    cue->start = start;
    cue->end = end;
    cue->text = text;
    track->cue_count += 1;
    undo_push(log, "cue", tid, 0, 0);
    printf("OK %d\n", track->cue_count);
}

void cmd_shift(Store *store, UndoLog *log, TokenList *args) {
    if (args->count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    char tid[ID_LEN];
    long long delta = 0;
    if (!parse_ident(args->items[0], tid)) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_bounded(args->items[1], -OFFSET_LIMIT, OFFSET_LIMIT, &delta)) {
        printf("ERR ARGS\n");
        return;
    }
    Track *track = store_find(store, tid);
    if (track == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    long long total = track->offset + delta;
    if (total < -MAX_OFFSET || total > MAX_OFFSET) {
        printf("ERR RANGE\n");
        return;
    }
    long long previous = track->offset;
    track->offset = total;
    undo_push(log, "shift", tid, previous, track->bp);
    printf("OK %lld\n", total);
}

void cmd_drift(Store *store, UndoLog *log, TokenList *args) {
    if (args->count != 2) {
        printf("ERR ARGS\n");
        return;
    }
    char tid[ID_LEN];
    long long factor = 0;
    if (!parse_ident(args->items[0], tid)) {
        printf("ERR ARGS\n");
        return;
    }
    if (!parse_bounded(args->items[1], MIN_BP, MAX_BP, &factor)) {
        printf("ERR ARGS\n");
        return;
    }
    Track *track = store_find(store, tid);
    if (track == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    if (track->bp == (int)factor) {
        printf("OK %lld\n", factor);
        return;
    }
    long long previous = track->bp;
    track->bp = (int)factor;
    undo_push(log, "drift", tid, track->offset, previous);
    printf("OK %lld\n", factor);
}

void cmd_drop(Store *store, UndoLog *log, TokenList *args) {
    if (args->count != 1) {
        printf("ERR ARGS\n");
        return;
    }
    char tid[ID_LEN];
    if (!parse_ident(args->items[0], tid)) {
        printf("ERR ARGS\n");
        return;
    }
    Track *track = store_find(store, tid);
    if (track == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    track->state = DROPPED;
    undo_push(log, "drop", tid, 0, 0);
    printf("OK %d\n", store_active_count(store));
}
