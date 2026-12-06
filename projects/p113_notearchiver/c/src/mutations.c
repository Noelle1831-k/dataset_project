#include "app.h"

const char *mutate_add(App *app, int note_id, const char *notebook, int score,
                       const char *tag) {
    if (find_note(&app->state, note_id) != NULL) {
        return "DUP_ID";
    }
    if (app->state.count >= MAX_NOTES) {
        return "FULL";
    }
    push_history(app);
    make_note(&app->state.notes[app->state.count], note_id, notebook, score, tag);
    app->state.count += 1;
    return NULL;
}

const char *mutate_archive(App *app, int note_id) {
    Note *note = find_note(&app->state, note_id);
    if (note == NULL) {
        return "NO_ID";
    }
    if (note->archived) {
        return "STATE";
    }
    push_history(app);
    note->archived = 1;
    return NULL;
}

const char *mutate_restore(App *app, int note_id) {
    Note *note = find_note(&app->state, note_id);
    if (note == NULL) {
        return "NO_ID";
    }
    if (!note->archived) {
        return "STATE";
    }
    push_history(app);
    note->archived = 0;
    return NULL;
}

const char *mutate_tag(App *app, int note_id, const char *tag) {
    Note *note = find_note(&app->state, note_id);
    if (note == NULL) {
        return "NO_ID";
    }
    if (has_tag(note, tag)) {
        return "DUP_TAG";
    }
    if (note->tag_count >= MAX_TAGS) {
        return "TAG_LIMIT";
    }
    push_history(app);
    size_t length = strlen(tag);
    memcpy(note->tags[note->tag_count], tag, length);
    note->tags[note->tag_count][length] = '\0';
    note->tag_count += 1;
    return NULL;
}
