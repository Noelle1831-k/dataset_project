#include "common.h"

void jrn_init(JrnLog *journal) {
    journal->states = NULL;
    journal->entries = NULL;
    journal->length = 0;
    journal->capacity = 0;
}

void jrn_clear(JrnLog *journal) {
    for (size_t index = 0; index < journal->length; index++) {
        reg_snapshot_free(&journal->states[index]);
    }
    free(journal->states);
    free(journal->entries);
    journal->states = NULL;
    journal->entries = NULL;
    journal->length = 0;
    journal->capacity = 0;
}

StatusCode jrn_push(JrnLog *journal, const RegSnapshot *state,
                    const JrnEntry *entry) {
    if (journal->length == journal->capacity) {
        size_t next_capacity = journal->capacity == 0
            ? JRN_INITIAL_CAPACITY : journal->capacity * 2;
        RegSnapshot *next_states = (RegSnapshot *)realloc(
            journal->states, next_capacity * sizeof(RegSnapshot));
        if (next_states == NULL) {
            return ST_MEM;
        }
        journal->states = next_states;
        JrnEntry *next_entries = (JrnEntry *)realloc(
            journal->entries, next_capacity * sizeof(JrnEntry));
        if (next_entries == NULL) {
            return ST_MEM;
        }
        journal->entries = next_entries;
        journal->capacity = next_capacity;
    }
    journal->states[journal->length] = *state;
    journal->entries[journal->length] = *entry;
    journal->length++;
    return ST_OK;
}

bool jrn_can_undo(const JrnLog *journal) {
    return journal->length > 0;
}

StatusCode jrn_pop(JrnLog *journal, RegSnapshot *state, JrnEntry *entry) {
    if (journal->length == 0) {
        return ST_UNDO_EMPTY;
    }
    journal->length--;
    *state = journal->states[journal->length];
    *entry = journal->entries[journal->length];
    return ST_OK;
}

size_t jrn_count(const JrnLog *journal) {
    return journal->length;
}

StatusCode jrn_last(const JrnLog *journal, JrnEntry *entry) {
    if (journal->length == 0) {
        return ST_UNDO_EMPTY;
    }
    *entry = journal->entries[journal->length - 1];
    return ST_OK;
}

JrnEntry jrn_build_entry(int64_t turn, int r1, int c1, int r2, int c2,
                         int64_t gain, int64_t combo, int64_t score) {
    JrnEntry entry;
    entry.turn = turn;
    entry.r1 = r1;
    entry.c1 = c1;
    entry.r2 = r2;
    entry.c2 = c2;
    entry.gain = gain;
    entry.combo = combo;
    entry.score = score;
    return entry;
}

void jrn_render_last(const JrnEntry *entry, char *out, size_t capacity) {
    snprintf(out, capacity,
             "move=%" PRId64 " at=%d,%d>%d,%d gain=%" PRId64
             " combo=%" PRId64 " score=%" PRId64,
             entry->turn, entry->r1, entry->c1, entry->r2, entry->c2,
             entry->gain, entry->combo, entry->score);
}
