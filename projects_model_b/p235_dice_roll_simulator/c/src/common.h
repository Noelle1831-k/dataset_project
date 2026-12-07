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

#define MAX_KEY 24
#define MAX_TOKEN 128
#define MAX_ARGS 16
#define MAX_DICE 16
#define MAX_ROLLS 2048
#define MAX_LINE 4096

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_BAD_SYNTAX,
    ST_RANGE,
    ST_STATE,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char key[MAX_KEY + 1];
    char raw[MAX_TOKEN];
} Token;

typedef struct {
    char name[MAX_KEY + 1];
    Token args[MAX_ARGS];
    int argc;
} Command;

typedef struct {
    int64_t sides;
    int64_t count;
    int64_t seed;
    int64_t threshold;
} Config;

typedef struct {
    int64_t id;
    int64_t dice[MAX_DICE];
    int n;
    int64_t sum;
    int64_t minv;
    int64_t maxv;
    int64_t distinct;
    int64_t straight;
    int64_t uniform;
    int64_t score;
} Roll;

typedef struct {
    Roll rolls[MAX_ROLLS];
    int64_t order[MAX_ROLLS];
    int size;
    int64_t next_id;
} Registry;

typedef struct {
    int64_t seq;
    int64_t roll_id;
    int64_t sum;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_ROLLS];
    int depth;
    int64_t seq;
} Journal;

typedef struct {
    bool ready;
    Config cfg;
    int64_t rng;
    int64_t streak;
    Registry registry;
    Journal journal;
} Engine;

typedef struct {
    int64_t state;
    int64_t face;
} Step;

const char *status_error(StatusCode status);
StatusCode lex_tokenize(const char *line, Command *out);
StatusCode lex_decode_uint(const char *raw, int64_t lo, int64_t hi, int64_t *out);
StatusCode lex_check_keys(const Command *cmd, const char *const *allowed, int count);
StatusCode lex_get_int(const Command *cmd, const char *key, int64_t lo, int64_t hi,
                       bool *present, int64_t *value);

Step dom_advance(int64_t state, int64_t sides);
bool dom_uniform(const int64_t *values, int n);
bool dom_straight(const int64_t *values, int n);
int64_t dom_score(const int64_t *values, int n);
void dom_build_roll(int64_t id, const int64_t *values, int n, Roll *out);

void reg_init(Registry *reg);
Roll *reg_insert(Registry *reg, const int64_t *values, int n);
Roll *reg_get(Registry *reg, int64_t id);
bool reg_remove(Registry *reg, int64_t id);
int reg_size(const Registry *reg);
Roll *reg_last(Registry *reg);
int reg_all(const Registry *reg, Roll *out, int cap);
int reg_sums(const Registry *reg, int64_t *out, int cap);
void reg_totals(const Registry *reg, int64_t *count, int64_t *score_total);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const Roll *roll);
int jrn_depth(const Journal *journal);
int jrn_snapshot(const Journal *journal, int64_t *ids, int cap);
int jrn_rollback(Journal *journal, int amount, Registry *reg);
int64_t jrn_last_id(const Journal *journal);
bool jrn_contains(const Journal *journal, int64_t id);

StatusCode ops_init(Engine *engine, const Command *cmd);
StatusCode ops_roll(Engine *engine, const Command *cmd);
StatusCode ops_eval(Engine *engine, const Command *cmd);
StatusCode ops_undo(Engine *engine, const Command *cmd);

bool srch_filter_by_sum(const Roll *records, int n, int64_t low, int64_t high,
                        Roll *out, int *out_n);
void srch_sort(Roll *records, int n);
void srch_print_leaderboard(Roll *records, int n, int64_t k);
void srch_extremes(const Roll *records, int n, int64_t *best, int64_t *worst);

int64_t met_isqrt(int64_t value);
int64_t met_percentile(const int64_t *values, int n, int64_t pct);
void met_print_stats(const int64_t *sums, int n);

#endif
