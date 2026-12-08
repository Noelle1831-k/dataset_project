#ifndef WAR_FRONT_COMMON_H
#define WAR_FRONT_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define WF_MAX_UNITS 4096
#define WF_MAX_STAT 10000
#define WF_MAX_ID 8
#define WF_HISTORY_LIMIT 64
#define WF_MAX_TOKEN 64
#define WF_MAX_TOKENS 64

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char uid[WF_MAX_ID + 1];
    char kind[12];
    char front[8];
    char status[12];
    int64_t strength;
    int64_t supply;
} Unit;

typedef struct {
    Unit *units;
    int64_t count;
    int64_t registered;
    int64_t destroyed;
} Snapshot;

typedef struct {
    Unit *units;
    int64_t count;
    int64_t capacity;
    int64_t registered;
    int64_t destroyed;
} Registry;

typedef struct {
    Snapshot slots[WF_HISTORY_LIMIT];
    int count;
} Journal;

typedef struct {
    char items[WF_MAX_TOKENS][WF_MAX_TOKEN];
    int count;
} TokenList;

typedef struct {
    bool has_id;
    bool has_kind;
    bool has_front;
    bool has_status;
    bool has_min;
    bool has_max;
    char id[WF_MAX_ID + 1];
    char kind[12];
    char front[8];
    char status[12];
    int64_t min_power;
    int64_t max_power;
} Criteria;

typedef struct {
    int64_t units;
    int64_t deployed;
    int64_t reserve;
    int64_t destroyed;
    int64_t fronts;
    int64_t total_power;
    int64_t mean_power;
    int64_t median_power;
    int64_t max_power;
} Stats;

int lex_tokenize(const char *line, TokenList *list);
bool lex_uint(const char *token, int64_t low, int64_t high, int64_t *out,
              const char **err);
bool lex_id(const char *token, char *out, size_t cap, const char **err);
bool lex_front(const char *token, char *out, size_t cap, const char **err);
bool lex_kind(const char *token, char *out, size_t cap, const char **err);

extern const char *const DOM_RESERVE;
extern const char *const DOM_DEPLOYED;
extern const char *const DOM_DESTROYED;
extern const char *const DOM_NO_FRONT;

bool dom_valid_kind(const char *kind);
bool dom_valid_status(const char *status);
int64_t dom_kind_bonus(const char *kind);
int64_t dom_move_cost(const char *kind);
int64_t dom_power(const Unit *unit);
Unit dom_build(const char *uid, const char *kind, int64_t strength,
               int64_t supply);
bool dom_is_live(const Unit *unit);
void dom_damage(Unit *unit, int64_t damage, int64_t drain);

void reg_init(Registry *reg);
void reg_free(Registry *reg);
Unit *reg_find(Registry *reg, const char *uid);
const Unit *reg_find_const(const Registry *reg, const char *uid);
bool reg_add(Registry *reg, const Unit *unit);
void reg_note_destroyed(Registry *reg);
int reg_record_snapshot(const Registry *reg, Snapshot *snap);
void reg_restore(Registry *reg, Snapshot *snap);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
int jrn_record(Journal *journal, const Registry *reg);
bool jrn_rollback(Journal *journal, Registry *reg);
int jrn_depth(const Journal *journal);

const char *ops_register(Registry *reg, Journal *journal,
                         const char *const *args, int nargs, char *out,
                         size_t out_cap);
const char *ops_mobilize(Registry *reg, Journal *journal,
                         const char *const *args, int nargs, char *out,
                         size_t out_cap);
const char *ops_engage(Registry *reg, Journal *journal,
                       const char *const *args, int nargs, char *out,
                       size_t out_cap);

const char *srch_criteria(const TokenList *list, int start, Criteria *crit);
bool srch_matches(const Unit *unit, const Criteria *crit);
int srch_filter(const Registry *reg, const Criteria *crit, Unit *rows,
                int max_rows);
int srch_top(const Registry *reg, int64_t count, Unit *rows, int max_rows);

void met_compute(const Registry *reg, Stats *stats);
void met_render_stats(const Stats *stats, char *out, size_t cap);
void met_render_unit(const Unit *unit, char *out, size_t cap);
void met_render_rank(int64_t index, const Unit *unit, char *out, size_t cap);

#endif
