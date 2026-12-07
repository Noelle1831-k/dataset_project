#include "app.h"

void copy_str(char *dst, size_t cap, const char *src) {
    size_t len = strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
}

void vault_init(Vault *vault) {
    vault->book_count = 0;
    vault->note_count = 0;
    vault->undo_count = 0;
    vault->book_seq = 0;
    vault->note_seq = 0;
}

int note_key(const char *bid, const char *nid) {
    int total = 0;
    for (size_t i = 0; bid[i] != '\0'; i += 1) {
        total += (int)bid[i] * 3;
    }
    for (size_t i = 0; nid[i] != '\0'; i += 1) {
        total += (int)nid[i] * 5;
    }
    return total % PRINT_SPAN;
}

void scramble(char *dst, size_t cap, const char *plain, const char *bid, const char *nid) {
    int base = note_key(bid, nid);
    size_t len = strlen(plain);
    size_t limit = cap - 1;
    if (len > limit) {
        len = limit;
    }
    for (size_t i = 0; i < len; i += 1) {
        int delta = (base + (int)i * 7) % PRINT_SPAN;
        int code = ((int)plain[i] - PRINT_BASE + delta) % PRINT_SPAN + PRINT_BASE;
        dst[i] = (char)code;
    }
    dst[len] = '\0';
}

void unscramble(char *dst, size_t cap, const char *cipher, const char *bid, const char *nid) {
    int base = note_key(bid, nid);
    size_t len = strlen(cipher);
    size_t limit = cap - 1;
    if (len > limit) {
        len = limit;
    }
    for (size_t i = 0; i < len; i += 1) {
        int delta = (base + (int)i * 7) % PRINT_SPAN;
        int code = ((int)cipher[i] - PRINT_BASE - delta) % PRINT_SPAN;
        if (code < 0) {
            code += PRINT_SPAN;
        }
        dst[i] = (char)(code + PRINT_BASE);
    }
    dst[len] = '\0';
}

int find_book(Vault *vault, const char *bid) {
    for (int i = 0; i < vault->book_count; i += 1) {
        if (strcmp(vault->books[i].id, bid) == 0) {
            return i;
        }
    }
    return -1;
}

int find_note(Vault *vault, const char *nid) {
    for (int i = 0; i < vault->note_count; i += 1) {
        if (strcmp(vault->notes[i].id, nid) == 0) {
            return i;
        }
    }
    return -1;
}

int add_book(Vault *vault, const char *bid, const char *name) {
    if (vault->book_count >= MAX_BOOKS) {
        return -1;
    }
    Book *book = &vault->books[vault->book_count];
    copy_str(book->id, MAX_ID, bid);
    copy_str(book->name, MAX_BODY, name);
    vault->book_seq += 1;
    book->seq = vault->book_seq;
    vault->book_count += 1;
    return vault->book_count - 1;
}

int add_note(Vault *vault, const char *nid, const char *bid, int prio, const char *plain) {
    if (vault->note_count >= MAX_NOTES) {
        return -1;
    }
    Note *note = &vault->notes[vault->note_count];
    copy_str(note->id, MAX_ID, nid);
    copy_str(note->book, MAX_ID, bid);
    note->prio = prio;
    note->rev = 0;
    note->deleted = 0;
    vault->note_seq += 1;
    note->seq = vault->note_seq;
    scramble(note->body, MAX_BODY, plain, bid, nid);
    vault->note_count += 1;
    return vault->note_count - 1;
}

int drop_book(Vault *vault, const char *bid) {
    int removed = 0;
    int kept = 0;
    for (int i = 0; i < vault->note_count; i += 1) {
        if (strcmp(vault->notes[i].book, bid) == 0) {
            removed += 1;
            continue;
        }
        if (kept != i) {
            vault->notes[kept] = vault->notes[i];
        }
        kept += 1;
    }
    vault->note_count = kept;
    int index = find_book(vault, bid);
    if (index >= 0) {
        for (int i = index; i + 1 < vault->book_count; i += 1) {
            vault->books[i] = vault->books[i + 1];
        }
        vault->book_count -= 1;
    }
    return removed;
}

int note_size(const Note *note) {
    return (int)strlen(note->body);
}

int active_count(Vault *vault) {
    int total = 0;
    for (int i = 0; i < vault->note_count; i += 1) {
        if (!vault->notes[i].deleted) {
            total += 1;
        }
    }
    return total;
}

int book_active_count(Vault *vault, const char *bid) {
    int total = 0;
    for (int i = 0; i < vault->note_count; i += 1) {
        if (!vault->notes[i].deleted && strcmp(vault->notes[i].book, bid) == 0) {
            total += 1;
        }
    }
    return total;
}

int seq_of_book(Vault *vault, const char *bid) {
    int index = find_book(vault, bid);
    if (index < 0) {
        return 0;
    }
    return vault->books[index].seq;
}
