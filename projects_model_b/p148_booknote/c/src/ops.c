#include "common.h"

static const char *REGISTER_KEYS[] = {"id", "title", "author", "pages", "topic"};
static const char *NOTE_KEYS[] = {"id", "book", "chapter", "text", "kind", "weight"};
static const char *BOOK_KEYS[] = {"id", "title", "author", "topic", "pages"};
static const char *NOTE_FIELDS[] = {"text", "chapter", "kind", "weight"};
static const char *BOOK_FIELDS[] = {"title", "author", "topic", "pages"};
static const char *NOTE_UPDATE_KEYS[] = {"id", "text", "chapter", "kind", "weight"};
static const char *REMOVE_KEYS[] = {"id"};
static const char *ROLLBACK_KEYS[] = {"steps"};

static bool has_field(const ParsedLine *line, const char *const *fields, int count) {
    for (int i = 0; i < count; i++) {
        if (lex_has(line, fields[i])) return true;
    }
    return false;
}

static StatusCode reserve(Ops *ops) {
    if (jrn_full(ops->journal)) return ST_RANGE;
    return ST_OK;
}

StatusCode ops_register(Ops *ops, const ParsedLine *line, Lines *out) {
    StatusCode status = lex_reject(line, REGISTER_KEYS, 5);
    if (status != ST_OK) return status;
    Book book;
    status = dom_book(line, &book);
    if (status != ST_OK) return status;
    if (reg_find_book(ops->registry, book.id) != NULL) return ST_EXISTS;
    if (ops->registry->book_count >= MAX_BOOKS) return ST_RANGE;
    status = reserve(ops);
    if (status != ST_OK) return status;
    jrn_record(ops->journal, "book_add", &book, NULL);
    reg_add_book(ops->registry, &book);
    char text[OUT_LINE_CAP];
    snprintf(text, sizeof(text), "OK REGISTER id=%s pages=%" PRId64, book.id, book.pages);
    out_add(out, text);
    return ST_OK;
}

StatusCode ops_add_note(Ops *ops, const ParsedLine *line, Lines *out) {
    StatusCode status = lex_reject(line, NOTE_KEYS, 6);
    if (status != ST_OK) return status;
    const char *book_text = NULL;
    status = lex_require(line, "book", &book_text);
    if (status != ST_OK) return status;
    char book_id[ID_CAP];
    status = lex_id(book_text, 'B', book_id);
    if (status != ST_OK) return status;
    Book *book = reg_find_book(ops->registry, book_id);
    if (book == NULL) return ST_NO_BOOK;
    Note note;
    status = dom_note(line, book, &note);
    if (status != ST_OK) return status;
    if (reg_find_note(ops->registry, note.id) != NULL) return ST_EXISTS;
    if (ops->registry->note_count >= MAX_NOTES) return ST_RANGE;
    status = reserve(ops);
    if (status != ST_OK) return status;
    jrn_record(ops->journal, "note_add", NULL, &note);
    reg_add_note(ops->registry, &note);
    char text[OUT_LINE_CAP];
    snprintf(text, sizeof(text), "OK NOTE id=%s book=%s chapter=%" PRId64 " chars=%" PRId64 " weight=%" PRId64,
             note.id, note.book, note.chapter, dom_chars(&note), note.weight);
    out_add(out, text);
    return ST_OK;
}

