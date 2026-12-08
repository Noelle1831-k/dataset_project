#ifndef SPACE_SHOOTER_COMMON_H
#define SPACE_SHOOTER_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ENEMIES 256
#define MAX_FIELDS 8
#define MAX_FIELD_KEY 24
#define MAX_FIELD_VALUE 64
#define JOURNAL_CAP 128
#define MAX_NAME 24
#define MAX_KIND 16

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    int64_t x, y, power, hull, shield;
    int64_t fuel, credits, score, kills;
} Ship;

typedef struct {
    char ident[MAX_NAME];
    char kind[MAX_KIND];
    int64_t x, y, hp, max_hp;
    char status[16];
} Enemy;

typedef struct {
    Ship ship;
    Enemy enemies[MAX_ENEMIES];
    int enemy_count;
    int spawned;
    bool initialized;
} Registry;

typedef struct {
    Registry state;
} Snapshot;

typedef struct {
    Snapshot items[JOURNAL_CAP];
    int start;
    int count;
} Journal;

typedef struct {
    char key[MAX_FIELD_KEY];
    char value[MAX_FIELD_VALUE];
} Field;

typedef struct {
    bool blank;
    bool syntax;
    char command[MAX_KIND];
    Field fields[MAX_FIELDS];
    int field_count;
} ParsedLine;

typedef struct {
    Registry *reg;
    Journal *jrn;
} OpsEngine;

bool lex_parse(const char *line, ParsedLine *out);
bool lex_int(const char *text, int64_t *value);
bool lex_word(const char *text, char *out, size_t size);
const char *lex_get(const ParsedLine *parsed, const char *key);
const char *lex_require(const ParsedLine *parsed, const char *const *required, int nreq,
                        const char *const *optional, int nopt);
void lex_lower(char *text);
const char *lex_bad(const char *code);

Ship dom_build_ship(int64_t power, int64_t hull, int64_t shield);
Enemy dom_build_enemy(const char *ident, const char *kind, int64_t x, int64_t y, int64_t hp);
bool dom_valid_kind(const char *kind);
bool dom_valid_status(const char *status);
int64_t dom_kind_rank(const char *kind);
void dom_kill_reward(const Enemy *enemy, int64_t *points, int64_t *credits);

void reg_reset(Registry *reg, const Ship *ship);
bool reg_add(Registry *reg, const Enemy *enemy);
Enemy *reg_find(Registry *reg, const char *ident);
int reg_active_count(const Registry *reg);
void reg_counters(const Registry *reg, int *active, int *destroyed);
void reg_copy(Registry *dst, const Registry *src);

void jrn_clear(Journal *jrn);
void jrn_record(Journal *jrn, const Registry *reg);
bool jrn_rollback(Journal *jrn, Registry *reg, int64_t steps);

void ops_init(OpsEngine *eng, const ParsedLine *parsed);
void ops_spawn(OpsEngine *eng, const ParsedLine *parsed);
void ops_fire(OpsEngine *eng, const ParsedLine *parsed);
void ops_move(OpsEngine *eng, const ParsedLine *parsed);
void ops_upgrade(OpsEngine *eng, const ParsedLine *parsed);
void ops_rollback(OpsEngine *eng, const ParsedLine *parsed);

void srch_enemies(const Registry *reg, const ParsedLine *parsed);
void srch_top(const Registry *reg, const ParsedLine *parsed);
void met_state(const Registry *reg);
void met_stats(const Registry *reg);
#endif
