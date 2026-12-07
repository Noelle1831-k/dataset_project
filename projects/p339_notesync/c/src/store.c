#include "app.h"

void state_init(State *st) {
    memset(st, 0, sizeof(State));
    st->note_count = 0;
    st->device_count = 0;
    st->seq = 0;
    st->c_create = 0;
    st->c_edit = 0;
    st->c_tag = 0;
    st->c_del = 0;
    st->c_restore = 0;
    st->c_sync = 0;
    st->c_synced = 0;
}

int state_next_seq(State *st) {
    st->seq += 1;
    return st->seq;
}

Note *note_find(State *st, const char *nid) {
    int i = 0;
    while (i < MAX_NOTES) {
        if (st->notes[i].used && strcmp(st->notes[i].id, nid) == 0) {
            return &st->notes[i];
        }
        i += 1;
    }
    return NULL;
}

Note *note_alloc(State *st) {
    int i = 0;
    while (i < MAX_NOTES) {
        if (!st->notes[i].used) {
            memset(&st->notes[i], 0, sizeof(Note));
            st->notes[i].used = 1;
            st->note_count += 1;
            return &st->notes[i];
        }
        i += 1;
    }
    return NULL;
}

void note_init(Note *note, const char *nid, const char *title, const char *body,
               const char *tag, int stamp) {
    memset(note, 0, sizeof(Note));
    note->used = 1;
    snprintf(note->id, sizeof(note->id), "%s", nid);
    snprintf(note->title, sizeof(note->title), "%s", title);
    snprintf(note->body, sizeof(note->body), "%s", body);
    snprintf(note->tag, sizeof(note->tag), "%s", tag);
    note->rev = 1;
    note->mod_seq = stamp;
    note->vnext = 2;
    note->vcount = 1;
    note->versions[0].seq = 1;
    snprintf(note->versions[0].body, sizeof(note->versions[0].body), "%s", body);
}

void note_record(Note *note, const char *body) {
    int i = 0;
    if (note->vcount == VERS_CAP) {
        for (i = 1; i < VERS_CAP; i += 1) {
            note->versions[i - 1] = note->versions[i];
        }
        note->vcount -= 1;
    }
    note->versions[note->vcount].seq = note->vnext;
    snprintf(note->versions[note->vcount].body, BODY_LEN + 1, "%s", body);
    note->vcount += 1;
    note->vnext += 1;
}

int note_find_version(const Note *note, int seq, char *out) {
    int i = 0;
    while (i < note->vcount) {
        if (note->versions[i].seq == seq) {
            snprintf(out, BODY_LEN + 1, "%s", note->versions[i].body);
            return 1;
        }
        i += 1;
    }
    return 0;
}

int note_remove(State *st, const char *nid) {
    int i = 0;
    while (i < MAX_NOTES) {
        if (st->notes[i].used && strcmp(st->notes[i].id, nid) == 0) {
            st->notes[i].used = 0;
            st->note_count -= 1;
            return 1;
        }
        i += 1;
    }
    return 0;
}

void state_snapshot(const State *st, Snapshot *snap) {
    snap->state = *st;
}

void state_restore(State *st, const Snapshot *snap) {
    *st = snap->state;
}
