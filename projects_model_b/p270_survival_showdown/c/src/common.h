#ifndef SHOWDOWN_COMMON_H
#define SHOWDOWN_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define HP_CAP 200
#define AMMO_CAP 300
#define ARMOR_CAP 100
#define ENEMY_CAP 120
#define MAX_SECTOR 9
#define MAX_SNAPSHOTS 1100
#define LEX_MAX_TOKENS 12
#define LEX_KEY_MAX 32
#define LEX_VALUE_MAX 128
#define LEX_COMMAND_MAX 24
#define SEARCH_LINES 52
#define SEARCH_LINE_MAX 512

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_STATE,
    ST_CAP,
    ST_DUP_ID,
    ST_INACTIVE,
    ST_RANGE,
    ST_AMMO,
    ST_SCORE,
    ST_SYNTAX
} StatusCode;

typedef struct {
    char key[LEX_KEY_MAX];
    char value[LEX_VALUE_MAX];
} Token;

typedef struct {
    char command[LEX_COMMAND_MAX];
    Token tokens[LEX_MAX_TOKENS];
    int token_count;
    char error[16];
    bool blank;
} Lexed;

typedef struct {
    int cost;
    int multiplier;
    int reach;
} Weapon;

typedef struct {
    int hp;
    int ammo;
    int armor;
    int sector;
    int base_wave;
} Player;

typedef struct {
    char ident[16];
    char kind[12];
    int hp;
    int max_hp;
    int threat;
    int sector;
    bool active;
    int spawned_tick;
} Enemy;

typedef struct {
    Enemy items[ENEMY_CAP];
    int count;
    int active;
} Registry;

typedef struct {
    Player player;
    Enemy enemies[ENEMY_CAP];
    int enemy_count;
    int64_t score;
    int kills;
    int tick;
} Snapshot;

typedef struct {
    Snapshot *items;
    int len;
} Journal;

typedef struct {
    bool initialized;
    Player player;
    Registry registry;
    Journal journal;
    int64_t score;
    int kills;
    int tick;
} Engine;

typedef struct {
    const char *error;
    int line_count;
    char lines[SEARCH_LINES][SEARCH_LINE_MAX];
} SearchResult;

void lex_tokenize(const char *line, Lexed *out);
const char *lex_get(const Lexed *lexed, const char *key);
const char *lex_keys(const Lexed *lexed, const char **required, int required_n,
                     const char **optional, int optional_n);
bool lex_int(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_ident(const char *text);
bool lex_choice(const char *text, const char *const *allowed, int allowed_n);

bool dom_kind_ok(const char *kind);
bool dom_weapon_ok(const char *weapon);
bool dom_supply_ok(const char *kind);
const Weapon *dom_weapon(const char *key);
int dom_supply_price(const char *kind);
const char *dom_supply_field(const char *kind, int *cap);
Player dom_build_player(int hp, int ammo, int armor, int sector, int wave);
Enemy dom_build_enemy(const char *ident, const char *kind, int hp, int threat,
                      int sector, int tick);
bool dom_alive(const Player *player);
const char *dom_enemy_state(const Enemy *enemy);
int dom_current_wave(const Player *player, int kills);

void reg_clear(Registry *registry);
const char *reg_add(Registry *registry, const Enemy *enemy);
Enemy *reg_get(Registry *registry, const char *ident);
int reg_total(const Registry *registry);
int reg_active(const Registry *registry);
int reg_down(const Registry *registry);
int reg_snapshot(const Registry *registry, Enemy *out);
void reg_restore(Registry *registry, const Enemy *enemies, int count);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_reset(Journal *journal);
const char *jrn_record(Journal *journal, const Snapshot *state);
bool jrn_rollback(Journal *journal, int steps, Snapshot *out);

int64_t met_mean(const int *values, int count);
int met_median(const int *sorted_values, int count);
int met_percentile(const int *sorted_values, int count, int percent);
void met_state(char *out, size_t cap, const Player *player, int64_t score,
               int kills, int wave, int tick, const Registry *registry);
void met_summary(char *out, size_t cap, const Player *player,
                 const Registry *registry, int64_t score, int kills, int tick);
void met_filter_header(char *out, size_t cap, int matches, int returned,
                       int total);
void met_enemy(char *out, size_t cap, const Enemy *enemy);

bool srch_build(const Registry *registry, const Lexed *lexed, SearchResult *result);

void ops_boot(Engine *engine);
void ops_shutdown(Engine *engine);
void ops_handle(Engine *engine, const char *command, const Lexed *lexed);

#endif
