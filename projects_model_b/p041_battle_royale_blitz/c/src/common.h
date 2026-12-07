#ifndef BATTLE_ROYALE_COMMON_H
#define BATTLE_ROYALE_COMMON_H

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

#define MAX_LINE 1024
#define MAX_TOKEN 80
#define MAX_ARGS 12
#define MAX_KEY 20
#define MAX_VALUE 48
#define MAX_PLAYERS 96
#define MAX_HISTORY 256
#define OUT_MAX 128
#define OUT_WIDTH 256
#define ID_MAX 16
#define TEAM_MAX 8
#define WEAPON_MAX 8

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_STATE,
    ST_DUP,
    ST_DEAD,
    ST_TEAM,
    ST_RANGE,
    ST_FULL,
    ST_ZONE
} StatusCode;

typedef struct {
    char key[MAX_KEY];
    char value[MAX_VALUE];
} Arg;

typedef struct {
    bool blank;
    char name[16];
    int argc;
    Arg args[MAX_ARGS];
} Command;

typedef struct {
    int count;
    char lines[OUT_MAX][OUT_WIDTH];
} Output;

typedef struct {
    char id[ID_MAX];
    char team[TEAM_MAX];
    char weapon[WEAPON_MAX];
    int64_t hp;
    int64_t armor;
    int64_t x;
    int64_t y;
    int64_t kits;
    int64_t kills;
    int64_t deaths;
} Player;

typedef struct {
    int64_t tick;
    int64_t size;
    int64_t radius;
    int count;
    Player players[MAX_PLAYERS];
} Snapshot;

typedef struct {
    Player players[MAX_PLAYERS];
    int count;
} Registry;

typedef struct {
    Snapshot states[MAX_HISTORY];
    int count;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
    int64_t tick;
    int64_t size;
    int64_t radius;
    bool initialized;
} Engine;

const char *st_text(StatusCode status);
void out_reset(Output *out);
void out_add(Output *out, const char *format, ...);

StatusCode lex_parse(const char *raw, Command *command);
bool lex_has(const Command *command, const char *key);
StatusCode lex_int(const Command *command, const char *key, bool required,
                   int64_t fallback, int64_t *value);
StatusCode lex_text(const Command *command, const char *key, bool required,
                    const char *fallback, const char **value);
StatusCode lex_ensure(const Command *command, const char *const *allowed);

bool dom_valid_id(const char *id);
bool dom_weapon(const char *name, int *range, int *damage);
bool dom_valid_team(const char *name);
bool dom_alive(const Player *player);
const char *dom_status(const Player *player);
bool dom_in_zone(const Player *player, int64_t radius);
int64_t dom_score(const Player *player, int64_t radius);
int64_t dom_distance(const Player *left, const Player *right);
StatusCode dom_build_player(const Command *command, int64_t size, Player *player);

void reg_reset(Registry *registry);
StatusCode reg_add(Registry *registry, const Player *player);
Player *reg_find(Registry *registry, const char *id);
bool reg_remove(Registry *registry, const char *id);
void reg_replace(Registry *registry, const Player *players, int count);
int reg_alive_count(const Registry *registry);
int reg_dead_count(const Registry *registry);
int64_t reg_total_kills(const Registry *registry);

void jrn_clear(Journal *journal);
StatusCode jrn_record(Journal *journal, const Snapshot *state);
int jrn_count(const Journal *journal);
StatusCode jrn_rewind(Journal *journal, int64_t steps, Snapshot *out);

StatusCode srch_filter(const Registry *registry, const Command *command,
                       int64_t radius, const Player *rows[], int *count);
StatusCode srch_top(const Registry *registry, const Command *command,
                    int64_t radius, const Player *rows[], int *count);

int met_player_line(const Player *player, int64_t radius, char *buffer, size_t size);
int met_stats_line(const Registry *registry, int64_t tick, int64_t radius,
                   char *buffer, size_t size);

StatusCode ops_init(Engine *engine, const Command *command, Output *out);
StatusCode ops_register(Engine *engine, const Command *command, Output *out);
StatusCode ops_act(Engine *engine, const Command *command, Output *out);
StatusCode ops_zone(Engine *engine, const Command *command, Output *out);
StatusCode ops_rollback(Engine *engine, const Command *command, Output *out);
StatusCode ops_query(Engine *engine, const Command *command, Output *out);

#endif
