#ifndef SPORTMATCH_COMMON_H
#define SPORTMATCH_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_MATCHES 256
#define MAX_SNAPSHOTS 200
#define TOKEN_CAP 40
#define ARG_CAP 8
#define VERB_CAP 16
#define LINE_CAP 160
#define MAX_LINES 258
#define ID_CAP 33
#define TEAM_CAP 25
#define SPORT_CAP 12
#define PICK_CAP 8
#define OUTCOME_CAP 8

#define BASIS 10000
#define DRAW_WEIGHT 1200
#define FORM_MAX 1000
#define ADVANTAGE_MAX 500

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum { MATCH_PENDING = 0, MATCH_PREDICTED, MATCH_RESOLVED } MatchStatus;

typedef struct {
  char mid[ID_CAP];
  char sport[SPORT_CAP];
  char home[TEAM_CAP];
  char away[TEAM_CAP];
  int64_t form_home;
  int64_t form_away;
  int64_t advantage;
  int64_t h2h;
  MatchStatus status;
  int64_t p_home;
  int64_t p_draw;
  int64_t p_away;
  char pick[PICK_CAP];
  int64_t confidence;
  int64_t goals_home;
  int64_t goals_away;
  char outcome[OUTCOME_CAP];
  int64_t score;
  int64_t hit;
} Match;

typedef struct {
  int count;
  char verb[VERB_CAP];
  char args[ARG_CAP][TOKEN_CAP];
} Command;

typedef struct {
  Match *items;
  int count;
  int capacity;
} Registry;

typedef struct {
  int64_t pending;
  int64_t predicted;
  int64_t resolved;
} Counts;

typedef struct {
  int64_t home;
  int64_t draw;
  int64_t away;
  char pick[PICK_CAP];
  int64_t confidence;
} Probability;

typedef struct {
  int count;
  bool ok;
  char lines[MAX_LINES][LINE_CAP];
} Output;

typedef struct {
  Registry states[MAX_SNAPSHOTS];
  int total;
} Journal;

/* lexer.c */
bool lex_tokenize(const char *line, Command *command);
bool lex_parse_int(const char *token, int64_t *out);
bool lex_bounded_int(const char *token, int64_t low, int64_t high, int64_t *out, const char **code);
bool lex_valid_id(const char *token);
bool lex_valid_team(const char *token);
bool lex_decode_sport(const char *token, char *sport, size_t cap);
bool lex_arity_ok(const Command *command, int expected);

/* domain.c */
const char *dom_status_name(MatchStatus status);
void dom_build(Match *match, const char *mid, const char *sport, const char *home, const char *away);
Probability dom_probabilities(const Match *match);
void dom_apply_prediction(Match *match);
const char *dom_outcome_of(int64_t goals_home, int64_t goals_away);
int64_t dom_score_against(const Match *match, const char *outcome, int64_t *hit);
bool dom_is_consistent(const Match *match);

/* registry.c */
StatusCode reg_init(Registry *reg, int capacity);
void reg_free(Registry *reg);
bool reg_add(Registry *reg, const Match *match);
Match *reg_find(Registry *reg, const char *mid);
int reg_count(const Registry *reg);
Counts reg_counts(const Registry *reg);
bool reg_snapshot(const Registry *reg, Registry *snap);
bool reg_restore(Registry *reg, const Registry *snap);

/* journal.c */
void jrn_init(Journal *journal, const Registry *base);
void jrn_free(Journal *journal);
int jrn_depth(const Journal *journal);
void jrn_record(Journal *journal, const Registry *reg);
bool jrn_rollback(Journal *journal, Registry *reg, int64_t steps, int64_t *restored);

/* ops.c */
void out_reset(Output *out, bool ok);
void out_line(Output *out, const char *format, ...);
void out_error(Output *out, const char *code);
void ops_register(Registry *reg, const Command *command, Output *out);
void ops_feature(Registry *reg, const Command *command, Output *out);
void ops_predict(Registry *reg, const Command *command, Output *out);
void ops_result(Registry *reg, const Command *command, Output *out);

/* search.c */
int srch_scored(const Registry *reg, const Match **rows, int cap);
void srch_filter(const Registry *reg, const char *sport, int64_t minimum,
                 const Match **rows, int cap, int *count);
void srch_leaderboard(const Registry *reg, int64_t limit, const Match **rows, int cap, int *count);
const Match *srch_best(const Registry *reg);

/* metrics.c */
int64_t met_mean(const int64_t *values, int count);
int64_t met_median(int64_t *values, int count);
int64_t met_percentile90(int64_t *values, int count);
void met_prediction_line(const Match *match, Output *out);
void met_result_line(const Match *match, Output *out);
void met_report_lines(const Match *match, Output *out);
void met_stats_lines(const Registry *reg, Output *out);

#endif
