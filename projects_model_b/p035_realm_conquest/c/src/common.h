#ifndef REALM_CONQUEST_COMMON_H
#define REALM_CONQUEST_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define NAME_CAP 17
#define TERRAIN_CAP 8
#define STATUS_CAP 12
#define TOKEN_CAP 64
#define KEY_CAP 24
#define MAX_TOKENS 16
#define MAX_PAIRS 16
#define MAX_REALMS 8
#define MAX_ARMIES_PER_REALM 8
#define MAX_ARMIES 64
#define MAX_INT 1000000
#define MAX_RECRUIT 20000

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef enum {
    TERRAIN_PLAIN = 0,
    TERRAIN_FOREST,
    TERRAIN_HILLS,
    TERRAIN_MARSH
} Terrain;

typedef enum {
    REALM_ACTIVE = 0,
    REALM_CONQUERED
} RealmStatus;

typedef enum {
    ARMY_HOME = 0,
    ARMY_DESTROYED
} ArmyStatus;

typedef struct {
    char key[KEY_CAP];
    char value[TOKEN_CAP];
} Pair;

typedef struct {
    char name[NAME_CAP];
    int64_t gold;
    int64_t food;
    int64_t garrison;
    char terrain[TERRAIN_CAP];
    int64_t conquered;
    char status[STATUS_CAP];
} Realm;

typedef struct {
    char ident[NAME_CAP];
    char realm[NAME_CAP];
    int64_t troops;
    char terrain[TERRAIN_CAP];
    char status[STATUS_CAP];
} Army;

typedef struct {
    Realm realms[MAX_REALMS];
    int realm_count;
    Army armies[MAX_ARMIES];
    int army_count;
} Registry;

typedef struct {
    bool victory;
    int64_t attack;
    int64_t defense;
    int64_t losses;
    int64_t survivors;
    int64_t loot_gold;
    int64_t loot_food;
    int64_t defender_losses;
} Battle;

typedef struct {
    int64_t step;
    Registry state;
} Revision;

typedef struct {
    Revision *items;
    int count;
    int capacity;
} Journal;

int lex_tokenize(const char *line, char parts[][TOKEN_CAP], int cap);
int lex_parse_pairs(char parts[][TOKEN_CAP], int count, Pair *args, int cap);
int lex_find(const Pair *args, int count, const char *key);
int lex_accept(const Pair *args, int count, const char *const *allowed, int nallowed,
               const char *const *required, int nrequired);
bool lex_parse_int(const char *value, int64_t *out);
bool lex_name(const char *value);
bool lex_terrain(const char *value);
bool lex_sort(const char *value);
bool lex_status(const char *value);

Realm dom_build_realm(const char *name, int64_t gold, int64_t food,
                      int64_t garrison, const char *terrain);
Army dom_build_army(const char *ident, const char *realm, int64_t troops,
                    const char *terrain);
int64_t dom_attack_power(int64_t troops, const char *training, const char *target);
int64_t dom_defense_power(int64_t garrison, const char *terrain);
Battle dom_resolve_battle(const Army *army, const Realm *defender);
int64_t dom_realm_score(const Realm *realm, int64_t living);

void reg_clear(Registry *reg);
Realm *reg_find_realm(Registry *reg, const char *name);
const Realm *reg_find_realm_const(const Registry *reg, const char *name);
Army *reg_find_army(Registry *reg, const char *ident);
int reg_count_armies(const Registry *reg, const char *name);
int64_t reg_living_troops(const Registry *reg, const char *name);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
int64_t jrn_current_step(const Journal *journal);
bool jrn_record(Journal *journal, int64_t step, const Registry *registry);
StatusCode jrn_restore(Journal *journal, int64_t step, Registry *out);

void ops_init_realm(Registry *reg, Journal *journal, const Pair *args,
                    int nargs, char *out, size_t cap);
void ops_recruit(Registry *reg, Journal *journal, const Pair *args,
                 int nargs, char *out, size_t cap);
void ops_march(Registry *reg, Journal *journal, const Pair *args,
               int nargs, char *out, size_t cap);
void ops_rollback(Registry *reg, Journal *journal, const Pair *args,
                  int nargs, char *out, size_t cap);

void srch_select(const Registry *reg, const Pair *args, int nargs,
                 char *out, size_t cap);
void met_report(const Registry *reg, const Pair *args, int nargs,
                char *out, size_t cap);

#endif
