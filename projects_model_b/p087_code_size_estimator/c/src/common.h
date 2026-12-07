#ifndef CODE_SIZE_COMMON_H
#define CODE_SIZE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define FIELD_LIMIT 1000000
#define MODULE_CAPACITY 512
#define JOURNAL_CAPACITY 4096
#define ID_CAPACITY 17
#define LANG_CAPACITY 8
#define LEX_MAX_TOKENS 12
#define LEX_TOKEN_CAPACITY 64

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_EXISTS,
    ST_FULL,
    ST_SYNTAX,
    ST_RANGE,
    ST_COMMAND
} StatusCode;

typedef enum {
    SIZE_EMPTY = 0,
    SIZE_SMALL,
    SIZE_MEDIUM,
    SIZE_LARGE
} SizeClass;

typedef struct {
    char id[ID_CAPACITY];
    char lang[LANG_CAPACITY];
    int64_t loc;
    int64_t comments;
    int64_t blanks;
    int64_t deps;
} Module;

typedef struct {
    bool present;
    Module value;
} Snapshot;

typedef struct {
    Module items[MODULE_CAPACITY];
    size_t count;
    size_t mutations;
} Registry;

typedef struct {
    char id[ID_CAPACITY];
    Snapshot before;
} JournalEntry;

typedef struct {
    JournalEntry entries[JOURNAL_CAPACITY];
    size_t start;
    size_t count;
} Journal;

typedef struct {
    int count;
    char tokens[LEX_MAX_TOKENS][LEX_TOKEN_CAPACITY];
} LexLine;

typedef enum {
    SORT_LOC = 0,
    SORT_TOTAL,
    SORT_DENSITY,
    SORT_DEPS,
    SORT_ID
} SortKey;

typedef struct {
    char lang[LANG_CAPACITY];
    int64_t min_loc;
    int64_t max_loc;
    int64_t limit;
    SortKey sort;
    bool descending;
} Query;

bool lex_split(const char *line, LexLine *out);
bool lex_pair(const char *token, char *key, size_t key_cap,
              char *value, size_t value_cap);
bool lex_int(const char *raw, int64_t *value);
bool lex_bounded(const char *raw, int64_t low, int64_t high, int64_t *value);
bool lex_valid_id(const char *raw);
bool lex_valid_key(const char *raw);

int64_t dom_total(const Module *module);
int64_t dom_density(const Module *module);
SizeClass dom_size(int64_t loc);
const char *dom_size_name(SizeClass status);
bool dom_lang(const char *raw, char *out, size_t out_cap);
bool dom_make_module(const char *id, const char *lang, int64_t loc,
                     int64_t comments, int64_t blanks, int64_t deps,
                     Module *module);

void reg_init(Registry *reg);
size_t reg_count(const Registry *reg);
bool reg_has(const Registry *reg, const char *id);
Module *reg_get(Registry *reg, const char *id);
const Module *reg_at(const Registry *reg, size_t index);
bool reg_add(Registry *reg, const Module *module);
void reg_put(Registry *reg, const Module *module);
bool reg_remove(Registry *reg, const char *id);
Snapshot reg_snapshot(const Registry *reg, const char *id);
void reg_restore(Registry *reg, const char *id, const Snapshot *before);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const char *id, const Snapshot *before);
size_t jrn_depth(const Journal *journal);
size_t jrn_rollback(Registry *reg, Journal *journal, size_t steps);
void jrn_clear(Journal *journal);

StatusCode ops_register(Registry *reg, Journal *journal,
                        const Module *module, Module *stored);
StatusCode ops_update(Registry *reg, Journal *journal, const char *id,
                      const char *field, int64_t value, Module *updated);
StatusCode ops_remove(Registry *reg, Journal *journal, const char *id,
                      size_t *remaining);
StatusCode ops_rollback(Registry *reg, Journal *journal, size_t steps,
                        size_t *applied, size_t *remaining);

bool srch_parse_sort(const char *raw, SortKey *key);
bool srch_parse_desc(const char *raw, bool *descending);
size_t srch_select(const Registry *reg, const Query *query,
                   Module *shown, size_t capacity, size_t *shown_count);

void met_print_row(const Module *module);
void met_print_report(const Registry *reg);

const char *ops_code_name(StatusCode status);

#endif
