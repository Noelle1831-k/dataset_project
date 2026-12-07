#ifndef COMPLEXITY_COMMON_H
#define COMPLEXITY_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <errno.h>

#define LEX_MAX_FIELDS 12
#define LEX_KEY_MAX 16
#define LEX_VALUE_MAX 64
#define DOM_ID_MAX 32
#define SRCH_MAX_LINES 100
#define SRCH_LINE_MAX 320

typedef enum {
    ST_OK = 0, ST_SYNTAX, ST_BAD_ARG, ST_RANGE, ST_UNKNOWN,
    ST_DUPLICATE, ST_NOT_FOUND, ST_EMPTY
} StatusCode;

typedef struct {
    char ident[DOM_ID_MAX + 1];
    int64_t cyclomatic;
    int64_t nesting;
    int64_t duplication;
    int64_t loc;
    int revisions;
} Record;

typedef struct {
    char key[LEX_KEY_MAX];
    char value[LEX_VALUE_MAX];
} Field;

typedef struct {
    bool blank;
    bool stop;
    StatusCode status;
    char command[16];
    Field fields[LEX_MAX_FIELDS];
    size_t nfields;
} ParseResult;

typedef struct {
    Record *items;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    char kind[12];
    bool has_before;
    bool has_after;
    Record before;
    Record after;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    size_t count;
    size_t capacity;
    size_t limit;
} JournalLog;

typedef struct {
    int top;
    bool has_risk;
    char risk[12];
    bool has_min;
    int64_t min_score;
    bool has_max;
    int64_t max_score;
} SearchOptions;

typedef struct {
    char lines[SRCH_MAX_LINES][SRCH_LINE_MAX];
    size_t count;
} OpsResult;

typedef struct {
    Registry registry;
    JournalLog journal;
} Engine;

const char *status_code(StatusCode status);
void lex_parse(const char *line, ParseResult *out);
bool lex_identifier(const char *text);
StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *value);
const Field *lex_find(const ParseResult *parsed, const char *key);
bool lex_allowed(const ParseResult *parsed, const char *const *allowed, size_t count);

StatusCode dom_build(const ParseResult *parsed, Record *record);
int64_t dom_score(const Record *record);
const char *dom_risk(const Record *record);
void dom_suggestions(const Record *record, char *out, size_t cap);
StatusCode dom_apply(Record *record, const ParseResult *parsed, int *changed);
bool dom_range(const char *key, int64_t *low, int64_t *high);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_insert(Registry *registry, const Record *record);
bool reg_put(Registry *registry, const Record *record);
Record *reg_find(Registry *registry, const char *ident);
bool reg_discard(Registry *registry, const char *ident);
Record *reg_snapshot(const Registry *registry, size_t *out_count);

void jrn_init(JournalLog *journal);
void jrn_free(JournalLog *journal);
bool jrn_record(JournalLog *journal, const char *kind, const Record *before,
                const Record *after, bool has_before, bool has_after);
StatusCode jrn_rollback(JournalLog *journal, Registry *registry, int steps,
                        int *applied);

bool srch_match(const Record *record, const SearchOptions *options);
Record *srch_select(const Record *records, size_t count,
                    const SearchOptions *options, size_t *out_count);

void met_rank(char *out, size_t cap, int position, const Record *record);
void met_inspection(char *out, size_t cap, const Record *record);
void met_report(char *out, size_t cap, const Record *records, size_t count);

void ops_init(Engine *engine);
void ops_free(Engine *engine);
void ops_execute(Engine *engine, const ParseResult *parsed, OpsResult *result);

#endif
