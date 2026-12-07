#ifndef TOWN_COMMON_H
#define TOWN_COMMON_H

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

#define TOWN_MAX_BUILDINGS 256
#define TOWN_JOURNAL_LIMIT 64
#define TOWN_MAX_PAIRS 32
#define TOWN_MAX_TOKENS 32
#define TOWN_ID_SIZE 16
#define TOWN_TYPE_SIZE 12
#define TOWN_OUT_SIZE 32768
#define TOWN_GRID 20
#define TOWN_MAX_TIER 3

typedef int64_t i64;
typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct { i64 gold; i64 mana; i64 wood; } Cost;
typedef struct { i64 gold; i64 mana; i64 wood; i64 joy; } Rates;
typedef struct {
    char id[TOWN_ID_SIZE];
    char type[TOWN_TYPE_SIZE];
    i64 tier;
    i64 x;
    i64 y;
    i64 built_tick;
    i64 invested_gold;
    i64 invested_mana;
    i64 invested_wood;
} Building;

typedef struct {
    i64 tick;
    i64 gold;
    i64 mana;
    i64 wood;
    i64 population;
    i64 happiness;
} TownState;

typedef struct {
    Building items[TOWN_MAX_BUILDINGS];
    int count;
} Registry;

typedef struct {
    char operation[16];
    TownState state;
    Building buildings[TOWN_MAX_BUILDINGS];
    int count;
} Snapshot;

typedef struct {
    Snapshot records[TOWN_JOURNAL_LIMIT];
    int length;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
    TownState state;
    bool ready;
} Engine;

typedef struct {
    char command[24];
    char *tokens[TOWN_MAX_TOKENS];
    int token_count;
} Line;

typedef struct {
    char keys[TOWN_MAX_PAIRS][16];
    char values[TOWN_MAX_PAIRS][32];
    int count;
} Pairs;

typedef struct {
    char text[TOWN_OUT_SIZE];
    size_t length;
} Out;

void out_init(Out *out);
void out_add(Out *out, const char *format, ...);
const char *pairs_get(const Pairs *pairs, const char *name);
bool lex_split(char *raw, Line *line);
bool lex_pairs(const Line *line, Pairs *pairs);
bool lex_int(const char *text, i64 *value);
bool lex_id(const char *text, char *out, size_t capacity);
bool lex_type(const char *text, char *out, size_t capacity);
void lex_lower(const char *text, char *out, size_t capacity);
bool lex_extra(const Pairs *pairs, const char *const *allowed, int count, Out *out);

const char *dom_type_name(int index);
int dom_type_index(const char *type);
Cost dom_build_cost(const char *type, i64 tier);
Cost dom_upgrade_cost(const char *type, i64 tier);
Building dom_make_building(const char *id, const char *type, i64 tier, i64 x, i64 y,
                           i64 tick, Cost cost);
i64 dom_value(const Building *item);
Rates dom_rates(const Building *item);
void dom_upkeep(const Building *item, i64 *gold, i64 *mana);
i64 dom_capacity(const Registry *registry);
i64 dom_prosperity(const TownState *state, const Registry *registry);

void reg_reset(Registry *registry);
bool reg_add(Registry *registry, Building item);
bool reg_remove(Registry *registry, const char *id);
Building *reg_find(Registry *registry, const char *id);
bool reg_occupied(const Registry *registry, i64 x, i64 y);
int reg_count(const Registry *registry);
void reg_all(const Registry *registry, Building *rows, int *count);
void reg_restore(Registry *registry, const Building *rows, int count);

void jrn_clear(Journal *journal);
void jrn_capture(Journal *journal, const char *operation, const TownState *state,
                 const Registry *registry);
bool jrn_undo(Journal *journal, i64 steps, Snapshot *snapshot);

void ops_reset(Engine *engine, const Pairs *pairs, Out *out);
void ops_build(Engine *engine, const Pairs *pairs, Out *out);
void ops_upgrade(Engine *engine, const Pairs *pairs, Out *out);
void ops_demolish(Engine *engine, const Pairs *pairs, Out *out);
void ops_step(Engine *engine, const Pairs *pairs, Out *out);
void ops_undo(Engine *engine, const Pairs *pairs, Out *out);

int srch_filtered(const Registry *registry, const char *type, i64 tier, Building *rows);
void srch_order(Building *rows, int count, const char *key, bool descending);
int srch_leaderboard(const Registry *registry, i64 limit, Building *rows);

void met_summary(const Engine *engine, Out *out);
void met_inspect(const Building *item, Out *out);
void met_list_row(i64 position, const Building *item, Out *out);
void met_rank_row(i64 position, const Building *item, Out *out);
void met_statistics(const Registry *registry, Out *out);

#endif
