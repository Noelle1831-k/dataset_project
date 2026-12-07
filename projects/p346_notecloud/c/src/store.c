#include "app.h"

int store_nb_index(Store *st, const char *id) {
    for (int i = 0; i < st->nb_count; i++) {
        if (strcmp(st->notebooks[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

Notebook *store_get_notebook(Store *st, const char *id) {
    int index = store_nb_index(st, id);
    if (index < 0) {
        return NULL;
    }
    return &st->notebooks[index];
}

int store_note_index(Store *st, const char *id) {
    for (int i = 0; i < st->note_count; i++) {
        if (strcmp(st->notes[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

bool store_has_note(Store *st, const char *id) {
    return store_note_index(st, id) >= 0;
}

Note *store_get_note(Store *st, const char *id) {
    int index = store_note_index(st, id);
    if (index < 0 || !st->notes[index].alive) {
        return NULL;
    }
    return &st->notes[index];
}

void store_add_notebook(Store *st, const char *id, const char *name, int capacity) {
    if (st->nb_count >= MAX_NOTEBOOKS) {
        return;
    }
    Notebook *notebook = &st->notebooks[st->nb_count];
    memset(notebook, 0, sizeof(Notebook));
    copy_str(notebook->id, MAX_ID_LEN + 1, id);
    copy_str(notebook->name, MAX_TITLE_LEN + 1, name);
    notebook->capacity = capacity;
    notebook->note_count = 0;
    st->nb_count += 1;
}

int store_add_note(Store *st, const Note *note) {
    if (st->note_count >= MAX_NOTES) {
        return -1;
    }
    int index = st->note_count;
    st->notes[index] = *note;
    st->note_count += 1;
    Notebook *notebook = store_get_notebook(st, note->nb_id);
    if (notebook != NULL) {
        notebook->note_count += 1;
    }
    return index;
}

Note *store_remove_note(Store *st, const char *id) {
    int index = store_note_index(st, id);
    if (index < 0 || !st->notes[index].alive) {
        return NULL;
    }
    st->notes[index].alive = false;
    Note *note = &st->notes[index];
    Notebook *notebook = store_get_notebook(st, note->nb_id);
    if (notebook != NULL) {
        notebook->note_count -= 1;
    }
    return note;
}

void store_restore_note(Store *st, const Note *note) {
    int index = store_note_index(st, note->id);
    if (index < 0) {
        if (st->note_count >= MAX_NOTES) {
            return;
        }
        index = st->note_count;
        st->note_count += 1;
    }
    st->notes[index] = *note;
    Notebook *notebook = store_get_notebook(st, note->nb_id);
    if (notebook != NULL) {
        notebook->note_count += 1;
    }
}

void store_restore_fields(Note *note, const Note *snap) {
    note->body_len = snap->body_len;
    note->score = snap->score;
    note->tag_count = snap->tag_count;
    for (int i = 0; i < MAX_TAGS; i++) {
        copy_str(note->tags[i], MAX_ID_LEN + 1, snap->tags[i]);
    }
    note->synced = snap->synced;
}

int store_alive_notes(Store *st, Note **out, int max) {
    int count = 0;
    for (int i = 0; i < st->note_count && count < max; i++) {
        if (st->notes[i].alive) {
            out[count] = &st->notes[i];
            count += 1;
        }
    }
    return count;
}

int store_total_bytes(Store *st) {
    int total = 0;
    for (int i = 0; i < st->note_count; i++) {
        if (st->notes[i].alive) {
            total += st->notes[i].body_len;
        }
    }
    return total;
}
