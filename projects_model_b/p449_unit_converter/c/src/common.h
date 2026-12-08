#ifndef COMMON_H
#define COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define SCALE 1000000LL
#define MAX_INT 1000000000LL
#define MAX_QUANTITY 5000000LL
#define DEFAULT_K 3
#define MAX_RECORDS 64
#define MAX_JOURNAL 256
#define MAX_NAME 25
#define MAX_TOKENS 32
#define MAX_TOKEN_LEN 128
#define MAX_PAIRS 8
#define MAX_OUT_LINES 192
#define MAX_OUT_LEN 256

typedef enum {
    ST_OK = 0, ST_BAD_SYNTAX, ST_BAD_INT, ST_BAD_NAME,
    ST_DUPLICATE, ST_NOT_FOUND, ST_NO_HISTORY, ST_UNKNOWN
} StatusCode;

typedef struct {
    char id[MAX_NAME];
    char category[MAX_NAME];
    char from[MAX_NAME];
    char to[MAX_NAME];
    int64_t factor;
    int64_t offset;
    int64_t uses;
} Record;

typedef struct {
    Record items[MAX_RECORDS];
    size_t count;
} Registry;

typedef struct {
    int64_t seq;
    char operation[16];
    Registry snapshot;
} JournalEntry;

typedef struct {
    JournalEntry items[MAX_JOURNAL];
    size_t count;
    int64_t seq;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} OperationEngine;

typedef struct {
    char items[MAX_TOKENS][MAX_TOKEN_LEN];
    size_t count;
} TokenVec;

typedef struct {
    char key[16];
    char value[MAX_TOKEN_LEN];
} Pair;

typedef struct {
    Pair items[MAX_PAIRS];
    size_t count;
} PairSet;

typedef struct {
    char items[MAX_OUT_LINES][MAX_OUT_LEN];
    size_t count;
} OutBuf;

const char *status_text(StatusCode status);
void out_reset(OutBuf *out);
void out_push(OutBuf *out, const char *line);

void lex_tokenize(const char *line, TokenVec *out);
StatusCode lex_name(const char *text, char *value);
StatusCode lex_int(const char *text, int64_t minimum, int64_t maximum,
                   int64_t *value);
StatusCode lex_quantity(const char *text, int64_t *value);
StatusCode lex_pairs(const TokenVec *tokens, size_t start,
                     const char *const *allowed, size_t allowed_count,
                     PairSet *pairs);
StatusCode lex_required(const PairSet *pairs, const char *const *required,
                        size_t required_count, const char *const *optional,
                        size_t optional_count);
const char *kv_get(const PairSet *pairs, const char *key);
bool kv_has(const PairSet *pairs, const char *key);

StatusCode dom_create(Record *record, const char *id, const char *category,
                      const char *from, const char *to, int64_t factor,
                      int64_t offset);
StatusCode dom_update(Record *record, bool has_factor, int64_t factor,
                      bool has_offset, int64_t offset);
int64_t dom_convert(const Record *record, int64_t value);

void reg_init(Registry *registry);
StatusCode reg_add(Registry *registry, const Record *record);
Record *reg_find(Registry *registry, const char *id);
bool reg_remove(Registry *registry, const char *id);
size_t reg_count(const Registry *registry);
void reg_snapshot(const Registry *registry, Registry *snapshot);
void reg_restore(Registry *registry, const Registry *snapshot);

void jrn_init(Journal *journal);
void jrn_capture(Journal *journal, const Registry *registry,
                 const char *operation);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps,
                        int64_t *restored, int64_t *sequence, int64_t *records);

StatusCode ops_define(OperationEngine *engine, const TokenVec *tokens,
                      OutBuf *out);
StatusCode ops_update(OperationEngine *engine, const TokenVec *tokens,
                      OutBuf *out);
StatusCode ops_remove(OperationEngine *engine, const TokenVec *tokens,
                      OutBuf *out);
StatusCode ops_convert(OperationEngine *engine, const TokenVec *tokens,
                       OutBuf *out);

size_t srch_filter(const Registry *registry, const char *category,
                   const char *source, Record *out, size_t capacity);
size_t srch_leaderboard(const Registry *registry, const char *category,
                        int64_t k, Record *out, size_t capacity);
size_t srch_category_total(const Registry *registry, const char *category);

void met_stats(const Record *records, size_t count, char *line, size_t size);
void met_record(const Record *record, char *line, size_t size);
void met_ranks(const Record *records, size_t count, OutBuf *out);

#endif
