#ifndef BATTLE_KINGDOMS_COMMON_H
#define BATTLE_KINGDOMS_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define BK_NAME_LEN 16
#define BK_TOKEN_MAX 8
#define BK_TOKEN_LEN 32
#define BK_MAX_KINGDOMS 64
#define BK_RESOURCE_CAP 999999
#define BK_BUILD_CAP 200
#define BK_UNIT_CAP 5000
#define BK_BUILD_LIMIT 50
#define BK_RECRUIT_LIMIT 500
#define BK_MAX_RANK 50

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_INTERNAL } StatusCode;

typedef struct {
  char items[BK_TOKEN_MAX][BK_TOKEN_LEN];
  int count;
} Tokens;

typedef struct {
  char name[BK_NAME_LEN + 1];
  int64_t gold, wood, stone;
  int64_t farms, mines, barracks, walls;
  int64_t spear, archer, knight;
  int64_t raids_won, raids_lost;
  char status[8];
} Kingdom;

typedef struct {
  Kingdom items[BK_MAX_KINGDOMS];
  int count;
  int64_t tick;
} Registry;

typedef struct {
  int64_t tick;
  int count;
  Kingdom kingdoms[BK_MAX_KINGDOMS];
} Snapshot;

typedef struct {
  Snapshot *entries;
  int depth;
  int capacity;
} Journal;

typedef struct {
  int64_t kingdoms, active, fallen;
  int64_t gold, wood, stone;
  int64_t troops, power, raids_won, raids_lost;
} Totals;

extern char g_error[24];

void lex_set_error(const char *code);
int lex_tokenize(const char *line, Tokens *out);
int lex_require_args(const Tokens *tokens, int expected);
int lex_name(const char *token, char out[BK_NAME_LEN + 1]);
int lex_int(const char *token, int64_t low, int64_t high, int64_t *out);
int lex_choice(const char *token, const char *const *allowed, int count, char *out);

Kingdom dom_make(const char *name, int64_t gold, int64_t wood, int64_t stone);
int64_t dom_troops(const Kingdom *k);
int64_t dom_power(const Kingdom *k);
int64_t dom_attack(const Kingdom *k);
int64_t dom_defense(const Kingdom *k);
void dom_losses(Kingdom *k, int64_t basis_points);
void dom_build_cost(const char *kind, int64_t count, int64_t *gold, int64_t *wood, int64_t *stone);
void dom_recruit_cost(const char *unit, int64_t count, int64_t *gold, int64_t *wood, int64_t *stone);
int64_t dom_scaled(int64_t base, int64_t basis_points);

void reg_init(Registry *reg);
int reg_size(const Registry *reg);
Kingdom *reg_find(Registry *reg, const char *name);
const Kingdom *reg_find_const(const Registry *reg, const char *name);
int reg_insert(Registry *reg, const Kingdom *kingdom);
int reg_names(const Registry *reg, char names[BK_MAX_KINGDOMS][BK_NAME_LEN + 1]);
int reg_sorted(const Registry *reg, Kingdom out[BK_MAX_KINGDOMS]);
Totals reg_tally(const Registry *reg);
void reg_snapshot(const Registry *reg, Snapshot *snapshot);
void reg_restore(Registry *reg, const Snapshot *snapshot);

void jrn_init(Journal *journal);
int jrn_depth(const Journal *journal);
int jrn_capture(Journal *journal, const Registry *reg);
int jrn_rollback(Journal *journal, int64_t steps, Registry *reg);
void jrn_free(Journal *journal);

int ops_init(Registry *reg, Journal *journal, const Tokens *tokens, char ***lines, int *count);
int ops_build(Registry *reg, Journal *journal, const Tokens *tokens, char ***lines, int *count);
int ops_recruit(Registry *reg, Journal *journal, const Tokens *tokens, char ***lines, int *count);
int ops_raid(Registry *reg, Journal *journal, const Tokens *tokens, char ***lines, int *count);
int ops_rollback(Registry *reg, Journal *journal, const Tokens *tokens, char ***lines, int *count);
int ops_inspect(Registry *reg, const Tokens *tokens, char ***lines, int *count);
int ops_report(Registry *reg, Journal *journal, const Tokens *tokens, char ***lines, int *count);

int64_t srch_metric(const Kingdom *k, const char *key);
int srch_matches(int64_t value, const char *op, int64_t target);
int srch_filter(const Kingdom *kingdoms, int n, const Tokens *args, char ***lines, int *count);
int srch_leaderboard(const Kingdom *kingdoms, int n, int64_t limit, char ***lines, int *count);
void srch_sort_rank(Kingdom *kingdoms, int n);
int srch_compare_value(const void *left, const void *right);

int64_t met_median(int64_t *values, int n);
int64_t met_percentile(int64_t *values, int n, int percent);
int64_t met_max(int64_t *values, int n);
int64_t met_spread(int64_t *values, int n);
void met_state(const Kingdom *k, char *out, size_t cap);
int met_summary(const Registry *reg, const Journal *journal, char *out, size_t cap);

int cli_run(FILE *input, FILE *output);

#endif
