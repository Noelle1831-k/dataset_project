#include "app.h"

static void set_tags(Note *note, char tags[MAX_TAGS][MAX_ID_LEN + 1], int tag_count) {
    note->tag_count = tag_count;
    for (int i = 0; i < MAX_TAGS; i++) {
        if (i < tag_count) {
            copy_str(note->tags[i], MAX_ID_LEN + 1, tags[i]);
        } else {
            copy_str(note->tags[i], MAX_ID_LEN + 1, "");
        }
    }
}

void cmd_nb(Store *st, char **args, int argc, Out *out) {
    if (argc != 3) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    int capacity = 0;
    if (!is_ident(args[0], MAX_ID_LEN) || !is_ident(args[1], MAX_TITLE_LEN)
            || !parse_int(args[2], 1, 200, &capacity)) {
        out_add(out, "ERR ARG");
        return;
    }
    if (store_get_notebook(st, args[0]) != NULL) {
        out_add(out, "ERR DUP");
        return;
    }
    if (st->nb_count >= MAX_NOTEBOOKS) {
        out_add(out, "ERR CAP");
        return;
    }
    store_add_notebook(st, args[0], args[1], capacity);
    st->rev += 1;
    out_add(out, "OK NB %s %d", args[0], capacity);
}

void cmd_note(Store *st, History *hist, char **args, int argc, Out *out) {
    if (argc != 6) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    int body_len = 0;
    int score = 0;
    int tag_count = 0;
    char tags[MAX_TAGS][MAX_ID_LEN + 1];
    if (!is_ident(args[1], MAX_ID_LEN) || !is_ident(args[2], MAX_TITLE_LEN)) {
        out_add(out, "ERR ARG");
        return;
    }
    if (!parse_int(args[3], 0, 100000, &body_len)
            || !parse_int(args[4], 0, 1000, &score)
            || !parse_tags(args[5], tags, &tag_count)) {
        out_add(out, "ERR ARG");
        return;
    }
    Notebook *notebook = store_get_notebook(st, args[0]);
    if (notebook == NULL) {
        out_add(out, "ERR NOENT");
        return;
    }
    if (store_has_note(st, args[1])) {
        out_add(out, "ERR DUP");
        return;
    }
    if (notebook->note_count >= notebook->capacity) {
        out_add(out, "ERR CAP");
        return;
    }
    if (history_is_full(hist)) {
        out_add(out, "ERR CAP");
        return;
    }
    Note note;
    memset(&note, 0, sizeof(Note));
    copy_str(note.id, MAX_ID_LEN + 1, args[1]);
    copy_str(note.nb_id, MAX_ID_LEN + 1, args[0]);
    copy_str(note.title, MAX_TITLE_LEN + 1, args[2]);
    note.body_len = body_len;
    note.score = score;
    set_tags(&note, tags, tag_count);
    note.synced = false;
    note.alive = true;
    store_add_note(st, &note);
    history_push(hist, KIND_CREATE, &note);
    st->rev += 1;
    out_add(out, "OK NOTE %s %s %d", note.id, note.nb_id, notebook->note_count);
}

void cmd_edit(Store *st, History *hist, char **args, int argc, Out *out) {
    if (argc != 4) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    int body_len = 0;
    int score = 0;
    int tag_count = 0;
    char tags[MAX_TAGS][MAX_ID_LEN + 1];
    if (!is_ident(args[0], MAX_ID_LEN)) {
        out_add(out, "ERR ARG");
        return;
    }
    if (!parse_int(args[1], 0, 100000, &body_len)
            || !parse_int(args[2], 0, 1000, &score)
            || !parse_tags(args[3], tags, &tag_count)) {
        out_add(out, "ERR ARG");
        return;
    }
    Note *note = store_get_note(st, args[0]);
    if (note == NULL) {
        out_add(out, "ERR NOENT");
        return;
    }
    if (history_is_full(hist)) {
        out_add(out, "ERR CAP");
        return;
    }
    Note before = *note;
    note->body_len = body_len;
    note->score = score;
    note->synced = false;
    set_tags(note, tags, tag_count);
    history_push(hist, KIND_EDIT, &before);
    st->rev += 1;
    out_add(out, "OK EDIT %s %d %d %d", args[0], body_len, score, tag_count);
}

void cmd_del(Store *st, History *hist, char **args, int argc, Out *out) {
    if (argc != 1) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    if (!is_ident(args[0], MAX_ID_LEN)) {
        out_add(out, "ERR ARG");
        return;
    }
    Note *note = store_get_note(st, args[0]);
    if (note == NULL) {
        out_add(out, "ERR NOENT");
        return;
    }
    if (history_is_full(hist)) {
        out_add(out, "ERR CAP");
        return;
    }
    Note before = *note;
    Notebook *notebook = store_get_notebook(st, note->nb_id);
    store_remove_note(st, args[0]);
    history_push(hist, KIND_DELETE, &before);
    st->rev += 1;
    int remaining = notebook == NULL ? 0 : notebook->note_count;
    out_add(out, "OK DEL %s %d", args[0], remaining);
}

void cmd_undo(Store *st, History *hist, char **args, int argc, Out *out) {
    if (argc != 1) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    int count = 0;
    if (!parse_int(args[0], 1, 1000, &count)) {
        out_add(out, "ERR ARG");
        return;
    }
    if (count > history_depth(hist)) {
        out_add(out, "ERR UNDO");
        return;
    }
    history_undo(hist, st, count);
    out_add(out, "OK UNDO %d %d", count, st->rev);
}

void cmd_sync(Store *st, char **args, int argc, Out *out) {
    if (argc != 0) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    Note *live[MAX_NOTES];
    int count = store_alive_notes(st, live, MAX_NOTES);
    int dirty = 0;
    for (int i = 0; i < count; i++) {
        if (!live[i]->synced) {
            dirty += 1;
            live[i]->synced = true;
        }
    }
    st->rev += 1;
    out_add(out, "SYNC rev=%d dirty=%d bytes=%d notes=%d", st->rev, dirty,
            store_total_bytes(st), count);
}
