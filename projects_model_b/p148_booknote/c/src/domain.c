#include "common.h"

StatusCode dom_book(const ParsedLine *line, Book *out) {
    const char *id = NULL;
    const char *pages_text = NULL;
    char title[WORD_CAP];
    char author[WORD_CAP];
    char topic[TOPIC_CAP];
    StatusCode status = lex_require(line, "id", &id);
    if (status != ST_OK) return status;
    status = lex_id(id, 'B', out->id);
    if (status != ST_OK) return status;
    status = lex_word(line, "title", NULL, WORD_CAP - 1, title);
    if (status != ST_OK) return status;
    status = lex_word(line, "author", NULL, WORD_CAP - 1, author);
    if (status != ST_OK) return status;
    status = lex_word(line, "topic", "general", TOPIC_CAP - 1, topic);
    if (status != ST_OK) return status;
    status = lex_require(line, "pages", &pages_text);
    if (status != ST_OK) return status;
    int64_t pages = 0;
    status = lex_int(pages_text, &pages);
    if (status != ST_OK) return status;
    status = lex_within(pages, 1, 5000);
    if (status != ST_OK) return status;
    snprintf(out->title, WORD_CAP, "%s", title);
    snprintf(out->author, WORD_CAP, "%s", author);
    snprintf(out->topic, TOPIC_CAP, "%s", topic);
    out->pages = pages;
    return ST_OK;
}

StatusCode dom_note(const ParsedLine *line, const Book *book, Note *out) {
    const char *id = NULL;
    const char *chapter_text = NULL;
    char text[TEXT_CAP];
    char kind[10];
    char weight_text[ARG_VALUE_CAP];
    StatusCode status = lex_require(line, "id", &id);
    if (status != ST_OK) return status;
    status = lex_id(id, 'N', out->id);
    if (status != ST_OK) return status;
    status = lex_require(line, "chapter", &chapter_text);
    if (status != ST_OK) return status;
    int64_t chapter = 0;
    status = lex_int(chapter_text, &chapter);
    if (status != ST_OK) return status;
    status = lex_within(chapter, 1, book->pages);
    if (status != ST_OK) return status;
    status = lex_word(line, "text", NULL, TEXT_CAP - 1, text);
    if (status != ST_OK) return status;
    status = lex_word(line, "kind", "note", sizeof(kind) - 1, kind);
    if (status != ST_OK) return status;
    for (int i = 0; kind[i] != '\0'; i++) kind[i] = (char)tolower((unsigned char)kind[i]);
    if (strcmp(kind, "note") != 0 && strcmp(kind, "highlight") != 0) return ST_ARG;
    status = lex_word(line, "weight", "3", sizeof(weight_text) - 1, weight_text);
    if (status != ST_OK) return status;
    int64_t weight = 0;
    status = lex_int(weight_text, &weight);
    if (status != ST_OK) return status;
    status = lex_within(weight, 1, 5);
    if (status != ST_OK) return status;
    snprintf(out->book, ID_CAP, "%s", book->id);
    snprintf(out->text, TEXT_CAP, "%s", text);
    snprintf(out->kind, sizeof(out->kind), "%s", kind);
    out->chapter = chapter;
    out->weight = weight;
    return ST_OK;
}

int64_t dom_chars(const Note *note) {
    return (int64_t)strlen(note->text);
}
