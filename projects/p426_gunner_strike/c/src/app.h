#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENEMIES 12
#define MAX_HISTORY 20
#define X_LIMIT 500
#define MAX_TOKENS 8
#define MAX_ID 16
#define OUT_CAP 2048

typedef struct {
    char id[MAX_ID];
    int hp;
    int maxhp;
    int armor;
    int reward;
    int alive;
} Enemy;

typedef struct {
    int init;
    int hp;
    int maxhp;
    int ammo;
    int score;
    int tick;
    int x;
    int kills;
    int combo;
    int best;
    int power;
    int armor_rank;
    int ammo_up;
    Enemy enemies[MAX_ENEMIES];
    int enemy_count;
} Snapshot;

typedef struct {
    int init;
    int hp;
    int maxhp;
    int ammo;
    int score;
    int tick;
    int x;
    int kills;
    int combo;
    int best;
    int power;
    int armor_rank;
    int ammo_up;
    Enemy enemies[MAX_ENEMIES];
    int enemy_count;
    Snapshot history[MAX_HISTORY];
    int history_count;
} Game;

int parse_int(const char *text, int *out);
int parse_id(const char *text, char *out, int cap);
int weapon_lookup(const char *name, int *cost, int *base);
int ability_index(const char *name);
int upgrade_cost(int ability, int rank);
int tokenize_line(char *work, char **tokens, int cap);

void state_new(Game *game);
void state_reset(Game *game, int hp, int ammo);
int find_enemy(const Game *game, const char *id);
int add_enemy(Game *game, const char *id, int hp, int armor, int reward);
int roster_size(const Game *game);
int alive_count(const Game *game);

void cmd_init(Game *game, char **args, int argc, char *out, int cap);
void cmd_spawn(Game *game, char **args, int argc, char *out, int cap);
void cmd_fire(Game *game, char **args, int argc, char *out, int cap);
void cmd_move(Game *game, char **args, int argc, char *out, int cap);
void cmd_upgrade(Game *game, char **args, int argc, char *out, int cap);

void history_push(Game *game);
int history_depth(const Game *game);
void cmd_undo(Game *game, int argc, char *out, int cap);

void cmd_state(const Game *game, char *out, int cap);
int select_enemies(const Game *game, const char *mode, Enemy *out, int cap);

int enemy_less(const Enemy *left, const Enemy *right);
void ordered_enemies(const Game *game, Enemy *out, int *count);
void cmd_rank(const Game *game, char **args, int argc, char *out, int cap);

int mean_hp(const Game *game);
int health_percent(const Game *game);
void cmd_stats(const Game *game, char *out, int cap);

#endif
