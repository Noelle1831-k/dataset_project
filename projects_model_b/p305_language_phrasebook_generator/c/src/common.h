#ifndef PHRASEBOOK_COMMON_H
#define PHRASEBOOK_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_BOOKS 128
#define MAX_PHRASES 16
#define MAX_JOURNAL 256
#define MAX_FIELDS 8
#define OUT_LINE_MAX 160
#define MAX_LINES 64

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    int pid;
    char text[16];
    char category[12];
    int level;
    int attempts;
    int correct;
} Phrase;

typedef struct {
    char id[16];
    int level;
    char goal[12];
    Phrase phrases[MAX_PHRASES];
    int nphrases;
    int next_pid;
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Registry;

typedef struct {
    char kind[16];
    char id[16];
    bool has_book;
    Book previous;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    char keys[MAX_FIELDS][16];
    char values[MAX_FIELDS][40];
    int count;
} Fields;

typedef struct {
    bool blank;
    char command[16];
    Fields fields;
    char error[8];
} Decoded;

typedef struct {
    int count;
    int64_t mean;
    int64_t median;
    int64_t maximum;
    int64_t minimum;
} Summary;

typedef struct {
    const char *id;
    int64_t score;
    int phrases;
    int level;
} RankedBook;

int lex_parse_int(const char *text, int *value);
bool lex_is_word(const char *text, int limit);
Decoded lex_decode(const char *raw);
const char *lex_get(const Fields *fields, const char *key);
bool lex_has(const Fields *fields, const char *key);
int lex_require(const Fields *fields, const char *const *allowed, int na,
                const char *const *required, int nr);

void dom_make_book(Book *book, const char *id, int level, const char *goal);
void dom_copy_book(Book *dest, const Book *source);
bool dom_is_category(const char *value);
bool dom_is_goal(const char *value);
Phrase *dom_find_phrase(Book *book, int pid);

int reg_count(const Registry *registry);
bool reg_add(Registry *registry, const Book *book);
Book *reg_get(Registry *registry, const char *id);
bool reg_remove(Registry *registry, const char *id);
bool reg_restore(Registry *registry, const Book *book);

int jrn_size(const Journal *journal);
void jrn_record(Journal *journal, const char *kind, const Book *book, const char *id);
int jrn_rollback(Journal *journal, Registry *registry, int count);

int64_t met_mastery(int correct, int attempts);
void met_summarize(const int64_t *scores, int count, Summary *summary);
void met_summary_line(const int64_t *scores, int count, char *line, size_t size);

int srch_leaderboard(const Registry *registry, int top, const char *category,
                     int level, char out[][OUT_LINE_MAX], int max_lines);

int ops_execute(const char *command, const Fields *fields, Registry *registry,
                Journal *journal, char out[][OUT_LINE_MAX], int max_lines);
#endif
