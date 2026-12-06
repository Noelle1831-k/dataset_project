#include "app.h"

static void copy_text(char *destination, const char *source) {
    size_t length = strlen(source);
    if (length >= NAME_LEN) {
        length = NAME_LEN - 1;
    }
    memcpy(destination, source, length);
    destination[length] = '\0';
}

void app_init(App *app) {
    app->state.count = 0;
    app->history.count = 0;
}

int find_note_index(const State *state, int note_id) {
    for (int index = 0; index < state->count; index += 1) {
        if (state->notes[index].id == note_id) {
            return index;
        }
    }
    return -1;
}

Note *find_note(State *state, int note_id) {
    int index = find_note_index(state, note_id);
    if (index < 0) {
        return NULL;
    }
    return &state->notes[index];
}

int has_tag(const Note *note, const char *tag) {
    for (int index = 0; index < note->tag_count; index += 1) {
        if (strcmp(note->tags[index], tag) == 0) {
            return 1;
        }
    }
    return 0;
}

void make_note(Note *dest, int note_id, const char *notebook, int score,
               const char *tag) {
    memset(dest, 0, sizeof(Note));
    dest->id = note_id;
    copy_text(dest->notebook, notebook);
    dest->score = score;
    copy_text(dest->tags[0], tag);
    dest->tag_count = 1;
    dest->archived = 0;
}

int notes_in_notebook(State *state, const char *notebook, Note **out, int cap) {
    int total = 0;
    for (int index = 0; index < state->count; index += 1) {
        if (strcmp(state->notes[index].notebook, notebook) != 0) {
            continue;
        }
        if (total < cap) {
            out[total] = &state->notes[index];
            total += 1;
        }
    }
    return total;
}
