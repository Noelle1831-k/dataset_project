#ifndef ULTRA_BLASTER_COMMON_H
#define ULTRA_BLASTER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_ARGS 8
#define LEX_KEY_MAX 24
#define LEX_VALUE_MAX 64
#define REG_MAX 512

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_STATE,
    ST_EXISTS,
    ST_TARGET,
    ST_ENERGY,
    ST_CREDITS,
    ST_CAP,
    ST_UNDO,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char key[LEX_KEY_MAX];
    char value[LEX_VALUE_MAX];
} LexArg;

typedef struct {
    char command[16];
    int argc;
    LexArg args[LEX_MAX_ARGS];
} LexLine;

typedef struct {
    char callsign[16];
    char weapon[8];
    int64_t hull;
    int64_t shield;
    int64_t energy;
    int64_t credits;
    int64_t tick;
    int64_t score;
    bool gameover;
} World;

typedef struct {
    char id[16];
    int64_t hull;
    int64_t max_hull;
    int64_t threat;
    int64_t bounty;
} DomEnemy;

typedef struct {
    DomEnemy items[REG_MAX];
    int count;
} Registry;

typedef struct {
    World world;
    DomEnemy *enemies;
    int count;
} Snapshot;

typedef struct {
    Snapshot *items;
    int count;
    int capacity;
} Journal;

typedef struct {
    bool active;
    World world;
    Registry registry;
    Journal journal;
} Engine;

typedef struct {
    char filter[16];
    char sort[16];
    char order[8];
    int64_t limit;
} Query;

typedef struct {
    int64_t total;
    int64_t alive;
    int64_t destroyed;
    int64_t mean_hull;
    int64_t median_hull;
    int64_t p90_threat;
    int64_t max_threat;
    int64_t mean_bounty;
    int64_t outliers;
} Metrics;

int lex_tokenize(const char *line, LexLine *out);
int lex_int_arg(const LexLine *line, const char *key, int64_t fallback,
                int64_t low, int64_t high, int64_t *out);
int lex_choice_arg(const LexLine *line, const char *key, const char *fallback,
                   const char *const *allowed, int allowed_count, char *out);
int lex_string_arg(const LexLine *line, const char *key, const char *fallback,
                   char *out, size_t capacity);
const char *lex_extra_key(const LexLine *line, const char *const *allowed, int allowed_count);

int dom_valid_id(const char *text);
int64_t dom_weapon_factor(const char *weapon);
World dom_build_world(const char *callsign, const char *weapon, int64_t hull,
                      int64_t shield, int64_t energy, int64_t credits);
DomEnemy dom_build_enemy(const char *id, int64_t hull, int64_t threat, int64_t bounty);
const char *dom_state(const DomEnemy *enemy);
void dom_absorb(int64_t shield, int64_t hull, int64_t damage, int64_t *out_shield,
                int64_t *out_hull);

void reg_init(Registry *reg);
bool reg_add(Registry *reg, const DomEnemy *enemy);
DomEnemy *reg_get(Registry *reg, const char *id);
bool reg_contains(const Registry *reg, const char *id);
int reg_ordered(const Registry *reg, DomEnemy *out);
int64_t reg_size(const Registry *reg);
int64_t reg_alive(const Registry *reg);
void reg_restore(Registry *reg, const DomEnemy *items, int count);

void jrn_init(Journal *journal);
void jrn_clear(Journal *journal);
int jrn_record(Journal *journal, const World *world, const Registry *reg);
bool jrn_rollback(Journal *journal, int64_t count, World *world,
                  DomEnemy **enemies, int *out_count);
void jrn_free(Journal *journal);

void ops_init_engine(Engine *engine);
StatusCode ops_init(Engine *engine, const LexLine *line, char *out, size_t cap);
StatusCode ops_deploy(Engine *engine, const LexLine *line, char *out, size_t cap);
StatusCode ops_fire(Engine *engine, const LexLine *line, char *out, size_t cap);
StatusCode ops_boost(Engine *engine, const LexLine *line, char *out, size_t cap);
StatusCode ops_step(Engine *engine, const LexLine *line, char *out, size_t cap);
StatusCode ops_undo(Engine *engine, const LexLine *line, char *out, size_t cap);

StatusCode srch_parse(Query *query, const LexLine *line, char *out, size_t cap);
bool srch_accepts(const Query *query, const DomEnemy *enemy);
int srch_matches(const Query *query, const DomEnemy *enemies, int count, DomEnemy *out);
void srch_sort(const Query *query, DomEnemy *rows, int count);

void met_summarize(const DomEnemy *enemies, int count, Metrics *metrics);
void met_header(char *out, size_t cap, const World *world, const Metrics *metrics,
                int64_t matched, int64_t shown);
void met_row(char *out, size_t cap, const DomEnemy *enemy);

#endif
