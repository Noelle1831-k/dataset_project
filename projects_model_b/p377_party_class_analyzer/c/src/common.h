#ifndef COMMON_H
#define COMMON_H

#include <ctype.h>
#include <inttypes.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMBERS 32
#define MAX_ID_LEN 16
#define MAX_PARTY 4
#define JOURNAL_LIMIT 64
#define LEX_TOKEN_MAX 32
#define LEX_MAX_TOKENS 10
#define MAX_PAIRS 6
#define MAX_KEY_LEN 8
#define MAX_VALUE_LEN 24
#define OUT_LINE_MAX 200
#define MAX_OUT_LINES 40
#define INPUT_LINE_MAX 512

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_BAD_VALUE,
    ST_DUPLICATE,
    ST_NOT_FOUND,
    ST_TOO_MANY,
    ST_PARTY_SIZE,
    ST_EMPTY,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char ident[MAX_ID_LEN + 1];
    char klass[8];
    char role[5];
    int64_t atk;
    int64_t def;
    int64_t sup;
} Member;

typedef struct {
    Member items[MAX_MEMBERS];
    int count;
    int64_t registered;
    int64_t removed;
} Registry;

typedef struct {
    char kind[12];
    Member before;
    Member after;
    bool has_before;
    bool has_after;
} JournalEntry;

typedef struct {
    JournalEntry records[JOURNAL_LIMIT];
    int count;
    int64_t seq;
} Journal;

typedef struct {
    char keys[MAX_PAIRS][MAX_KEY_LEN];
    char values[MAX_PAIRS][MAX_VALUE_LEN];
    int count;
} PairSet;

typedef struct {
    char lines[MAX_OUT_LINES][OUT_LINE_MAX];
    int count;
} OutBuffer;

const char *lex_status_code(StatusCode status);
int lex_tokenize(const char *raw, char tokens[][LEX_TOKEN_MAX], int max_tokens);
bool lex_valid_id(const char *text);
bool lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *value);
StatusCode lex_parse_pairs(char tokens[][LEX_TOKEN_MAX], int count,
                           const char *const *allowed, int allowed_count, PairSet *pairs);
const char *lex_pair_value(const PairSet *pairs, const char *key);
bool lex_has_key(const PairSet *pairs, const char *key);

bool dom_normalize_class(const char *text, char *out, size_t out_size);
bool dom_role_of(const char *klass, char *out, size_t out_size);
bool dom_valid_field(const char *field);
bool dom_valid_role(const char *role);
StatusCode dom_build_member(const char *ident, const char *klass, int64_t atk,
                            int64_t def, int64_t sup, Member *out);
Member dom_with_class(const Member *member, const char *klass);
Member dom_with_number(const Member *member, const char *field, int64_t value);
int64_t dom_number_field(const Member *member, const char *field);
void dom_member_line(const Member *member, char *out, size_t out_size);

void reg_init(Registry *reg);
int reg_size(const Registry *reg);
const Member *reg_at(const Registry *reg, int index);
const Member *reg_find(const Registry *reg, const char *ident);
StatusCode reg_add(Registry *reg, const Member *member);
void reg_replace(Registry *reg, const Member *member);
bool reg_remove(Registry *reg, const char *ident, Member *out);
void reg_restore(Registry *reg, const Member *member);
void reg_discard(Registry *reg, const char *ident);
void reg_column_sums(const Registry *reg, int64_t *atk, int64_t *def, int64_t *sup);

void jrn_init(Journal *jrn);
void jrn_record(Journal *jrn, const char *kind, const Member *before, const Member *after);
int jrn_depth(const Journal *jrn);
bool jrn_empty(const Journal *jrn);
const char *jrn_peek(const Journal *jrn);
int jrn_undo(Journal *jrn, Registry *reg, int steps, char *last, size_t last_size);

bool srch_in_range(int64_t value, const int64_t *low, const int64_t *high);
int srch_filter(const Registry *reg, const char *klass, const char *role,
                const int64_t *min_atk, const int64_t *max_atk,
                Member *out, int max_out);
int64_t srch_party_score(const Member *members, int count);
StatusCode srch_best_party(const Member *members, int count, int size,
                           char ids[][MAX_ID_LEN + 1], int *id_count, int64_t *score);

int64_t met_isqrt(int64_t value);
int64_t met_median_low(const int64_t *values, int count);
int64_t met_spread(const int64_t *values, int count);
int64_t met_balance_bp(int64_t lowest, int64_t highest);
void met_report_line(const Registry *reg, char *out, size_t out_size);

void out_push(OutBuffer *out, const char *text);
void out_push_error(OutBuffer *out, StatusCode status);
StatusCode ops_handle(Registry *reg, Journal *jrn, const char *command,
                      char tokens[][LEX_TOKEN_MAX], int ntokens,
                      OutBuffer *out, bool *stop);

#endif
