#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENEMIES 64
#define MAX_HISTORY 64
#define MAX_TICKS 50
#define MAX_HP 1000
#define MAX_AMMO 999
#define MAX_ARMOR 500
#define MAX_ENEMY_HP 9999
#define MAX_THREAT 999
#define MAX_ID 9
#define MAX_NAME 10
#define MAX_STATUS 8
#define MAX_LABEL 16
#define MAX_TOKEN 48
#define MAX_TOKENS 16
#define OUT_MAX 8192

typedef struct {
    char tokens[MAX_TOKENS][MAX_TOKEN];
    int count;
} Tokens;

typedef struct {
    char name[MAX_NAME];
    int power;
    int cost;
    int reward;
} WeaponInfo;

typedef struct {
    char name[MAX_NAME];
    int weak;
    int reward;
} TypeInfo;

typedef struct {
    char id[MAX_ID];
    char etype[MAX_NAME];
    int hp;
    int max_hp;
    int threat;
    int alive;
    int spawned;
    int order;
} Enemy;

typedef struct {
    char label[MAX_LABEL];
    int hp;
    int max_hp;
    int ammo;
    int ammo_cap;
    int armor;
    char weapon[MAX_NAME];
    int cover;
    int tick;
    int score;
    int kills;
    int shots;
    char status[MAX_STATUS];
    Enemy enemies[MAX_ENEMIES];
    int enemy_count;
} Snapshot;

typedef struct {
    int init;
    int hp;
    int max_hp;
    int ammo;
    int ammo_cap;
    int armor;
    char weapon[MAX_NAME];
    int cover;
    int tick;
    int score;
    int kills;
    int shots;
    char status[MAX_STATUS];
    Enemy enemies[MAX_ENEMIES];
    int enemy_count;
    Snapshot history[MAX_HISTORY];
    int history_count;
} App;

extern const WeaponInfo WEAPON_TABLE[3];
extern const TypeInfo TYPE_TABLE[4];

int tokenize(const char *line, Tokens *tokens);
void token_upper(const char *src, char *dst, int size);
int parse_int(const char *tok, long long *value);
int parse_range(const char *tok, int low, int high, int *value);
int valid_id(const char *tok);

const WeaponInfo *find_weapon(const char *name);
const TypeInfo *find_type(const char *name);
Enemy *find_enemy(App *app, const char *id);
int find_index(App *app, const char *id);
int alive_count(const App *app);
int dead_count(const App *app);
int total_threat(const App *app);
int can_spawn(const App *app);
void copy_state(const App *app, Snapshot *snap);
void restore_state(App *app, const Snapshot *snap);

void push_history(App *app, const char *label);
void cmd_undo(App *app, Tokens *args, char *out);

void cmd_init(App *app, Tokens *args, char *out);
void cmd_spawn(App *app, Tokens *args, char *out);
void cmd_engage(App *app, Tokens *args, char *out);
void cmd_cover(App *app, Tokens *args, char *out);
void cmd_step(App *app, Tokens *args, char *out);
void cmd_despawn(App *app, Tokens *args, char *out);

int match_filters(const Enemy *enemy, const char *mode, const char *etype,
                  int low, int high);
void cmd_list(App *app, Tokens *args, char *out);
void cmd_query(App *app, Tokens *args, char *out);

void cmd_rank(App *app, Tokens *args, char *out);

void cmd_stats(App *app, Tokens *args, char *out);

void dispatch(App *app, const char *cmd, Tokens *args, char *out);

#endif
