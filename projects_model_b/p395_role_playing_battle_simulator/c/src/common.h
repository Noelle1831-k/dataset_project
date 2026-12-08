#ifndef BATTLE_COMMON_H
#define BATTLE_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_TOKENS 16
#define TOKEN_LEN 40
#define MAX_FIELDS 12
#define MAX_UNITS 64
#define MAX_FRAMES 64
#define MAX_LINES 128
#define LINE_LEN 768

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_SYNTAX, ST_BOUNDS,
               ST_DUPLICATE, ST_STATE, ST_POLICY, ST_TARGET, ST_UNKNOWN } StatusCode;

typedef struct { char uid[17]; char side; char role[16]; int64_t hp, max_hp, atk, defense, spd, energy, guard; } Unit;
typedef struct { char tokens[MAX_TOKENS][TOKEN_LEN]; int count; } TokenList;
typedef struct { char key[16]; char value[TOKEN_LEN]; } Field;
typedef struct { char command[16]; Field fields[MAX_FIELDS]; int count; } Lexed;
typedef struct { Unit items[MAX_UNITS]; int count; } Registry;
typedef struct { int64_t tick; Unit units[MAX_UNITS]; int count; } Snapshot;
typedef struct { Snapshot frames[MAX_FRAMES]; int count; } Journal;
typedef struct { char lines[MAX_LINES][LINE_LEN]; int count; } Output;

typedef struct {
    Registry registry;
    Journal journal;
    bool ready;
    char team_a[17], team_b[17];
    int64_t tick;
} Engine;

StatusCode lex_tokenize(const char *raw, TokenList *out);
StatusCode lex_decode(const TokenList *tokens, Lexed *out);
StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out);
const char *lex_get(const Lexed *line, const char *key);
StatusCode lex_require(const Lexed *line, const char *const *names, int count);
StatusCode lex_allow(const Lexed *line, const char *const *names, int count);
void out_add(Output *out, const char *line);

bool dom_valid_id(const char *text);
bool dom_known_role(const char *role);
bool dom_known_skill(const char *skill);
Unit dom_make_unit(const char *uid, char side, const char *role, int64_t hp, int64_t atk, int64_t defense, int64_t spd);
int64_t dom_role_bonus(const Unit *unit);
int64_t dom_power(const Unit *unit, const char *skill);
int64_t dom_damage(Unit *target, int64_t raw);
int64_t dom_heal(Unit *target, int64_t amount);
const char *dom_label(const Unit *unit);
void dom_copy_unit(Unit *dst, const Unit *src);

void reg_clear(Registry *registry);
StatusCode reg_add(Registry *registry, const Unit *unit);
Unit *reg_get(Registry *registry, const char *uid);
bool reg_remove(Registry *registry, const char *uid);
void reg_all(Registry *registry, Unit *out, int *count);
void reg_snapshot(Registry *registry, Snapshot *out);
void reg_restore(Registry *registry, const Snapshot *snapshot);
int reg_count(const Registry *registry);
int reg_active(const Registry *registry, char side);
int reg_count_side(const Registry *registry, char side);

void jrn_clear(Journal *journal);
void jrn_record(Journal *journal, int64_t tick, const Registry *registry);
bool jrn_undo(Journal *journal, Snapshot *out);
bool jrn_empty(const Journal *journal);
int jrn_depth(const Journal *journal);

StatusCode ops_init(Engine *engine, const char *first, const char *second, char *line, size_t size);
StatusCode ops_register(Engine *engine, const char *uid, char side, const char *role,
                        int64_t hp, int64_t atk, int64_t defense, int64_t spd, char *line, size_t size);
StatusCode ops_act(Engine *engine, const char *actor_id, const char *target_id, const char *skill, char *line, size_t size);
StatusCode ops_undo(Engine *engine, char *line, size_t size);
const char *ops_winner(const Engine *engine);
StatusCode ops_status(Engine *engine, Output *out);
StatusCode ops_units(Engine *engine, Output *out);

StatusCode srch_filter(const Unit *units, int count, char side, const char *role, Unit *out, int *out_count);
int64_t srch_value(const Unit *unit, const char *field);
StatusCode srch_rank(const Unit *units, int count, const char *field, int top, Unit *out, int *out_count);

typedef struct { int64_t units, hp_total, hp_mean, hp_median, hp_p90, energy_mean; } Aggregate;
StatusCode met_aggregate(const Unit *units, int count, Aggregate *out);
StatusCode met_report(const Unit *units, int count, const char *field, int top, Output *out);

#endif
