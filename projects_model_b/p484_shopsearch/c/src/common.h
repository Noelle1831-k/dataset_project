#ifndef P484_COMMON_H
#define P484_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <stdarg.h>

#define LEX_MAX_TOKENS 16
#define LEX_TOKEN_CAP 64
#define REG_CAP 256
#define JRN_CAP 100
#define OUT_CAP 32768

typedef enum {
    ST_OK = 0, ST_SYNTAX, ST_BAD_ARG, ST_EXISTS, ST_NOT_FOUND, ST_EMPTY
} StatusCode;

typedef struct {
    char items[LEX_MAX_TOKENS][LEX_TOKEN_CAP];
    size_t count;
} Tokens;

typedef struct {
    char pid[17];
    char name[25];
    char category[25];
    int64_t price;
    int64_t stock;
    int64_t rating;
} Product;

typedef struct {
    int64_t price;
    int64_t stock;
    int64_t rating;
} NumericFields;

typedef struct {
    Product items[REG_CAP];
    size_t count;
} Snapshot;

typedef struct {
    Product items[REG_CAP];
    size_t count;
} Registry;

typedef struct {
    Snapshot states[JRN_CAP];
    size_t count;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} OperationEngine;

typedef struct {
    char data[OUT_CAP];
    size_t len;
} TextBuf;

typedef enum { SORT_ID = 0, SORT_PRICE, SORT_RATING, SORT_NAME } SortMode;

typedef struct {
    bool has_category;
    char category[25];
    int64_t min_price;
    int64_t max_price;
    int64_t min_rating;
    SortMode sort;
    int64_t limit;
} SearchQuery;

StatusCode lex_tokenize(const char *line, Tokens *out);
StatusCode lex_parse_word(const char *text, size_t maximum, char *out, size_t cap);
StatusCode lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_parse_enum(const char *text, const char *const *allowed,
                         size_t count, char *out, size_t cap);
StatusCode lex_parse_option(const char *token, const char *const *allowed,
                           size_t count, char *key, size_t key_cap,
                           char *value, size_t value_cap);

StatusCode dom_build_product(const Tokens *tokens, size_t start, Product *out);
StatusCode dom_numeric_fields(const Tokens *tokens, size_t start, NumericFields *out);

void reg_init(Registry *reg);
Snapshot reg_snapshot(const Registry *reg);
void reg_restore(Registry *reg, const Snapshot *snapshot);
StatusCode reg_add(Registry *reg, const Product *product);
StatusCode reg_put(Registry *reg, const Product *product);
StatusCode reg_remove(Registry *reg, const char *pid);
Product *reg_get(Registry *reg, const char *pid);
const Product *reg_get_const(const Registry *reg, const char *pid);
size_t reg_count(const Registry *reg);
size_t reg_in_stock_count(const Registry *reg);
int64_t reg_total_value(const Registry *reg);

void jrn_init(Journal *journal);
void jrn_capture(Journal *journal, const Registry *reg);
StatusCode jrn_undo(Journal *journal, Registry *reg, int64_t steps,
                    int64_t *undone, int64_t *remaining);

void ops_init(OperationEngine *engine);
StatusCode ops_register(OperationEngine *engine, const Tokens *tokens, size_t start,
                        char *pid, size_t cap);
StatusCode ops_update(OperationEngine *engine, const Tokens *tokens, size_t start,
                      char *pid, size_t cap);
StatusCode ops_remove(OperationEngine *engine, const Tokens *tokens, size_t start,
                      char *pid, size_t cap);
StatusCode ops_rollback(OperationEngine *engine, const Tokens *tokens, size_t start,
                        int64_t *undone, int64_t *remaining);

StatusCode srch_search(const Registry *reg, const Tokens *tokens, size_t start,
                       TextBuf *out);
StatusCode srch_leaderboard(const Registry *reg, const Tokens *tokens, size_t start,
                            TextBuf *out);

void met_buf_init(TextBuf *buf);
bool met_buf_line(TextBuf *buf, const char *format, ...);
void met_report(const Product *products, size_t count, TextBuf *out);

#endif
