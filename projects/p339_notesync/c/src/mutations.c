#include "app.h"

void cmd_create(State *st, History *hist, char **argv, int argc) {
    if (argc != 4) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_ident(argv[0], ID_LEN)) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_token(argv[1], TITLE_LEN) || !valid_token(argv[2], BODY_LEN)) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_ident(argv[3], TAG_LEN)) {
        printf("ERR ARG\n");
        return;
    }
    if (note_find(st, argv[0]) != NULL) {
        printf("ERR EXISTS\n");
        return;
    }
    if (st->note_count >= MAX_NOTES) {
        printf("ERR CAP\n");
        return;
    }
    history_push(hist, st);
    int stamp = state_next_seq(st);
    Note *note = note_alloc(st);
    note_init(note, argv[0], argv[1], argv[2], argv[3], stamp);
    st->c_create += 1;
    printf("OK CREATE %s 1\n", argv[0]);
}

void cmd_edit(State *st, History *hist, char **argv, int argc) {
    if (argc != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_ident(argv[0], ID_LEN) || !valid_token(argv[1], BODY_LEN)) {
        printf("ERR ARG\n");
        return;
    }
    Note *note = note_find(st, argv[0]);
    if (note == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    history_push(hist, st);
    snprintf(note->body, sizeof(note->body), "%s", argv[1]);
    note_record(note, argv[1]);
    note->rev += 1;
    note->mod_seq = state_next_seq(st);
    st->c_edit += 1;
    printf("OK EDIT %s %d\n", note->id, note->rev);
}

void cmd_tag(State *st, History *hist, char **argv, int argc) {
    if (argc != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_ident(argv[0], ID_LEN) || !valid_ident(argv[1], TAG_LEN)) {
        printf("ERR ARG\n");
        return;
    }
    Note *note = note_find(st, argv[0]);
    if (note == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    history_push(hist, st);
    snprintf(note->tag, sizeof(note->tag), "%s", argv[1]);
    note->rev += 1;
    note->mod_seq = state_next_seq(st);
    st->c_tag += 1;
    printf("OK TAG %s %d\n", note->id, note->rev);
}

void cmd_del(State *st, History *hist, char **argv, int argc) {
    if (argc != 1) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_ident(argv[0], ID_LEN)) {
        printf("ERR ARG\n");
        return;
    }
    if (note_find(st, argv[0]) == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    history_push(hist, st);
    note_remove(st, argv[0]);
    st->c_del += 1;
    printf("OK DEL %s\n", argv[0]);
}

void cmd_sync(State *st, char **argv, int argc) {
    if (argc != 1) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_ident(argv[0], ID_LEN)) {
        printf("ERR ARG\n");
        return;
    }
    int index = -1;
    int i = 0;
    while (i < st->device_count) {
        if (st->devices[i].used && strcmp(st->devices[i].name, argv[0]) == 0) {
            index = i;
            break;
        }
        i += 1;
    }
    if (index < 0) {
        if (st->device_count >= MAX_DEVICES) {
            printf("ERR CAP\n");
            return;
        }
        index = st->device_count;
        st->device_count += 1;
        st->devices[index].used = 1;
        snprintf(st->devices[index].name, sizeof(st->devices[index].name), "%s", argv[0]);
        st->devices[index].cursor = 0;
    }
    int cursor = st->devices[index].cursor;
    Note *pending[MAX_NOTES];
    int count = collect_pending(st, cursor, pending);
    int changes = 0;
    for (i = 0; i < count; i += 1) {
        Note *note = pending[i];
        if (note->mod_seq <= cursor) {
            continue;
        }
        printf("SYNC %s %d\n", note->id, note->rev);
        changes += 1;
        cursor = note->mod_seq;
    }
    st->devices[index].cursor = st->seq;
    st->c_sync += 1;
    st->c_synced += changes;
    printf("SYNC END %d\n", changes);
}
