#ifndef CCC_COMMON_H
#define CCC_COMMON_H

#include <ctype.h>
#include <inttypes.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RIGS 200
#define MAX_RESULTS 800
#define JOURNAL_CAP 400
#define MAX_TOKEN_LEN 32
#define MAX_TOKENS 8
#define MAX_LINE 1024
#define BOARD_MAX 20
#define FILTER_MAX_TIME 1000000
#define MAX_DELTA 50
#define DOM_STAGE_COUNT 5

typedef enum {
  ST_OK = 0,
  ST_SYNTAX,
  ST_BAD_ARG,
  ST_DUP,
  ST_NOT_FOUND,
  ST_EMPTY,
  ST_LIMIT
} StatusCode;

typedef struct {
  char vid[13];
  char cls[8];
  int power;
  int grip;
  int durability;
} Vehicle;

typedef struct {
  char vid[13];
  char stage[8];
  int64_t time;
  int64_t seq;
} RunRecord;

typedef struct {
  Vehicle vehicles[MAX_RIGS];
  int vehicle_count;
  RunRecord results[MAX_RESULTS];
  int result_count;
  int64_t seq;
} Registry;

typedef struct {
  Vehicle vehicles[MAX_RIGS];
  int vehicle_count;
  int result_count;
  int64_t seq;
} Snapshot;

typedef struct {
  char label[16];
  Snapshot snapshot;
} JournalEntry;

typedef struct {
  JournalEntry entries[JOURNAL_CAP];
  int head;
  int count;
} Journal;

typedef struct {
  char verb[16];
  char args[MAX_TOKENS][MAX_TOKEN_LEN];
  int argc;
} Line;

typedef struct {
  int64_t results;
  int64_t mean;
  int64_t median;
  int64_t p90;
  int64_t spread;
  int64_t outliers;
} MetStats;

const char *lex_status_text(StatusCode status);
void lex_upper(char *text);
void lex_lower(char *text);
int lex_split(const char *raw, char (*tokens)[MAX_TOKEN_LEN], int max_tokens);
int lex_parse(const char *raw, Line *out);
bool lex_valid_id(const char *text);
bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_arity(const Line *line, int expected);

bool dom_known_class(const char *cls);
bool dom_known_stage(const char *stage);
const char *dom_stage_at(int index);
int dom_clamp_attr(int value);
StatusCode dom_build(const char *vid, const char *cls, int power, int grip,
                     int durability, Vehicle *out);
StatusCode dom_effective(const Vehicle *vehicle, const char *stage, int *power,
                         int *grip);
int64_t dom_race_time(const Vehicle *vehicle, const char *stage);
void dom_render_vehicle(const Vehicle *vehicle, char *out, size_t cap);

void reg_init(Registry *reg);
int reg_find(const Registry *reg, const char *vid);
bool reg_at_limit(const Registry *reg);
bool reg_result_limit(const Registry *reg);
StatusCode reg_add(Registry *reg, const Vehicle *vehicle);
bool reg_retune(Registry *reg, const char *vid, int power, int grip);
int64_t reg_next_seq(Registry *reg);
StatusCode reg_add_result(Registry *reg, const char *vid, const char *stage,
                          int64_t time);
bool reg_best_time(const Registry *reg, const char *vid, const char *stage,
                   int64_t *out);
int reg_rig_stages(const Registry *reg, const char *vid, const char **out, int cap);
void reg_snapshot(const Registry *reg, Snapshot *out);
void reg_restore(Registry *reg, const Snapshot *snapshot);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const char *label, const Registry *reg);
StatusCode jrn_revert(Journal *journal, Registry *reg, int64_t count,
                      int *reverted);
int jrn_size(const Journal *journal);

StatusCode ops_register(Registry *reg, Journal *journal, const Line *line,
                        char *out, size_t cap);
StatusCode ops_tune(Registry *reg, Journal *journal, const Line *line, char *out,
                    size_t cap);
StatusCode ops_run(Registry *reg, Journal *journal, const Line *line, char *out,
                   size_t cap);
StatusCode ops_rollback(Registry *reg, Journal *journal, const Line *line,
                        char *out, size_t cap);

int srch_leaderboard(const Registry *reg, const char *stage, int64_t top_k,
                     const RunRecord **out, int cap);
int srch_filter(const Registry *reg, const char *cls, int64_t max_time,
                const RunRecord **out, int cap);
int srch_best_by_stage(const Registry *reg, const RunRecord **out, int cap);
int srch_scan_rig(const Registry *reg, const char *vid, const RunRecord **out,
                  int cap);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int percent);
bool met_summarize(const Registry *reg, MetStats *out);
void met_render_stats(const MetStats *stats, int rig_count, char *out, size_t cap);

#endif
