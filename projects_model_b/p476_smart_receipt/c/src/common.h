#ifndef SMART_RECEIPT_COMMON_H
#define SMART_RECEIPT_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_RECEIPTS 128
#define MAX_HISTORY 900
#define MAX_TOKENS 12
#define MAX_ID 12
#define MAX_MERCHANT 24
#define MAX_CATEGORY 10
#define MAX_TOKEN 64
#define MAX_LINE 2048

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_EXISTS,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char key[32];
    char value[MAX_TOKEN];
} LexToken;

typedef struct {
    LexToken items[MAX_TOKENS];
    int count;
} TokenList;

typedef struct {
    char id[MAX_ID + 1];
    char merchant[MAX_MERCHANT + 1];
    char category[MAX_CATEGORY + 1];
    int64_t amount;
    int32_t date;
} Receipt;

typedef struct {
    Receipt items[MAX_RECEIPTS];
    int count;
} Registry;

typedef struct {
    Registry *snapshots;
    int depth;
    int capacity;
} Journal;

typedef struct {
    const Receipt *items[MAX_RECEIPTS];
    int count;
} Selection;

extern const char *const CATEGORY_ORDER[5];
extern const char *const SORT_ORDER[4];

StatusCode lex_split_command(const char *line, char *command, size_t command_cap,
                             char *rest, size_t rest_cap);
StatusCode lex_tokenize(const char *text, TokenList *out);
const char *lex_get(const TokenList *tokens, const char *key);
StatusCode lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_valid_date(int64_t date);
StatusCode lex_validate_id(const char *text, char *out, size_t cap);
StatusCode lex_validate_merchant(const char *text, char *out, size_t cap);
StatusCode lex_category(const char *text, char *out, size_t cap);
StatusCode lex_sort(const char *text, char *out, size_t cap);
StatusCode lex_order(const char *text, char *out, size_t cap);
const char *lex_status_name(StatusCode status);

StatusCode dom_build(const TokenList *tokens, Receipt *out);
StatusCode dom_update(const Receipt *base, const TokenList *tokens, Receipt *out);
int dom_category_index(const char *category);
void dom_money(int64_t cents, char *out, size_t cap);
void dom_line(const Receipt *receipt, char *out, size_t cap);

void reg_init(Registry *registry);
const Receipt *reg_find(const Registry *registry, const char *identifier);
int reg_find_index(const Registry *registry, const char *identifier);
StatusCode reg_add(Registry *registry, const Receipt *receipt);
StatusCode reg_replace(Registry *registry, const Receipt *receipt);
StatusCode reg_remove(Registry *registry, const char *identifier);
void reg_snapshot(const Registry *source, Registry *target);
const char *reg_at(const Registry *registry, int index);

StatusCode jrn_init(Journal *journal, int capacity);
void jrn_free(Journal *journal);
StatusCode jrn_record(Journal *journal, const Registry *registry);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int steps);

StatusCode ops_register(Registry *registry, Journal *journal, const TokenList *tokens,
                        char *message, size_t cap);
StatusCode ops_update(Registry *registry, Journal *journal, const TokenList *tokens,
                      char *message, size_t cap);
StatusCode ops_remove(Registry *registry, Journal *journal, const TokenList *tokens,
                      char *message, size_t cap);
StatusCode ops_inspect(const Registry *registry, const TokenList *tokens, Receipt *out);
StatusCode ops_rollback(Registry *registry, Journal *journal, const TokenList *tokens,
                        char *message, size_t cap);

StatusCode srch_filter(const Registry *registry, const TokenList *tokens, Selection *out);
void met_report(const Registry *registry, FILE *stream);

#endif
