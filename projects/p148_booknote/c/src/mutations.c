#include "app.h"

void handle_book(Store *store, char (*args)[MAX_RAW_LEN], int argc) {
    if (argc != 5) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    if (!valid_id(args[0])) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (!valid_token(args[1]) || !valid_token(args[2])) {
        printf("ERR BAD_TOKEN\n");
        return;
    }
    int pages = 0;
    if (!parse_uint(args[3], 1, MAX_PAGES, &pages)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (!valid_token(args[4])) {
        printf("ERR BAD_TOKEN\n");
        return;
    }
    if (book_index(store, args[0]) >= 0) {
        printf("ERR DUP_ID\n");
        return;
    }
    if (store->book_count >= MAX_BOOKS) {
        printf("ERR CAP_FULL\n");
        return;
    }
    Book book;
    build_book(&book, args[0], args[1], args[2], pages, args[4]);
    add_book(store, &book);
    record_book(store, &book);
    printf("OK BOOK %s %d\n", book.bid, pages);
}

void handle_note(Store *store, char (*args)[MAX_RAW_LEN], int argc) {
    if (argc != 6) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    if (!valid_id(args[0]) || !valid_id(args[1])) {
        printf("ERR BAD_ID\n");
        return;
    }
    int chapter = 0;
    if (!parse_uint(args[2], 1, MAX_CHAPTER, &chapter)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (kind_weight(args[3]) < 0) {
        printf("ERR BAD_KIND\n");
        return;
    }
    int words = 0;
    if (!parse_uint(args[4], 0, MAX_WORDS, &words)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (!valid_token(args[5])) {
        printf("ERR BAD_TOKEN\n");
        return;
    }
    if (book_index(store, args[1]) < 0) {
        printf("ERR NO_BOOK\n");
        return;
    }
    if (note_index(store, args[0]) >= 0) {
        printf("ERR DUP_NOTE\n");
        return;
    }
    if (store->note_count >= MAX_NOTES) {
        printf("ERR CAP_FULL\n");
        return;
    }
    Note note;
    build_note(&note, args[0], args[1], chapter, args[3], words, args[5]);
    add_note(store, &note);
    record_note(store, &note);
    printf("OK NOTE %s %d\n", note.nid, note_score(chapter, note.kind, words));
}

void handle_revise(Store *store, char (*args)[MAX_RAW_LEN], int argc) {
    if (argc != 3) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    if (!valid_id(args[0])) {
        printf("ERR BAD_ID\n");
        return;
    }
    int words = 0;
    if (!parse_uint(args[1], 0, MAX_WORDS, &words)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (!valid_token(args[2])) {
        printf("ERR BAD_TOKEN\n");
        return;
    }
    int at = note_index(store, args[0]);
    if (at < 0) {
        printf("ERR NO_NOTE\n");
        return;
    }
    Note *note = &store->notes[at];
    int old_words = note->words;
    char old_tag[MAX_TOKEN_LEN + 1];
    size_t tag_len = strlen(note->tag);
    memcpy(old_tag, note->tag, tag_len + 1);
    size_t copy_len = strlen(args[2]);
    memcpy(note->tag, args[2], copy_len + 1);
    note->words = words;
    record_revise(store, note, old_words, old_tag);
    printf("OK REVISE %s %d\n", note->nid, note_score(note->chapter, note->kind, words));
}

void handle_del(Store *store, char (*args)[MAX_RAW_LEN], int argc) {
    if (argc != 1) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    if (!valid_id(args[0])) {
        printf("ERR BAD_ID\n");
        return;
    }
    int at = note_index(store, args[0]);
    if (at < 0) {
        printf("ERR NO_NOTE\n");
        return;
    }
    Note note = store->notes[at];
    record_del(store, &note);
    drop_note(store, note.nid);
    printf("OK DEL %s\n", note.nid);
}

void handle_undo(Store *store, char (*args)[MAX_RAW_LEN], int argc) {
    if (argc != 1) {
        printf("ERR ARG_COUNT\n");
        return;
    }
    int k = 0;
    if (!parse_uint(args[0], 1, MAX_UNDO, &k)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    int restored = undo(store, k);
    printf("OK UNDO %d %d\n", k, restored);
}
