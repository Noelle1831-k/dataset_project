#ifndef SPORTS_BETTING_COMMON_H
#define SPORTS_BETTING_COMMON_H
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

#define MAX_TEXT 16
#define MAX_MATCHES 64
#define MAX_HISTORY 32
#define MAX_LINE 2048
#define MAX_TOKENS 16
#define MAX_KEY 31
#define MAX_COMMAND 23
#define MAX_OUTPUT 72
#define MAX_ROW 256

typedef enum {
  ST_OK = 0, ST_SYNTAX, ST_BAD_ARG, ST_BOUNDS, ST_DUPLICATE,
  ST_NOT_FOUND, ST_EMPTY, ST_CONFLICT, ST_LIMIT
} StatusCode;

const char *status_name(StatusCode status);

typedef struct {
  char key[MAX_KEY + 1];
  char value[MAX_TEXT + 1];
} Token;

typedef struct {
  Token items[MAX_TOKENS];
  int count;
} TokenMap;

typedef struct {
  bool present;
  char command[MAX_COMMAND + 1];
  TokenMap tokens;
} ParsedLine;

typedef struct {
  char id[MAX_TEXT + 1];
  char league[MAX_TEXT + 1];
  char home[MAX_TEXT + 1];
  char away[MAX_TEXT + 1];
  int64_t home_rating;
  int64_t away_rating;
  int64_t odds_home;
  int64_t odds_draw;
  int64_t odds_away;
  char status[8];
  int64_t revision;
} Match;

typedef struct {
  Match items[MAX_MATCHES];
  int count;
  int status_counts[3];
} Registry;

typedef struct {
  Match items[MAX_MATCHES];
  int count;
} Snapshot;

typedef struct {
  Snapshot items[MAX_HISTORY];
  int count;
} Journal;

typedef struct {
  Snapshot state;
  int actual;
} RewindResult;

typedef struct {
  bool has;
  char value[MAX_TEXT + 1];
} OptText;

typedef struct {
  char lines[MAX_OUTPUT][MAX_ROW];
  int count;
} Output;

typedef struct {
  int64_t matches;
  int64_t open;
  int64_t voided;
  int64_t settled;
  int64_t avg_home;
  int64_t median_edge;
  int64_t p90_edge;
  int64_t outliers;
  char top[MAX_TEXT + 1];
} Summary;

typedef struct {
  Registry registry;
  Journal journal;
} Engine;

StatusCode lex_tokenize(const char *line, ParsedLine *parsed, bool *present);
StatusCode lex_parse_int(const char *value, int64_t low, int64_t high, int64_t *out);
StatusCode lex_parse_text(const char *value, char *out);
int lex_choice_index(const char *value, const char *const *choices, int count);
const char *lex_get(const TokenMap *tokens, const char *key);
bool lex_has(const TokenMap *tokens, const char *key);
StatusCode lex_only(const TokenMap *tokens, const char *const *allowed, int count);

StatusCode dom_build_match(const TokenMap *tokens, Match *out);
StatusCode dom_apply_fields(const Match *match, const TokenMap *tokens, Match *out);
void dom_probabilities(const Match *match, int64_t out[3]);
int64_t dom_implied_probability(int64_t odds);
void dom_edges(const Match *match, int64_t out[3]);
const char *dom_recommended(const Match *match);

void reg_init(Registry *registry);
const Match *reg_get(const Registry *registry, const char *id);
bool reg_contains(const Registry *registry, const char *id);
int reg_count(const Registry *registry);
int reg_status_count(const Registry *registry, const char *status);
StatusCode reg_add(Registry *registry, const Match *match);
StatusCode reg_replace(Registry *registry, const Match *match, Match *out);
StatusCode reg_remove(Registry *registry, const char *id, Match *out);
void reg_all(const Registry *registry, Match *out, int *count);
void reg_snapshot(const Registry *registry, Snapshot *out);
void reg_restore(Registry *registry, const Snapshot *snapshot);

void jrn_init(Journal *journal);
void jrn_capture(Journal *journal, const Snapshot *snapshot);
StatusCode jrn_rewind(Journal *journal, int steps, RewindResult *out);
int jrn_depth(const Journal *journal);

int64_t srch_top_edge(const Match *match);
int64_t srch_top_probability(const Match *match);
int srch_filter(const Registry *registry, const OptText *league, const OptText *status,
                const char *sort_mode, int limit, Match *out);
int srch_leaderboard(const Registry *registry, const OptText *league, int k, Match *out);

int64_t met_average(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int percent);
int64_t met_outlier_count(const int64_t *values, int count);
void met_summarize(const Registry *registry, Summary *out);
void met_render_report(const Summary *summary, char *out, size_t cap);
void met_render_filter_row(const Match *match, int64_t probability, int64_t edge,
                           char *out, size_t cap);

StatusCode ops_register(Engine *engine, const TokenMap *tokens, Output *out);
StatusCode ops_update(Engine *engine, const TokenMap *tokens, Output *out);
StatusCode ops_remove(Engine *engine, const TokenMap *tokens, Output *out);
StatusCode ops_evaluate(Engine *engine, const TokenMap *tokens, Output *out);
StatusCode ops_query(Engine *engine, const TokenMap *tokens, Output *out);
StatusCode ops_rollback(Engine *engine, const TokenMap *tokens, Output *out);
#endif
