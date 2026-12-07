#include "app.h"

bool note_matches(Vault *vault, const Note *note, const char *bid, const char *token) {
    char plain[MAX_BODY];
    (void)vault;
    if (note->deleted) {
        return false;
    }
    if (bid[0] != '*' && strcmp(note->book, bid) != 0) {
        return false;
    }
    if (token[0] == '-' && token[1] == '\0') {
        return true;
    }
    unscramble(plain, MAX_BODY, note->body, note->book, note->id);
    return contains(plain, token);
}

int collect_hits(Vault *vault, const char *bid, const char *token, Note **hits) {
    int count = 0;
    for (int i = 0; i < vault->note_count; i += 1) {
        if (note_matches(vault, &vault->notes[i], bid, token)) {
            hits[count] = &vault->notes[i];
            count += 1;
        }
    }
    sort_notes(vault, hits, count);
    return count;
}

int op_find(Vault *vault, char toks[][MAX_TOK], int n) {
    Note *hits[MAX_NOTES];
    if (n != 3) {
        printf("ERR ARG\n");
        return 0;
    }
    if (toks[1][0] != '*' && !valid_id(toks[1])) {
        printf("ERR ARG\n");
        return 0;
    }
    if (toks[1][0] != '*' && find_book(vault, toks[1]) < 0) {
        printf("ERR NO_BOOK\n");
        return 0;
    }
    if (!(toks[2][0] == '-' && toks[2][1] == '\0') && !valid_text(toks[2])) {
        printf("ERR ARG\n");
        return 0;
    }
    int count = collect_hits(vault, toks[1], toks[2], hits);
    printf("RESULT %d\n", count);
    for (int i = 0; i < count; i += 1) {
        char row[ROW_CAP];
        format_row(vault, hits[i], row, ROW_CAP);
        printf("%s\n", row);
    }
    return 0;
}
