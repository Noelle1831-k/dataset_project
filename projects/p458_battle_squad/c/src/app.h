#ifndef P458_APP_H
#define P458_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROSTER_CAP 32
#define SQUAD_CAP 5
#define HISTORY_CAP 4096
#define MAX_TOKENS 8
#define MAX_TOKEN_LEN 128
#define MAX_LINE_LEN 4096

enum RoleKind {
    ROLE_TANK = 0,
    ROLE_DPS = 1,
    ROLE_SUPPORT = 2
};

enum HistoryKind {
    HISTORY_RECRUIT = 1,
    HISTORY_DISMISS = 2,
    HISTORY_DEPLOY = 3
};

typedef struct Unit {
    int uid;
    int role;
    int power;
    int armor;
    int hp;
    int deployed;
} Unit;

typedef struct State {
    Unit units[ROSTER_CAP];
    int count;
} State;

typedef struct HistoryEntry {
    int kind;
    int uid;
    int role;
    int power;
    int armor;
    int hp;
    int deployed;
} HistoryEntry;

typedef struct History {
    HistoryEntry entries[HISTORY_CAP];
    int count;
} History;

typedef struct BattleResult {
    int valid;
    int win;
    int rounds;
    int remaining;
} BattleResult;

int parser_split(char *line, char tokens[][MAX_TOKEN_LEN]);
int parser_parse_int(const char *token, int low, int high, int *value);
int parser_parse_role(const char *token, int *role);
const char *parser_role_name(int role);
void parser_command(const char *token, char *out);
int parser_is_all(const char *token);

void store_init(State *state);
Unit *store_find(State *state, int uid);
int store_add(State *state, const Unit *unit);
int store_remove(State *state, int uid, Unit *removed);
Unit *store_restore(State *state, const Unit *unit);
int store_deployed_count(const State *state);

void mutation_init(State *state);
const char *mutation_recruit(State *state, int uid, int role, int power, int armor, int hp,
                             Unit *created);
const char *mutation_dismiss(State *state, int uid, Unit *snapshot);
const char *mutation_deploy(State *state, int uid, int *active);

void history_clear(History *history);
void history_record_recruit(History *history, int uid);
void history_record_dismiss(History *history, const Unit *unit);
void history_record_deploy(History *history, int uid);
int history_undo(History *history, State *state, int *kind, int *uid);
const char *history_kind_name(int kind);

int query_filtered(State *state, int role, int use_role, int min_power,
                   Unit **result, int capacity);
int query_deployed(State *state, Unit **result, int capacity);
int query_count_role(State *state, int role);

int ranking_score(const Unit *unit);
int ranking_rows(State *state, int limit, int role, int use_role, int min_power,
                 Unit **result, int capacity);

void analytics_stats(State *state, char *out, int capacity);
BattleResult analytics_battle(State *state, int enemy_power, int enemy_armor, int enemy_hp);

#endif
