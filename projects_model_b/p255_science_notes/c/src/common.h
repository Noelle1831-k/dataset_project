#ifndef SCIENCE_NOTES_COMMON_H
#define SCIENCE_NOTES_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_BOOKS 64
#define MAX_NOTES 512
#define MAX_TAGS 4
#define TAG_SIZE 13
#define ID_SIZE 17
#define LABEL_SIZE 25
#define MAX_WORDS 250000
#define MAX_ARGS 16
#define ARG_KEY_SIZE 24
#define ARG_VALUE_SIZE 64
#define JOURNAL_DEPTH 64

typedef enum { ST_OK = 0, ST_SYNTAX, ST_BAD_ARG, ST_RANGE,
               ST_NOT_FOUND, ST_DUPLICATE, ST_INTERNAL } StatusCode;

typedef struct { char key[ARG_KEY_SIZE]; char value[ARG_VALUE_SIZE]; } Arg;
typedef struct { char command[ARG_KEY_SIZE]; Arg args[MAX_ARGS]; int argc; int stop; } Parsed;

StatusCode lex_tokenize(const char *line, Parsed *parsed);
StatusCode lex_allow(const Parsed *parsed, const char *const *keys, int count);
const char *lex_get(const Parsed *parsed, const char *key);
int lex_has(const Parsed *parsed, const char *key);
StatusCode lex_require(const Parsed *parsed, const char *key, const char **value);
StatusCode lex_int(const Parsed *parsed, const char *key, const int64_t *fallback,
                   int64_t low, int64_t high, int64_t *value);
StatusCode lex_enum(const Parsed *parsed, const char *key, const char *const *allowed,
                    int count, const char *fallback, const char **value);
StatusCode lex_token(const Parsed *parsed, const char *key, const char *fallback,
                     const char **value);
const char *lex_code(StatusCode status);

typedef struct { char book[ID_SIZE]; char subject[LABEL_SIZE]; char title[LABEL_SIZE]; } Book;
typedef struct {
    char nid[ID_SIZE]; char book[ID_SIZE]; char kind[10];
    int64_t words; char tags[MAX_TAGS][TAG_SIZE]; int tag_count;
    int bookmark; int highlight;
} Note;
typedef struct { Book books[MAX_BOOKS]; int book_count; Note notes[MAX_NOTES]; int note_count; } Registry;

bool dom_is_word(const char *value, size_t limit);
StatusCode dom_make_book(const char *book, const char *subject, const char *title, Book *out);
StatusCode dom_make_note(const char *nid, const char *book, const char *kind, int64_t words,
                         const char tags[MAX_TAGS][TAG_SIZE], int tag_count,
                         int bookmark, int highlight, Note *out);
StatusCode dom_parse_tags(const char *raw, char tags[MAX_TAGS][TAG_SIZE], int *count);
int64_t dom_score(const Note *note);
void dom_format_tags(const Note *note, char *out, size_t size);
extern const char *const DOM_KINDS[3];
extern const char *const DOM_SORTS[4];

Book *reg_find_book(Registry *reg, const char *book);
Note *reg_find_note(Registry *reg, const char *nid);
StatusCode reg_add_book(Registry *reg, const Book *book);
StatusCode reg_add_note(Registry *reg, const Note *note);
StatusCode reg_remove_note(Registry *reg, const char *nid);

typedef struct { Registry states[JOURNAL_DEPTH]; int start; int length; } Journal;
int jrn_depth(const Journal *journal);
void jrn_record(Journal *journal, const Registry *reg);
int jrn_rollback(Journal *journal, Registry *reg, int steps);

typedef struct { Registry reg; Journal journal; int64_t rev; } Engine;
StatusCode ops_create(Engine *engine, const Parsed *args);
StatusCode ops_note(Engine *engine, const Parsed *args);
StatusCode ops_update(Engine *engine, const Parsed *args);
StatusCode ops_remove(Engine *engine, const Parsed *args);
StatusCode ops_rollback(Engine *engine, const Parsed *args);

typedef struct { const Note *rows[MAX_NOTES]; int count; } NoteList;
StatusCode srch_selector(const Parsed *parsed, const char *key, const char *fallback,
                         const char **value);
void srch_scan(Registry *reg, const char *book, const char *kind, const char *tag,
               int64_t minimum, int64_t maximum, NoteList *list);
void srch_order(NoteList *list, const char *sort_key);
StatusCode srch_filter(Registry *reg, const Parsed *args);
StatusCode srch_top(Registry *reg, const Parsed *args);
StatusCode met_stats(Registry *reg, const Parsed *args);
void met_print_note(const Note *note);
void met_print_rank(int rank, const Note *note);
#endif
