#ifndef DRAG_RACE_COMMON_H
#define DRAG_RACE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define DRC_MAX_RACERS 64
#define DRC_MAX_RUNS 12
#define DRC_MAX_NITRO 3
#define DRC_TICK_LIMIT 200
#define DRC_MAX_FIELDS 8
#define DRC_TOKEN_MAX 48
#define DRC_KEY_MAX 24
#define DRC_RAW_MAX 32
#define DRC_ID_MAX 12
#define DRC_MAX_LINES 72
#define DRC_LINE_MAX 108
#define DRC_JOURNAL_CAP 80

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUPLICATE_ID,
    ST_CAPACITY,
    ST_ROLLBACK_EMPTY,
    ST_SYNTAX,
    ST_NO_INIT,
    ST_UNKNOWN_CMD
} StatusCode;

typedef struct {
    char id[DRC_ID_MAX];
    int64_t accel;
    int64_t top;
    int64_t grip;
    int64_t nitro;
    int64_t runs[DRC_MAX_RUNS];
    int run_count;
    int64_t total_runs;
    int64_t best;
    int64_t best_score;
} Racer;

typedef struct {
    Racer items[DRC_MAX_RACERS];
    int count;
} RacerList;

typedef struct {
    Racer items[DRC_MAX_RACERS];
    int count;
} Registry;

typedef struct {
    RacerList entries[DRC_JOURNAL_CAP];
    int head;
    int count;
} Journal;

typedef struct {
    char key[DRC_KEY_MAX];
    char raw[DRC_RAW_MAX];
} Field;

typedef struct {
    Field items[DRC_MAX_FIELDS];
    int count;
} FieldSet;

typedef struct {
    bool ok;
    StatusCode error;
    FieldSet fields;
} ParseResult;

typedef struct {
    char lines[DRC_MAX_LINES][DRC_LINE_MAX];
    int count;
    bool ok;
} Response;

typedef struct {
    Registry registry;
    Journal journal;
    bool initialized;
    int64_t track;
} Engine;

const char *lex_status_text(StatusCode status);
int lex_split(const char *line, char tokens[][DRC_TOKEN_MAX], int max_tokens);
void lex_parse_fields(const char tokens[][DRC_TOKEN_MAX], int token_count, ParseResult *result);
bool lex_decode_int(const char *raw, int64_t low, int64_t high, int64_t *out);
bool lex_decode_id(const char *raw, char *out, size_t out_size);
const char *lex_field(const FieldSet *fields, const char *key);
bool lex_exact_keys(const FieldSet *fields,
                    const char *const *required, int required_count,
                    const char *const *optional, int optional_count,
                    StatusCode *error);

void dom_classify(int64_t accel, int64_t top, int64_t grip, char *out, size_t out_size);
int64_t dom_score_for(int64_t track, int64_t ticks);
void dom_simulate(const Racer *racer, int64_t track, int64_t *ticks, int64_t *distance);
void dom_register_run(Racer *racer, int64_t track, int64_t *ticks, int64_t *score);

void reg_init(Registry *registry);
void reg_clear(Registry *registry);
Racer *reg_find(Registry *registry, const char *id);
StatusCode reg_add(Registry *registry, const Racer *racer);
int reg_count(const Registry *registry);
void reg_sorted(const Registry *registry, RacerList *out);
void reg_restore(Registry *registry, const RacerList *snapshot);

void jrn_init(Journal *journal);
void jrn_clear(Journal *journal);
void jrn_record(Journal *journal, const Registry *registry);
bool jrn_rollback(Journal *journal, Registry *registry, int64_t steps);
int jrn_depth(const Journal *journal);

void srch_filter(const RacerList *input, bool has_min_top, int64_t min_top, RacerList *out);
int srch_compare(const void *left, const void *right);
void srch_rank(const RacerList *input, int64_t limit, bool has_min_top, int64_t min_top, RacerList *out);

int64_t met_mean(const RacerList *racers);
int64_t met_median(const RacerList *racers);
void met_summary(const RacerList *racers, char *out, size_t out_size);
void met_append(Response *response, const char *text);
void met_append_rank(Response *response, const RacerList *racers);

void ops_init_engine(Engine *engine);
StatusCode ops_init(Engine *engine, const FieldSet *fields, Response *response);
StatusCode ops_register(Engine *engine, const FieldSet *fields, Response *response);
StatusCode ops_loadout(Engine *engine, const FieldSet *fields, Response *response);
StatusCode ops_run(Engine *engine, const FieldSet *fields, Response *response);
StatusCode ops_rollback(Engine *engine, const FieldSet *fields, Response *response);
StatusCode ops_leaderboard(Engine *engine, const FieldSet *fields, Response *response);
StatusCode ops_execute(Engine *engine, const char *command, const FieldSet *fields, Response *response);

#endif
