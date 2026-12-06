#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 16
#define MAX_TOKEN_LEN 64
#define AMMO_MAX 30
#define MAX_TIER 5
#define MAX_SOLDIERS 20
#define MAX_ENEMIES 400
#define HISTORY_CAP 64

typedef struct {
    int id;
    int hp;
    int ammo;
    int tier;
    int score;
    int shots;
    int kills;
} Soldier;

typedef struct {
    int id;
    int hp;
    int maxhp;
    int threat;
    int armor;
    int alive;
} Enemy;

typedef struct {
    bool inited;
    int funds;
    Soldier soldiers[MAX_SOLDIERS];
    int soldier_count;
    Enemy enemies[MAX_ENEMIES];
    int enemy_count;
} World;

typedef struct {
    int funds;
    Soldier soldiers[MAX_SOLDIERS];
    int soldier_count;
    Enemy enemies[MAX_ENEMIES];
    int enemy_count;
} Snapshot;

typedef struct {
    Snapshot *slots;
    int depth;
    int cap;
} History;

typedef struct {
    char items[MAX_TOKENS][MAX_TOKEN_LEN];
    int count;
} Tokens;

void tokenize(const char *line, Tokens *tokens);
void cmd_name(const Tokens *tokens, char *out, int cap);
bool parse_int(const char *tok, int *out);
bool arg_int(const Tokens *tokens, int idx, int *out);
bool in_range(int value, int low, int high);
bool has_args(const Tokens *tokens, int count);
char *make_msg(const char *fmt, ...);
char *err_msg(const char *code);
char *str_append(char *base, const char *extra);

void world_init(World *w, int n, int funds);
void world_reset(World *w);
Soldier *find_soldier(World *w, int sid);
Enemy *find_enemy(World *w, int eid);
int living_count(const World *w);
int squad_kills(const World *w);
int squad_score(const World *w);
void take_snapshot(const World *w, Snapshot *snap);
void restore_snapshot(World *w, const Snapshot *snap);

char *cmd_spawn(World *w, const Tokens *tokens);
char *cmd_engage(World *w, const Tokens *tokens);
char *cmd_reload(World *w, const Tokens *tokens);
char *cmd_upgrade(World *w, const Tokens *tokens);

void history_init(History *h);
void history_free(History *h);
void history_push(History *h, const World *w);
void history_pop(History *h);
void history_clear(History *h);
char *history_undo(World *w, History *h);

int rank_soldiers(const World *w, int k, Soldier *out);
int sort_contacts(Enemy *arr, int n);
char *rank_report(const World *w, int k);

char *soldier_report(World *w, int sid);
char *enemy_report(World *w, int eid);
char *list_report(World *w);
char *state_report(World *w);
char *query_dispatch(World *w, const Tokens *tokens);

int mean_of(const int *values, int n);
int median_of(int *values, int n);
int max_of(const int *values, int n);
char *stats_report(const World *w);

char *handle_init(World *w, History *h, const Tokens *tokens);
char *handle_mutation(World *w, History *h, const Tokens *tokens);
char *process_tokens(World *w, History *h, const Tokens *tokens);

#endif
