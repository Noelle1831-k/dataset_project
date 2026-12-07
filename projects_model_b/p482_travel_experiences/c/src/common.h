#ifndef ENGINE_COMMON_H
#define ENGINE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_FIELDS 24
#define MAX_ENTRIES 512
#define MAX_JOURNAL 1024
#define ID_CAP 36
#define NAME_CAP 44
#define THEME_CAP 16
#define REGION_CAP 28
#define STATUS_CAP 8
#define KEY_CAP 25
#define VALUE_CAP 65
#define COMMAND_CAP 17
#define OUT_CAP 8192

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char key[KEY_CAP];
    char value[VALUE_CAP];
} Field;

typedef struct {
    Field items[MAX_FIELDS];
    int count;
} FieldMap;

typedef struct {
    char command[COMMAND_CAP];
    Field fields[MAX_FIELDS];
    int count;
} ParsedLine;

typedef struct {
    char ident[ID_CAP];
    char name[NAME_CAP];
    char theme[THEME_CAP];
    char region[REGION_CAP];
    char status[STATUS_CAP];
    int64_t duration;
    int64_t cost;
    int64_t slots;
    int64_t rating_sum;
    int64_t rating_count;
    int64_t revenue;
    int64_t bookings;
} Experience;

typedef struct {
    bool textual;
    int64_t number;
    char text[STATUS_CAP];
} UpdateValue;

typedef struct {
    Experience items[MAX_ENTRIES];
    int count;
} Registry;

typedef struct {
    int kind;
    char ident[ID_CAP];
    Experience before;
    int64_t guests;
    int64_t total;
    int64_t rating;
} JournalEntry;

typedef struct {
    JournalEntry items[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    Registry reg;
    Journal journal;
    const char *err;
} Engine;

extern const char *const LEX_ID_ALPHABET;
extern const char *const LEX_WORD_ALPHABET;

StatusCode lex_tokenize(const char *line, ParsedLine *out, const char **err);
StatusCode lex_field_map(const ParsedLine *line, FieldMap *out, const char **err);
StatusCode lex_parse_int(const char *text, int64_t *out, const char **err);
StatusCode lex_parse_range(const char *text, int64_t low, int64_t high, int64_t *out, const char **err);
StatusCode lex_parse_word(const char *text, size_t low, size_t high, const char *alphabet,
                          const char *code, char *out, size_t cap, const char **err);
StatusCode lex_parse_choice(const char *text, const char *const *choices, int n,
                            const char *code, char *out, size_t cap, const char **err);

int64_t dom_rating_bp(const Experience *exp);
bool dom_is_active(const Experience *exp);
int64_t dom_apply_booking(Experience *exp, int64_t guests);
int64_t dom_add_review(Experience *exp, int64_t rating);
StatusCode dom_build_experience(const FieldMap *values, Experience *out, const char **err);
StatusCode dom_validate_update(const char *key, const char *raw, UpdateValue *out, const char **err);

void reg_init(Registry *reg);
int reg_count(const Registry *reg);
Experience *reg_find(Registry *reg, const char *ident);
bool reg_has(const Registry *reg, const char *ident);
bool reg_add(Registry *reg, const Experience *exp);
bool reg_remove(Registry *reg, const char *ident);
int reg_collect(Registry *reg, Experience **out, int cap);

void jrn_init(Journal *journal);
void jrn_register(Journal *journal, const char *ident);
void jrn_update(Journal *journal, const Experience *before);
void jrn_remove(Journal *journal, const Experience *before);
void jrn_book(Journal *journal, const char *ident, int64_t guests, int64_t total);
void jrn_review(Journal *journal, const char *ident, int64_t rating);
int jrn_depth(const Journal *journal);
int jrn_undo(Registry *reg, Journal *journal, int count);

void ops_init(Engine *eng);
bool ops_handles(const char *command);
StatusCode ops_execute(Engine *eng, const char *command, const FieldMap *values,
                       char *out, size_t cap);

StatusCode srch_filter(Registry *reg, const FieldMap *values, char *out, size_t cap, const char **err);
StatusCode srch_leaderboard(Registry *reg, const FieldMap *values, char *out, size_t cap, const char **err);

int64_t met_median(const int64_t *costs, int n);
int64_t met_percentile(const int64_t *costs, int n, int percent);
StatusCode met_report(Registry *reg, char *out, size_t cap, const char **err);
void fmt_line(char *out, size_t cap, size_t *used, const char *fmt, ...);

#endif
