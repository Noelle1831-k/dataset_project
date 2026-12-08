#ifndef TACTICAL_COMMON_H
#define TACTICAL_COMMON_H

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

#define MAX_UNITS 64
#define MAX_ARGS 12
#define MAX_TOKEN 64
#define MAX_LINE 1024
#define MAX_JOURNAL 256
#define LINE_CAP 256

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_STATE,
    ST_BOUNDS,
    ST_DUP,
    ST_FULL,
    ST_NOT_FOUND,
    ST_OCCUPIED,
    ST_EMPTY
} StatusCode;

typedef struct {
    char command[24];
    char keys[MAX_ARGS][16];
    char vals[MAX_ARGS][MAX_TOKEN];
    int argc;
} Parsed;

typedef struct {
    char id[24];
    char side[8];
    char kind[12];
    char status[8];
    int x;
    int y;
    int hp;
    int atk;
    int range;
} Unit;

typedef struct {
    int64_t score;
    int kills;
    int64_t damage;
} SideTotal;

typedef struct {
    int initialized;
    int width;
    int height;
    Unit units[MAX_UNITS];
    int count;
    SideTotal totals[2];
} Registry;

typedef struct {
    Registry *entries;
    int count;
    int capacity;
} Journal;

typedef struct {
    Registry *reg;
    Journal *journal;
} OpsContext;

typedef struct {
    int total;
    int active;
    int dead;
    int avg_hp;
    int median_hp;
    int p90_hp;
    int outliers;
} Stats;

StatusCode lex_parse_line(const char *line, Parsed *out);
const char *lex_get(const Parsed *parsed, const char *key);
bool lex_has(const Parsed *parsed, const char *key);
bool lex_only(const Parsed *parsed, const char *const *allowed, int count);
StatusCode lex_int(const Parsed *parsed, const char *key, int *out,
                   bool required, int fallback, int low, int high);

bool dom_valid_side(const char *side);
bool dom_valid_kind(const char *kind);
bool dom_valid_status(const char *status);
int dom_move_limit(const char *kind);
int dom_manhattan(int ax, int ay, int bx, int by);
int dom_damage(const Unit *attacker, int distance);
StatusCode dom_build_unit(const Parsed *parsed, Unit *out);
void dom_render(const Unit *unit, char *out, size_t cap);

void reg_initialize(Registry *reg, int width, int height);
void reg_add(Registry *reg, const Unit *unit);
Unit *reg_get(Registry *reg, const char *id);
bool reg_full(const Registry *reg);
int reg_side_index(const char *side);
Unit *reg_occupant_at(Registry *reg, int x, int y, const char *exclude);
int reg_active_count(const Registry *reg, const char *side);

bool jrn_init(Journal *journal, int capacity);
void jrn_reset(Journal *journal);
int jrn_count(const Journal *journal);
void jrn_record(Journal *journal, const Registry *reg);
bool jrn_rollback(Journal *journal, Registry *reg, int steps);
void jrn_free(Journal *journal);

StatusCode ops_handle(OpsContext *ctx, const Parsed *parsed, char *out, size_t cap);

StatusCode srch_units_report(Registry *reg, const Parsed *parsed,
                             char out[][LINE_CAP], int cap, int *line_count);
StatusCode srch_leaderboard(Registry *reg, const Parsed *parsed,
                            char out[][LINE_CAP], int cap, int *line_count);

void met_compute(const Unit *units, int count, Stats *out);
const char *met_top_side(const Registry *reg);
StatusCode met_stats_report(Registry *reg, const Parsed *parsed,
                            char out[][LINE_CAP], int cap, int *line_count);
StatusCode met_dispatch_report(Registry *reg, const Parsed *parsed,
                               char out[][LINE_CAP], int cap, int *line_count);

const char *status_text(StatusCode status);

#endif
