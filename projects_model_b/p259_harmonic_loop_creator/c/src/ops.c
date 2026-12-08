#include "common.h"

StatusCode ops_create(Registry *reg, const char *loop_id, int tempo, int key,
                      char *out, size_t cap) {
    if (reg_exists(reg, loop_id)) {
        return ST_EXISTS;
    }
    Loop loop;
    memset(&loop, 0, sizeof(loop));
    snprintf(loop.id, sizeof(loop.id), "%s", loop_id);
    loop.tempo = tempo;
    loop.key = key;
    if (!reg_insert(reg, &loop)) {
        return ST_RANGE;
    }
    snprintf(out, cap, "OK CREATED %s tempo=%d key=%d", loop_id, tempo, key);
    return ST_OK;
}

StatusCode ops_set(Registry *reg, Journal *journal, const char *loop_id, int slot,
                   int degree, const char *quality, int beats, char *out, size_t cap) {
    Loop *loop = reg_find(reg, loop_id);
    if (loop == NULL) {
        return ST_NOT_FOUND;
    }
    StatusCode status = jrn_record(journal, loop);
    if (status != ST_OK) {
        return status;
    }
    Chord *chord = &loop->chords[slot];
    chord->degree = degree;
    snprintf(chord->quality, sizeof(chord->quality), "%s", quality);
    chord->beats = beats;
    if (!loop->used[slot]) {
        loop->used[slot] = true;
        loop->chord_count++;
    }
    snprintf(out, cap, "OK SET %s slot=%d chords=%d", loop_id, slot, loop->chord_count);
    return ST_OK;
}

StatusCode ops_remove(Registry *reg, Journal *journal, const char *loop_id, int slot,
                      char *out, size_t cap) {
    Loop *loop = reg_find(reg, loop_id);
    if (loop == NULL || !loop->used[slot]) {
        return ST_NOT_FOUND;
    }
    StatusCode status = jrn_record(journal, loop);
    if (status != ST_OK) {
        return status;
    }
    loop->used[slot] = false;
    loop->chord_count--;
    snprintf(out, cap, "OK REMOVED %s slot=%d chords=%d", loop_id, slot, loop->chord_count);
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, const char *loop_id,
                        int steps, char *out, size_t cap) {
    if (reg_find(reg, loop_id) == NULL) {
        return ST_NOT_FOUND;
    }
    Loop snapshot;
    StatusCode status = jrn_rollback(journal, loop_id, steps, &snapshot);
    if (status != ST_OK) {
        return status;
    }
    reg_replace(reg, &snapshot);
    snprintf(out, cap, "OK ROLLBACK %s steps=%d chords=%d",
             loop_id, steps, snapshot.chord_count);
    return ST_OK;
}
