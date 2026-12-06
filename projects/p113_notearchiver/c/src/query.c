#include "app.h"

int note_matches(const Note *note, const char *tag, int minimum) {
    if (!note->archived) {
        return 0;
    }
    if (note->score < minimum) {
        return 0;
    }
    return has_tag(note, tag);
}

int search_archived(State *state, const char *tag, int minimum, Note **out,
                    int cap) {
    int total = 0;
    for (int index = 0; index < state->count; index += 1) {
        Note *note = &state->notes[index];
        if (!note_matches(note, tag, minimum)) {
            continue;
        }
        if (total < cap) {
            out[total] = note;
            total += 1;
        }
    }
    return total;
}

int count_archived(State *state, const char *notebook) {
    int total = 0;
    for (int index = 0; index < state->count; index += 1) {
        Note *note = &state->notes[index];
        if (strcmp(note->notebook, notebook) != 0) {
            continue;
        }
        if (note->archived) {
            total += 1;
        }
    }
    return total;
}

int count_active(State *state, const char *notebook) {
    int total = 0;
    for (int index = 0; index < state->count; index += 1) {
        Note *note = &state->notes[index];
        if (strcmp(note->notebook, notebook) != 0) {
            continue;
        }
        if (!note->archived) {
            total += 1;
        }
    }
    return total;
}
