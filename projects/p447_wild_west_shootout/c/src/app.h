#ifndef P447_APP_H
#define P447_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FIGHTERS 64
#define MAX_HISTORY 20
#define MAX_LINE 512
#define MAX_TOKENS 10
#define MAX_TOKEN 64
#define OUT_SIZE 8192

typedef struct {
    char name[16];
    int cost;
    int base_damage;
    int accuracy_bonus;
    int min_range;
    int max_range;
    int optimal_range;
} WeaponSpec;

typedef struct {
    int id;
    char role[12];
    int hp;
    int ammo;
    int power;
    int score;
} Fighter;

typedef struct {
    bool active;
    int capacity;
    char mode[8];
    Fighter fighters[MAX_FIGHTERS];
    int count;
    int shots;
    int hits;
    int misses;
    int kills;
    int civilian_hits;
} Game;

typedef struct {
    char label[16];
    Game game;
} Snapshot;

typedef struct {
    Snapshot snapshots[MAX_HISTORY];
    int depth;
} History;

int parse_int(const char *text, int *value);
int parse_bounded(const char *text, int low, int high, int *value);
int parse_role(const char *text, char *role);
int parse_mode(const char *text, char *mode);
int parse_weapon(const char *text, char *weapon);
WeaponSpec weapon_stats(const char *name);
int split_tokens(char *line, char out[][MAX_TOKEN], int max_tokens);

void game_init(Game *game, int capacity, const char *mode);
Fighter *game_find(Game *game, int ident);
int game_insert(Game *game, int ident, const char *role, int hp, int ammo, int power);
int game_remove(Game *game, int ident);
int game_count(const Game *game);
int game_role_count(const Game *game, const char *role);

void history_clear(History *history);
void history_push(History *history, const Game *game, const char *label);
int history_undo(History *history, Game *game, char *label, int label_size);

int query_living(const Game *game, const Fighter *rows[], int cap);
int query_filtered(const Game *game, const char *role, const Fighter *rows[], int cap);
void query_role_counts(const Game *game, int *cowboys, int *outlaws, int *civilians);
int query_total_hp(const Game *game);

int rank_collect(const Game *game, int limit, const char *role, const Fighter *rows[], int cap);
void rank_render(const Game *game, int limit, const char *role, char *out, int cap);

int analytics_average_hp(const Game *game);
int analytics_top_score(const Game *game);
void analytics_stats(const Game *game, char *out, int cap);

void cmd_add(Game *game, History *history, char tokens[][MAX_TOKEN], int count, char *out);
void cmd_train(Game *game, History *history, char tokens[][MAX_TOKEN], int count, char *out);
void cmd_shoot(Game *game, History *history, char tokens[][MAX_TOKEN], int count, char *out);

#endif