static StatusCode update_book(Ops *ops, const char *id, const ParsedLine *line, Lines *out) {
    StatusCode status = lex_reject(line, BOOK_KEYS, 5);
    if (status != ST_OK) return status;
    if (has_field(line, NOTE_FIELDS, 4)) return ST_ARG;
    if (!has_field(line, BOOK_FIELDS, 4)) return ST_ARG;
    Book *old = reg_find_book(ops->registry, id);
    if (old == NULL) return ST_NOT_FOUND;
    Book next = *old;
    char value[ARG_VALUE_CAP];
    if (lex_has(line, "title")) {
        status = lex_word(line, "title", NULL, WORD_CAP - 1, value);
        if (status != ST_OK) return status;
        snprintf(next.title, WORD_CAP, "%s", value);
    }
    if (lex_has(line, "author")) {
        status = lex_word(line, "author", NULL, WORD_CAP - 1, value);
        if (status != ST_OK) return status;
        snprintf(next.author, WORD_CAP, "%s", value);
    }
    if (lex_has(line, "topic")) {
        status = lex_word(line, "topic", NULL, TOPIC_CAP - 1, value);
        if (status != ST_OK) return status;
        snprintf(next.topic, TOPIC_CAP, "%s", value);
    }
    if (lex_has(line, "pages")) {
        const char *pages_text = NULL;
        status = lex_require(line, "pages", &pages_text);
        if (status != ST_OK) return status;
        int64_t pages = 0;
        status = lex_int(pages_text, &pages);
        if (status != ST_OK) return status;
        status = lex_within(pages, 1, 5000);
        if (status != ST_OK) return status;
        next.pages = pages;
    }
    if (next.pages < reg_max_chapter(ops->registry, id)) return ST_RANGE;
    status = reserve(ops);
    if (status != ST_OK) return status;
    jrn_record(ops->journal, "book_update", old, NULL);
    reg_replace_book(ops->registry, &next);
    char text[OUT_LINE_CAP];
    snprintf(text, sizeof(text), "OK UPDATE id=%s kind=book", id);
    out_add(out, text);
    return ST_OK;
}

static StatusCode update_note(Ops *ops, const char *id, const ParsedLine *line, Lines *out) {
    StatusCode status = lex_reject(line, NOTE_UPDATE_KEYS, 5);
    if (status != ST_OK) return status;
    if (has_field(line, BOOK_FIELDS, 4)) return ST_ARG;
    if (!has_field(line, NOTE_UPDATE_KEYS + 1, 4)) return ST_ARG;
    Note *old = reg_find_note(ops->registry, id);
    if (old == NULL) return ST_NOT_FOUND;
    Book *book = reg_find_book(ops->registry, old->book);
    if (book == NULL) return ST_NO_BOOK;
    Note next = *old;
    char value[ARG_VALUE_CAP];
    if (lex_has(line, "text")) {
        status = lex_word(line, "text", NULL, TEXT_CAP - 1, value);
        if (status != ST_OK) return status;
        snprintf(next.text, TEXT_CAP, "%s", value);
    }
    if (lex_has(line, "chapter")) {
        const char *chapter_text = NULL;
        status = lex_require(line, "chapter", &chapter_text);
        if (status != ST_OK) return status;
        int64_t chapter = 0;
        status = lex_int(chapter_text, &chapter);
        if (status != ST_OK) return status;
        status = lex_within(chapter, 1, book->pages);
        if (status != ST_OK) return status;
        next.chapter = chapter;
    }
    if (lex_has(line, "kind")) {
        status = lex_word(line, "kind", NULL, 9, value);
        if (status != ST_OK) return status;
        for (int i = 0; value[i] != '\0'; i++) value[i] = (char)tolower((unsigned char)value[i]);
        if (strcmp(value, "note") != 0 && strcmp(value, "highlight") != 0) return ST_ARG;
        snprintf(next.kind, sizeof(next.kind), "%s", value);
    }
    if (lex_has(line, "weight")) {
        const char *weight_text = NULL;
        status = lex_require(line, "weight", &weight_text);
        if (status != ST_OK) return status;
        int64_t weight = 0;
        status = lex_int(weight_text, &weight);
        if (status != ST_OK) return status;
        status = lex_within(weight, 1, 5);
        if (status != ST_OK) return status;
        next.weight = weight;
    }
    status = reserve(ops);
    if (status != ST_OK) return status;
    jrn_record(ops->journal, "note_update", NULL, old);
    reg_replace_note(ops->registry, &next);
    char text[OUT_LINE_CAP];
    snprintf(text, sizeof(text), "OK UPDATE id=%s kind=note", id);
    out_add(out, text);
    return ST_OK;
}

