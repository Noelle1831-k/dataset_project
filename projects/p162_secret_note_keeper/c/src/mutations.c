#include "app.h"

int op_book(Vault *vault, char toks[][MAX_TOK], int n) {
    if (n != 3) {
        printf("ERR ARG\n");
        return 0;
    }
    if (!valid_id(toks[1]) || !valid_text(toks[2])) {
        printf("ERR ARG\n");
        return 0;
    }
    if (find_book(vault, toks[1]) >= 0) {
        printf("ERR DUP_BOOK\n");
        return 0;
    }
    if (add_book(vault, toks[1], toks[2]) < 0) {
        printf("ERR ARG\n");
        return 0;
    }
    record_undo(vault, KIND_BOOK, "", toks[1], 0, 0, "");
    printf("OK BOOK %s %d\n", toks[1], vault->book_count);
    return 0;
}

int op_add(Vault *vault, char toks[][MAX_TOK], int n) {
    int prio = 0;
    if (n != 5) {
        printf("ERR ARG\n");
        return 0;
    }
    if (!valid_id(toks[1]) || !valid_id(toks[2])) {
        printf("ERR ARG\n");
        return 0;
    }
    if (!parse_prio(toks[3], &prio)) {
        printf("ERR RANGE\n");
        return 0;
    }
    if (!valid_text(toks[4])) {
        printf("ERR ARG\n");
        return 0;
    }
    if (find_book(vault, toks[2]) < 0) {
        printf("ERR NO_BOOK\n");
        return 0;
    }
    if (find_note(vault, toks[1]) >= 0) {
        printf("ERR DUP_NOTE\n");
        return 0;
    }
    int index = add_note(vault, toks[1], toks[2], prio, toks[4]);
    if (index < 0) {
        printf("ERR ARG\n");
        return 0;
    }
    record_undo(vault, KIND_ADD, toks[1], toks[2], 0, 0, "");
    printf("OK ADD %s %s %d\n", toks[1], toks[2], note_score(vault, &vault->notes[index]));
    return 0;
}

int op_edit(Vault *vault, char toks[][MAX_TOK], int n) {
    int prio = 0;
    if (n != 4) {
        printf("ERR ARG\n");
        return 0;
    }
    if (!valid_id(toks[1])) {
        printf("ERR ARG\n");
        return 0;
    }
    if (!parse_prio(toks[2], &prio)) {
        printf("ERR RANGE\n");
        return 0;
    }
    if (!valid_text(toks[3])) {
        printf("ERR ARG\n");
        return 0;
    }
    int index = find_note(vault, toks[1]);
    if (index < 0 || vault->notes[index].deleted) {
        printf("ERR NO_NOTE\n");
        return 0;
    }
    Note *note = &vault->notes[index];
    record_undo(vault, KIND_EDIT, toks[1], note->book, note->prio, note->rev, note->body);
    note->prio = prio;
    note->rev += 1;
    scramble(note->body, MAX_BODY, toks[3], note->book, toks[1]);
    printf("OK EDIT %s %d %d\n", toks[1], note->rev, note_score(vault, note));
    return 0;
}

int op_del(Vault *vault, char toks[][MAX_TOK], int n) {
    if (n != 2) {
        printf("ERR ARG\n");
        return 0;
    }
    if (!valid_id(toks[1])) {
        printf("ERR ARG\n");
        return 0;
    }
    int index = find_note(vault, toks[1]);
    if (index < 0 || vault->notes[index].deleted) {
        printf("ERR NO_NOTE\n");
        return 0;
    }
    record_undo(vault, KIND_DEL, toks[1], vault->notes[index].book, 0, 0, "");
    vault->notes[index].deleted = 1;
    printf("OK DEL %s %d\n", toks[1], active_count(vault));
    return 0;
}
