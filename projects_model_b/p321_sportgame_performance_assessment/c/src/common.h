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

#define LEX_MAX_TOKENS 16
#define LEX_MAX_TOKEN 64
#define LEX_MAX_ARGS 8
#define LEX_MAX_KEY 24
#define LEX_MAX_VALUE 48
#define DOM_TOKEN_LIMIT 16
#define REG_MAX_ATHLETES 256
#define REG_MAX_RECORDS 512

typedef long long i64;

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_ARG,
    ST_BOUNDS,
    ST_RANGE,
    ST_EMPTY,
    ST_DUP_ID,
    ST_DUP_MATCH,
    ST_NOT_FOUND,
    ST_CMD
} StatusCode;

typedef struct {
    char items[LEX_MAX_TOKENS][LEX_MAX_TOKEN];
    int count;
} Tokens;

typedef struct {
    char keys[LEX_MAX_ARGS][LEX_MAX_KEY];
    char values[LEX_MAX_ARGS][LEX_MAX_VALUE];
    int count;
    bool valid;
} Args;

typedef struct {
    char athlete[DOM_TOKEN_LIMIT + 1];
    char sport[16];
    char position[DOM_TOKEN_LIMIT + 1];
} Athlete;

typedef struct {
    i64 rec;
    char athlete[DOM_TOKEN_LIMIT + 1];
    char match[DOM_TOKEN_LIMIT + 1];
    i64 goals;
    i64 assists;
    i64 minutes;
    i64 rating;
} Record;

typedef struct {
    i64 games;
    i64 goals;
    i64 assists;
    i64 minutes;
    i64 rating_sum;
    i64 rating;
    i64 score;
} Aggregate;

typedef struct {
    Athlete athletes[REG_MAX_ATHLETES];
    Record records[REG_MAX_RECORDS];
    int athlete_count;
    int record_count;
    i64 next_rec;
} Registry;

typedef struct {
    int athlete_count;
    int record_count;
    i64 next_rec;
    Athlete *athletes;
    Record *records;
} Snapshot;

typedef struct {
    Snapshot *items;
    int depth;
    int capacity;
} Journal;

void lex_split(const char *line, Tokens *tokens);
bool lex_parse_args(const Tokens *tokens, int start, Args *args);
const char *lex_get(const Args *args, const char *key);
bool lex_int(const char *text, i64 *value);
bool lex_exact(const Args *args, const char *const *required, int count);
void lex_command(const Tokens *tokens, char *output, size_t size);
const char *status_name(StatusCode status);

bool dom_valid_token(const char *text);
bool dom_valid_sport(const char *sport);
bool dom_is_field(const char *field);
bool dom_field_in_range(const char *field, i64 value);
bool dom_is_filter_sort(const char *sort);
bool dom_is_rank_metric(const char *metric);
i64 dom_impact(const Record *record);
i64 dom_metric(const Record *record, const char *metric);
bool dom_make_athlete(Athlete *out, const char *athlete, const char *sport,
                      const char *position);
bool dom_make_record(Record *out, i64 rec, const char *athlete, const char *match,
                     i64 goals, i64 assists, i64 minutes, i64 rating);

void reg_init(Registry *registry);
void reg_add_athlete(Registry *registry, const Athlete *athlete);
const Athlete *reg_get_athlete(const Registry *registry, const char *athlete_id);
i64 reg_next_record_id(Registry *registry);
void reg_add_record(Registry *registry, const Record *record);
const Record *reg_get_record(const Registry *registry, i64 rec_id);
bool reg_set_field(Registry *registry, i64 rec_id, const char *field, i64 value);
bool reg_remove_record(Registry *registry, i64 rec_id);
bool reg_match_exists(const Registry *registry, const char *athlete_id, const char *match);
Aggregate reg_aggregate(const Registry *registry, const char *athlete_id);
void reg_restore(Registry *registry, const Snapshot *snapshot);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_capture(Journal *journal, const Registry *registry);
int jrn_depth(const Journal *journal);
StatusCode jrn_check(const Journal *journal, i64 steps);
bool jrn_undo(Journal *journal, Registry *registry, i64 steps);

StatusCode ops_handle(Registry *registry, Journal *journal, const char *command,
                      const Args *args);

StatusCode srch_filter(const Registry *registry, const Args *args);
StatusCode srch_leaderboard(const Registry *registry, const Args *args);
StatusCode met_report(const Registry *registry, const Args *args);

#endif