StatusCode ops_update(Ops *ops, const ParsedLine *line, Lines *out) {
    const char *raw_id = NULL;
    StatusCode status = lex_require(line, "id", &raw_id);
    if (status != ST_OK) return status;
    char id[ID_CAP];
    if (raw_id[0] == 'B') {
        status = lex_id(raw_id, 'B', id);
        if (status != ST_OK) return status;
        return update_book(ops, id, line, out);
    }
    if (raw_id[0] == 'N') {
        status = lex_id(raw_id, 'N', id);
        if (status != ST_OK) return status;
        return update_note(ops, id, line, out);
    }
    return ST_ARG;
}

static StatusCode remove_book(Ops *ops, const char *id, Lines *out) {
    Book *book = reg_find_book(ops->registry, id);
    if (book == NULL) return ST_NOT_FOUND;
    if (reg_count_notes_for(ops->registry, id) > 0) return ST_HAS_NOTES;
    StatusCode status = reserve(ops);
    if (status != ST_OK) return status;
    jrn_record(ops->journal, "book_remove", book, NULL);
    reg_drop_book(ops->registry, id);
    char text[OUT_LINE_CAP];
    snprintf(text, sizeof(text), "OK REMOVE id=%s kind=book", id);
    out_add(out, text);
    return ST_OK;
}

static StatusCode remove_note(Ops *ops, const char *id, Lines *out) {
    Note *note = reg_find_note(ops->registry, id);
    if (note == NULL) return ST_NOT_FOUND;
    StatusCode status = reserve(ops);
    if (status != ST_OK) return status;
    jrn_record(ops->journal, "note_remove", NULL, note);
    reg_drop_note(ops->registry, id);
    char text[OUT_LINE_CAP];
    snprintf(text, sizeof(text), "OK REMOVE id=%s kind=note", id);
    out_add(out, text);
    return ST_OK;
}

StatusCode ops_remove(Ops *ops, const ParsedLine *line, Lines *out) {
    StatusCode status = lex_reject(line, REMOVE_KEYS, 1);
    if (status != ST_OK) return status;
    const char *raw_id = NULL;
    status = lex_require(line, "id", &raw_id);
    if (status != ST_OK) return status;
    char id[ID_CAP];
    if (raw_id[0] == 'B') {
        status = lex_id(raw_id, 'B', id);
        if (status != ST_OK) return status;
        return remove_book(ops, id, out);
    }
    if (raw_id[0] == 'N') {
        status = lex_id(raw_id, 'N', id);
        if (status != ST_OK) return status;
        return remove_note(ops, id, out);
    }
    return ST_ARG;
}

StatusCode ops_rollback(Ops *ops, const ParsedLine *line, Lines *out) {
    StatusCode status = lex_reject(line, ROLLBACK_KEYS, 1);
    if (status != ST_OK) return status;
    const char *steps_text = lex_get(line, "steps");
    if (steps_text == NULL) steps_text = "1";
    int64_t steps = 0;
    status = lex_int(steps_text, &steps);
    if (status != ST_OK) return status;
    status = lex_within(steps, 1, 100);
    if (status != ST_OK) return status;
    if (ops->journal->depth == 0) return ST_EMPTY_JOURNAL;
    if (steps > ops->journal->depth) return ST_RANGE;
    jrn_replay(ops->journal, ops->registry, steps);
    char text[OUT_LINE_CAP];
    snprintf(text, sizeof(text), "OK ROLLBACK steps=%" PRId64 " depth=%d books=%d notes=%d",
             steps, ops->journal->depth, ops->registry->book_count, ops->registry->note_count);
    out_add(out, text);
    return ST_OK;
}
