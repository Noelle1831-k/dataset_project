#include "app.h"

int note_score(Vault *vault, const Note *note) {
    return note->prio * 1000 + note_size(note) * 2 + note->rev * 11 +
           seq_of_book(vault, note->book) * 5;
}

static bool comes_first(Vault *vault, const Note *left, const Note *right) {
    int a = note_score(vault, left);
    int b = note_score(vault, right);
    if (a != b) {
        return a > b;
    }
    return strcmp(left->id, right->id) < 0;
}

void sort_notes(Vault *vault, Note **items, int count) {
    int i = 1;
    while (i < count) {
        Note *moving = items[i];
        int j = i - 1;
        while (j >= 0 && comes_first(vault, moving, items[j])) {
            items[j + 1] = items[j];
            j -= 1;
        }
        items[j + 1] = moving;
        i += 1;
    }
}

void format_row(Vault *vault, const Note *note, char *dst, size_t cap) {
    char plain[MAX_BODY];
    unscramble(plain, MAX_BODY, note->body, note->book, note->id);
    snprintf(dst, cap, "N %s %s %d %d %d %d %s", note->id, note->book, note->prio, note->rev,
             note_size(note), note_score(vault, note), plain);
}

int op_rank(Vault *vault, char toks[][MAX_TOK], int n) {
    Note *ranked[MAX_NOTES];
    int k = 0;
    if (n != 2) {
        printf("ERR ARG\n");
        return 0;
    }
    if (!parse_rank(toks[1], &k)) {
        printf("ERR RANGE\n");
        return 0;
    }
    int count = 0;
    for (int i = 0; i < vault->note_count; i += 1) {
        if (!vault->notes[i].deleted) {
            ranked[count] = &vault->notes[i];
            count += 1;
        }
    }
    sort_notes(vault, ranked, count);
    int taken = k;
    if (taken > count) {
        taken = count;
    }
    printf("RANKED %d %d\n", k, taken);
    int i = 0;
    while (i < taken) {
        char row[ROW_CAP];
        format_row(vault, ranked[i], row, ROW_CAP);
        printf("%s\n", row);
        i += 1;
    }
    return 0;
}
