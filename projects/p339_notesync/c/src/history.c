#include "app.h"

int history_init(History *hist) {
    hist->frames = (Snapshot *)malloc(sizeof(Snapshot) * UNDO_CAP);
    hist->depth = 0;
    if (hist->frames == NULL) {
        return 0;
    }
    return 1;
}

void history_free(History *hist) {
    if (hist->frames != NULL) {
        free(hist->frames);
        hist->frames = NULL;
    }
    hist->depth = 0;
}

void history_push(History *hist, const State *st) {
    int i = 0;
    if (hist->depth == UNDO_CAP) {
        for (i = 1; i < UNDO_CAP; i += 1) {
            hist->frames[i - 1] = hist->frames[i];
        }
        hist->depth -= 1;
    }
    state_snapshot(st, &hist->frames[hist->depth]);
    hist->depth += 1;
}

int history_pop(History *hist, State *st) {
    if (hist->depth == 0) {
        return 0;
    }
    hist->depth -= 1;
    state_restore(st, &hist->frames[hist->depth]);
    return 1;
}

void cmd_hist(State *st, char **argv, int argc) {
    if (argc != 1) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_ident(argv[0], ID_LEN)) {
        printf("ERR ARG\n");
        return;
    }
    Note *note = note_find(st, argv[0]);
    if (note == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    int i = 0;
    while (i < note->vcount) {
        printf("VER %d %s\n", note->versions[i].seq, note->versions[i].body);
        i += 1;
    }
    printf("HIST %s %d\n", note->id, note->vcount);
}

void cmd_restore(State *st, History *hist, char **argv, int argc) {
    if (argc != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_ident(argv[0], ID_LEN)) {
        printf("ERR ARG\n");
        return;
    }
    int seq = 0;
    if (!parse_uint(argv[1], 1000000, &seq)) {
        printf("ERR ARG\n");
        return;
    }
    Note *note = note_find(st, argv[0]);
    if (note == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    char body[BODY_LEN + 1];
    if (!note_find_version(note, seq, body)) {
        printf("ERR NOVER\n");
        return;
    }
    history_push(hist, st);
    snprintf(note->body, sizeof(note->body), "%s", body);
    note_record(note, body);
    note->rev += 1;
    note->mod_seq = state_next_seq(st);
    st->c_restore += 1;
    printf("OK RESTORE %s %d\n", note->id, note->rev);
}

void cmd_undo(State *st, History *hist, char **argv, int argc) {
    (void)argv;
    if (argc != 0) {
        printf("ERR ARG\n");
        return;
    }
    if (!history_pop(hist, st)) {
        printf("ERR NOUNDO\n");
        return;
    }
    printf("OK UNDO %d\n", st->note_count);
}
