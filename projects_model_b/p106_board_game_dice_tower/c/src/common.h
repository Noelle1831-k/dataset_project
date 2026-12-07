#ifndef DICE_TOWER_COMMON_H
#define DICE_TOWER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <errno.h>

#define MAX_DICE 6
#define MAX_SIDES 12
#define MAX_SEED 9999
#define MAX_FIELDS 12
#define FIELD_KEY 32
#define FIELD_VALUE 64
#define MAX_ROLLS 1024
#define MAX_PLAYERS 64
#define TEXT_CAP 2048
#define LINE_CAP 2048

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_RANGE,
    ST_STATE,
    ST_UNKNOWN,
    ST_SYNTAX
} StatusCode;

typedef struct {
    char key[FIELD_KEY];
    char value[FIELD_VALUE];
} Field;

typedef struct {
    Field items[MAX_FIELDS];
    int count;
} Fields;

typedef struct {
    char command[FIELD_KEY];
    Fields fields;
} ParsedLine;

typedef struct {
    char tower[FIELD_KEY];
    int dice;
    int sides;
    int seed;
} Config;

typedef struct {
    int64_t roll_id;
    char player[FIELD_KEY];
    int64_t player_id;
    int values[MAX_DICE];
    int count;
    int64_t total;
    int64_t best;
    bool perfect;
} Roll;

typedef struct {
    char name[FIELD_KEY];
    int64_t id;
} PlayerRef;

typedef struct {
    Config config;
    bool ready;
    Roll rolls[MAX_ROLLS];
    int roll_count;
    PlayerRef players[MAX_PLAYERS];
    int player_count;
    int64_t next_player;
    int64_t total_sum;
} Registry;

typedef struct {
    int roll_count;
    PlayerRef players[MAX_PLAYERS];
    int player_count;
    int64_t next_player;
    int64_t sequence;
    int64_t next_roll;
} Snapshot;

typedef struct {
    Snapshot snaps[MAX_ROLLS];
    int depth;
} Journal;

typedef struct {
    int64_t removed;
    int64_t sequence;
    int64_t next_roll;
} Replay;

typedef struct {
    Registry reg;
    Journal jrn;
    int64_t sequence;
    int64_t next_roll;
} Engine;

typedef struct {
    int64_t count;
    int64_t sum;
    int64_t mean_bp;
    int64_t median;
    int64_t maximum;
    int64_t perfect;
} Stats;

const char *lex_status_name(StatusCode status);
StatusCode lex_parse_line(const char *line, ParsedLine *out);
StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_decode_name(const char *text, size_t limit, char *out, size_t cap);
const char *lex_fields_get(const Fields *fields, const char *key);
bool lex_fields_only(const Fields *fields, const char *const *keys, int count);
bool lex_fields_subset(const Fields *fields, const char *const *keys, int count);

Config dom_make_config(const char *tower, int dice, int sides, int seed);
Roll dom_build_roll(const Config *config, int64_t roll_id, const char *player,
                    int64_t player_id, int64_t sequence);
void dom_csv(const Roll *roll, char *out, size_t cap);
bool dom_valid_face(int face, int sides);

void reg_reset(Registry *reg, const Config *config);
int64_t reg_player_id(Registry *reg, const char *name);
bool reg_add(Registry *reg, const Roll *roll);
const Roll *reg_get(const Registry *reg, int64_t roll_id);
int reg_active_count(const Registry *reg);
void reg_restore(Registry *reg, const Snapshot *snapshot);

void jrn_clear(Journal *jrn);
int jrn_record(Journal *jrn, const Registry *reg, int64_t sequence, int64_t next_roll);
Replay jrn_rollback(Journal *jrn, Registry *reg, int64_t count);
int jrn_depth(const Journal *jrn);

bool srch_accepts(const Roll *roll, const char *player, int has_player,
                  int64_t minimum, int64_t maximum, const int *face);
int srch_filter(const Roll *rolls, int count, const char *player, int has_player,
                int64_t minimum, int64_t maximum, const int *face,
                int *out_ids, int out_cap);
int srch_rank(const Roll *rolls, int count, int top, int *out_ids, int out_cap);

Stats met_compute(const Roll *rolls, int count);
int64_t met_median(const int64_t *totals, int count);
void met_stats_line(const Stats *stats, char *out, size_t cap);

void ops_init_engine(Engine *engine);
StatusCode ops_init(Engine *engine, const Fields *fields, char *out, size_t cap);
StatusCode ops_roll(Engine *engine, const Fields *fields, char *out, size_t cap);
StatusCode ops_inspect(Engine *engine, const Fields *fields, char *out, size_t cap);
StatusCode ops_filter(Engine *engine, const Fields *fields, char *out, size_t cap);
StatusCode ops_leaderboard(Engine *engine, const Fields *fields, char *out, size_t cap);
StatusCode ops_undo(Engine *engine, const Fields *fields, char *out, size_t cap);
StatusCode ops_stats(Engine *engine, const Fields *fields, char *out, size_t cap);

StatusCode dispatch_command(Engine *engine, const char *command,
                            const Fields *fields, char *out, size_t cap, bool *stop);

#endif
