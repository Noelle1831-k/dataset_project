#ifndef P460_COMMON_H
#define P460_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TOKEN 300
#define MAX_TOKENS 8
#define MAX_DATASETS 64
#define MAX_COLS 8
#define MAX_ROWS 200
#define MAX_ID 17
#define MAX_NAME 13
#define MAX_CELL 33
#define MAX_FORMAT 5
#define OUTPUT_LEN 512
#define MAX_JOURNAL 1024

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EXISTS,
    ST_TYPE,
    ST_SYNTAX,
    ST_EMPTY,
    ST_LIMIT
} StatusCode;

enum { KIND_INT = 0, KIND_STR = 1, KIND_BOOL = 2 };

typedef struct {
    int count;
    char items[MAX_TOKENS][MAX_TOKEN];
} Tokens;

typedef struct {
    int count;
    char items[MAX_COLS][MAX_TOKEN];
} Parts;

typedef struct {
    int kind;
    char name[MAX_NAME];
} Column;

typedef struct {
    char id[MAX_ID];
    char format[MAX_FORMAT];
    int ncols;
    Column cols[MAX_COLS];
    int nrows;
    char cells[MAX_ROWS][MAX_COLS][MAX_CELL];
} Dataset;

typedef struct {
    int count;
    Dataset items[MAX_DATASETS];
} Registry;

typedef struct {
    int kind;
    char id[MAX_ID];
} JournalEntry;

typedef struct {
    int count;
    JournalEntry entries[MAX_JOURNAL];
} Journal;

typedef struct {
    char summary[OUTPUT_LEN];
    int nrows;
    char rows[MAX_ROWS][OUTPUT_LEN];
} QueryResult;

bool lex_split(const char *line, Tokens *out);
bool lex_parts(const char *text, char delim, Parts *out);
void lex_lower(const char *text, char *out);
void lex_upper(const char *text, char *out);
bool lex_int(const char *text, int64_t *out, int64_t low, int64_t high);
bool lex_ident(const char *text, int maxlen, char *out);
bool lex_name(const char *text, int maxlen, char *out);
bool lex_format(const char *text, char *out);
int lex_type(const char *text);
bool lex_valid_str(const char *text);
bool lex_bool(const char *text, char *out);
int64_t lex_trunc_div(int64_t total, int64_t count);
const char *st_code(StatusCode status);

bool dom_parse_schema(const char *text, Column *cols, int *count);
bool dom_canonical_cell(const char *token, int kind, char *out);
bool dom_convert_cell(const char *cell, int source_kind, int target_kind, char *out);

Dataset *reg_find(Registry *reg, const char *id);
bool reg_add(Registry *reg, const Dataset *dataset);
bool reg_remove(Registry *reg, const char *id);
int reg_count(const Registry *reg);
int reg_column_index(const Dataset *dataset, const char *name);

StatusCode ops_define(Registry *reg, Journal *jrn, const char *id_text,
                      const char *format_text, const char *schema_text,
                      char *out, size_t cap);
StatusCode ops_append(Registry *reg, Journal *jrn, const char *id_text,
                      const char *values_text, char *out, size_t cap);
StatusCode ops_convert(Registry *reg, Journal *jrn, const char *source_text,
                       const char *new_text, const char *format_text,
                       const char *specs_text, char *out, size_t cap);

void jrn_record(Journal *jrn, int kind, const char *id);
bool jrn_empty(const Journal *jrn);
int jrn_rollback(Journal *jrn, Registry *reg, int steps);

StatusCode srch_filter(Registry *reg, const char *id, const char *col,
                       const char *op, const char *value, QueryResult *out);
StatusCode srch_rank(Registry *reg, const char *id, const char *col,
                     const char *k_text, QueryResult *out);
StatusCode met_report(Registry *reg, const char *id, const char *col,
                      char *out, size_t cap);

#endif
