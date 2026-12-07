#ifndef P315_COMMON_H
#define P315_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define DOM_MAX_COLS 8
#define DOM_MAX_ID 24
#define DOM_MIN_CELL -1000000000LL
#define DOM_MAX_CELL 1000000000LL

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char id[DOM_MAX_ID + 1];
    int64_t vals[DOM_MAX_COLS];
} DomRow;

typedef struct {
    char id[DOM_MAX_ID + 1];
    int ncols;
    DomRow *rows;
    int nrows;
    int capacity;
} DomDataset;

typedef struct {
    DomDataset *items;
    int count;
    int capacity;
} Registry;

typedef struct {
    char row_id[DOM_MAX_ID + 1];
    int existed;
    int ncols;
    int64_t old_vals[DOM_MAX_COLS];
} JournalEntry;

typedef struct {
    char dataset_id[DOM_MAX_ID + 1];
    JournalEntry *items;
    int count;
    int capacity;
} JournalStack;

typedef struct {
    JournalStack *stacks;
    int count;
    int capacity;
    int records;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} OpEngine;

int lex_tokenize(char *line, char **tokens, int max_tokens);
void lex_upper(char *text);
bool lex_is_id(const char *text);
const char *lex_signed(const char *text, int64_t low, int64_t high, int64_t *out);
const char *lex_unsigned(const char *text, int64_t low, int64_t high, int64_t *out);
const char *lex_columns(const char *text, int ncols, int64_t *out);

void dom_init(DomDataset *dataset, const char *ident, int ncols);
void dom_sort(DomDataset *dataset);
DomRow *dom_find(DomDataset *dataset, const char *row_id);
StatusCode dom_put(DomDataset *dataset, const char *row_id, const int64_t *vals);
bool dom_erase(DomDataset *dataset, const char *row_id);
bool dom_same(const int64_t *left, const int64_t *right, int ncols);
void dom_encode(const int64_t *vals, int ncols, char *buffer, size_t capacity);

DomDataset *reg_find(Registry *registry, const char *ident);
bool reg_contains(Registry *registry, const char *ident);
DomDataset *reg_add(Registry *registry, const char *ident, int ncols);
int reg_total_rows(Registry *registry);

StatusCode jrn_record(Journal *journal, const char *dataset_id, const char *row_id,
                      int existed, const int64_t *old_vals, int ncols);
int jrn_count(Journal *journal, const char *dataset_id);
int jrn_undo(Journal *journal, DomDataset *dataset, int steps);
int jrn_describe(Journal *journal, const char *dataset_id, char *buffer, size_t capacity);

void ops_register(OpEngine *engine, char **tokens, int ntok);
void ops_upsert(OpEngine *engine, char **tokens, int ntok);
void ops_remove(OpEngine *engine, char **tokens, int ntok);
void ops_rollback(OpEngine *engine, char **tokens, int ntok);

int srch_evaluate(int64_t value, const char *op, int64_t wanted);
void srch_filter(OpEngine *engine, char **tokens, int ntok);
void srch_compare(OpEngine *engine, char **tokens, int ntok);

int64_t met_floor_div(int64_t numerator, int64_t denominator);
void met_report(const DomDataset *dataset);

#endif
