#ifndef BOOKNOTE_COMMON_H
#define BOOKNOTE_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <math.h>

#define MAX_BOOKS 512
#define MAX_NOTES 2048
#define MAX_JOURNAL 1024
#define CMD_CAP 32
#define ID_CAP 25
#define WORD_CAP 49
#define TOPIC_CAP 33
#define TEXT_CAP 121
#define ARG_CAP 10
#define ARG_KEY_CAP 17
#define ARG_VALUE_CAP 129
#define PARSE_LINE_CAP 1700
#define OUT_CAP 128
#define OUT_LINE_CAP 384
#define JOURNAL_KIND_CAP 16

typedef enum {
    ST_OK = 0, ST_SYNTAX, ST_UNKNOWN_COMMAND, ST_ARG, ST_RANGE,
    ST_EXISTS, ST_NOT_FOUND, ST_NO_BOOK, ST_HAS_NOTES, ST_EMPTY_JOURNAL
} StatusCode;

typedef struct {
    char key[ARG_KEY_CAP];
    char value[ARG_VALUE_CAP];
} ArgPair;

typedef struct {
    StatusCode status;
    bool blank;
    char command[CMD_CAP];
    ArgPair args[ARG_CAP];
    int argc;
} ParsedLine;

typedef struct {
    char id[ID_CAP];
    char title[WORD_CAP];
    char author[WORD_CAP];
    char topic[TOPIC_CAP];
    int64_t pages;
} Book;

typedef struct {
    char id[ID_CAP];
    char book[ID_CAP];
    int64_t chapter;
    char kind[10];
    char text[TEXT_CAP];
    int64_t weight;
} Note;

typedef struct {
    Book books[MAX_BOOKS];
    Note notes[MAX_NOTES];
    int book_count;
    int note_count;
} Registry;

typedef struct {
    char kind[JOURNAL_KIND_CAP];
    Book book;
    Note note;
    bool has_book;
    bool has_note;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int depth;
    int capacity;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} Ops;

typedef struct {
    int64_t notes;
    int64_t chars;
    int64_t highlights;
    int64_t avg_chars;
    int64_t weighted;
    int64_t avg_weight_bp;
    int64_t score;
    int64_t max_chapter;
} BookStats;

typedef struct {
    int64_t score;
    char id[ID_CAP];
    int64_t notes;
    int64_t chars;
} RankRow;

typedef struct {
    char lines[OUT_CAP][OUT_LINE_CAP];
    int count;
} Lines;

const char *lex_status_text(StatusCode status);
StatusCode lex_parse(const char *line, ParsedLine *out);
bool lex_has(const ParsedLine *line, const char *key);
const char *lex_get(const ParsedLine *line, const char *key);
StatusCode lex_require(const ParsedLine *line, const char *key, const char **value);
StatusCode lex_int(const char *text, int64_t *out);
StatusCode lex_id(const char *value, char prefix, char *out);
StatusCode lex_word(const ParsedLine *line, const char *key, const char *fallback,
                    size_t limit, char *out);
StatusCode lex_within(int64_t value, int64_t low, int64_t high);
StatusCode lex_reject(const ParsedLine *line, const char *const *allowed, int count);
void out_add(Lines *lines, const char *text);

StatusCode dom_book(const ParsedLine *line, Book *out);
StatusCode dom_note(const ParsedLine *line, const Book *book, Note *out);
int64_t dom_chars(const Note *note);

void reg_init(Registry *registry);
Book *reg_find_book(Registry *registry, const char *id);
Note *reg_find_note(Registry *registry, const char *id);
int reg_notes_for(const Registry *registry, const char *book_id, const Note **out, int capacity);
int reg_count_notes_for(const Registry *registry, const char *book_id);
void reg_add_book(Registry *registry, const Book *book);
void reg_add_note(Registry *registry, const Note *note);
bool reg_replace_book(Registry *registry, const Book *book);
bool reg_replace_note(Registry *registry, const Note *note);
bool reg_drop_book(Registry *registry, const char *id);
bool reg_drop_note(Registry *registry, const char *id);
int64_t reg_max_chapter(const Registry *registry, const char *book_id);

void jrn_init(Journal *journal);
bool jrn_full(const Journal *journal);
void jrn_record(Journal *journal, const char *kind, const Book *book, const Note *note);
void jrn_replay(Journal *journal, Registry *registry, int64_t steps);

StatusCode ops_register(Ops *ops, const ParsedLine *line, Lines *out);
StatusCode ops_add_note(Ops *ops, const ParsedLine *line, Lines *out);
StatusCode ops_update(Ops *ops, const ParsedLine *line, Lines *out);
StatusCode ops_remove(Ops *ops, const ParsedLine *line, Lines *out);
StatusCode ops_rollback(Ops *ops, const ParsedLine *line, Lines *out);

StatusCode srch_search(const Registry *registry, const ParsedLine *line, Lines *out);

BookStats met_book_stats(const Book *book, const Note *const *notes, int note_count);
int met_rank(const Registry *registry, int64_t limit, RankRow *rows, int capacity);
StatusCode met_report(const Registry *registry, const ParsedLine *line, Lines *out);
#endif
