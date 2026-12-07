#include "app.h"

static int parse_chords(char tokens[][TOKEN_MAX], int start, int count, Chord *out, int *out_len) {
    int total = 0;
    int ok = 1;
    int i = start;
    while (i < count) {
        Chord chord;
        if (!parse_chord(tokens[i], &chord)) {
            ok = 0;
        } else if (total < MAX_CHORDS) {
            out[total] = chord;
        }
        total += 1;
        i += 1;
    }
    *out_len = total;
    return ok;
}

static void snapshot_track(Track *dst, Track *src) {
    if (src != NULL) {
        track_copy(dst, src);
    }
}

void cmd_load(Store *store, History *hist, char tokens[][TOKEN_MAX], int count) {
    if (count - 1 < 5) {
        printf("ERR ARG\n");
        return;
    }
    const char *tid = tokens[1];
    if (!valid_id(tid)) {
        printf("ERR ID\n");
        return;
    }
    int key_root = parse_note(tokens[2]);
    if (key_root < 0) {
        printf("ERR KEY\n");
        return;
    }
    if (strcmp(tokens[3], "maj") != 0 && strcmp(tokens[3], "min") != 0) {
        printf("ERR KEY\n");
        return;
    }
    long long tempo = 0;
    if (!parse_int_strict(tokens[4], &tempo)) {
        printf("ERR ARG\n");
        return;
    }
    if (tempo < 40 || tempo > 240) {
        printf("ERR TEMPO\n");
        return;
    }
    Chord chords[MAX_CHORDS];
    int chord_count = 0;
    if (!parse_chords(tokens, 5, count, chords, &chord_count)) {
        printf("ERR CHORD\n");
        return;
    }
    if (chord_count > MAX_CHORDS) {
        printf("ERR CAPACITY\n");
        return;
    }
    Track *existing = store_get(store, tid);
    if (existing == NULL && store_count(store) >= MAX_TRACKS) {
        printf("ERR CAPACITY\n");
        return;
    }
    Track snapshot;
    snapshot_track(&snapshot, existing);
    hist_record(hist, tid, existing == NULL ? NULL : &snapshot);
    Track track;
    memcpy(track.tid, tid, ID_MAX);
    track.root = key_root;
    strcpy(track.mode, tokens[3]);
    track.tempo = (int)tempo;
    track.len = chord_count;
    int i = 0;
    while (i < chord_count) {
        track.chords[i] = chords[i];
        i += 1;
    }
    store_put(store, &track);
    printf("OK LOAD %s %d\n", tid, chord_count);
}

void cmd_append(Store *store, History *hist, char tokens[][TOKEN_MAX], int count) {
    if (count - 1 < 2) {
        printf("ERR ARG\n");
        return;
    }
    const char *tid = tokens[1];
    if (!valid_id(tid)) {
        printf("ERR ID\n");
        return;
    }
    Track *track = store_get(store, tid);
    if (track == NULL) {
        printf("ERR ID\n");
        return;
    }
    Chord chords[MAX_CHORDS];
    int chord_count = 0;
    if (!parse_chords(tokens, 2, count, chords, &chord_count)) {
        printf("ERR CHORD\n");
        return;
    }
    if (track->len + chord_count > MAX_CHORDS) {
        printf("ERR CAPACITY\n");
        return;
    }
    Track snapshot;
    track_copy(&snapshot, track);
    hist_record(hist, tid, &snapshot);
    int i = 0;
    while (i < chord_count) {
        track->chords[track->len] = chords[i];
        track->len += 1;
        i += 1;
    }
    printf("OK APPEND %s %d\n", tid, track->len);
}

void cmd_set(Store *store, History *hist, char tokens[][TOKEN_MAX], int count) {
    if (count - 1 < 3) {
        printf("ERR ARG\n");
        return;
    }
    const char *tid = tokens[1];
    if (!valid_id(tid)) {
        printf("ERR ID\n");
        return;
    }
    long long index = 0;
    if (!parse_int_strict(tokens[2], &index)) {
        printf("ERR ARG\n");
        return;
    }
    Track *track = store_get(store, tid);
    if (track == NULL) {
        printf("ERR ID\n");
        return;
    }
    if (index < 0 || index >= track->len) {
        printf("ERR RANGE\n");
        return;
    }
    Chord chord;
    if (!parse_chord(tokens[3], &chord)) {
        printf("ERR CHORD\n");
        return;
    }
    Track snapshot;
    track_copy(&snapshot, track);
    hist_record(hist, tid, &snapshot);
    track->chords[index] = chord;
    char canonical[16];
    canonical_chord(chord, canonical);
    printf("OK SET %s %lld %s\n", tid, index, canonical);
}

void cmd_del(Store *store, History *hist, char tokens[][TOKEN_MAX], int count) {
    if (count - 1 < 3) {
        printf("ERR ARG\n");
        return;
    }
    const char *tid = tokens[1];
    if (!valid_id(tid)) {
        printf("ERR ID\n");
        return;
    }
    long long lo = 0;
    long long hi = 0;
    if (!parse_int_strict(tokens[2], &lo) || !parse_int_strict(tokens[3], &hi)) {
        printf("ERR ARG\n");
        return;
    }
    Track *track = store_get(store, tid);
    if (track == NULL) {
        printf("ERR ID\n");
        return;
    }
    if (lo < 0 || lo > hi || hi >= track->len) {
        printf("ERR RANGE\n");
        return;
    }
    long long remaining = track->len - (hi - lo + 1);
    if (remaining < 1) {
        printf("ERR EMPTY\n");
        return;
    }
    Track snapshot;
    track_copy(&snapshot, track);
    hist_record(hist, tid, &snapshot);
    int removed = (int)(hi - lo + 1);
    int tail = track->len - (int)hi - 1;
    if (tail > 0) {
        memmove(&track->chords[lo], &track->chords[hi + 1], (size_t)tail * sizeof(Chord));
    }
    track->len -= removed;
    printf("OK DEL %s %d %d\n", tid, removed, track->len);
}
