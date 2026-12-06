#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENEMIES 200
#define AMMO_CAP 30
#define START_AMMO 10
#define HISTORY_DEPTH 64
#define MAX_TOKENS 16
#define MAX_TOKEN 48
#define ID_LIMIT 16

typedef struct Enemy {
    char eid[ID_LIMIT + 1];
    char kind[8];
    int hp;
    int bounty;
    int dist;
    int speed;
} Enemy;

typedef struct GameState {
    int initialized;
    int tick;
    int arena;
    int init_radius;
    int shrink_interval;
    int shrink_amount;
    int max_hp;
    int hp;
    int ammo;
    int score;
    int kills;
    int combo;
    int best_combo;
    int shots;
    int hits;
    int alive;
    int count;
    Enemy enemies[MAX_ENEMIES];
} GameState;

typedef struct History {
    GameState slots[HISTORY_DEPTH];
    int depth;
} History;

extern const char *KIND_NAMES[4];
extern char g_error[24];

void set_error(const char *code);
const char *get_error(void);

int tokenize_line(const char *line, char tokens[MAX_TOKENS][MAX_TOKEN], int max_tokens);
int parse_int(const char *text, int low, int high, const char *code, int *out);
int parse_id(const char *text, char *out);
int parse_kind(const char *text, char *out);
int is_known_verb(const char *verb);

void state_reset(GameState *state, int radius, int interval, int amount, int player_hp);
void state_default(GameState *state);
Enemy *state_find(GameState *state, const char *eid);
Enemy *state_add(GameState *state, const Enemy *enemy);
int state_drop(GameState *state, const char *eid);
int state_count(const GameState *state);
void state_clone(const GameState *src, GameState *dst);

void guard_init(const GameState *state);
void guard_alive(const GameState *state);
int cmd_init(GameState *state, char *args[], int argc);
int cmd_spawn(GameState *state, char *args[], int argc);
int cmd_attack(GameState *state, char *args[], int argc);
int cmd_tick(GameState *state, char *args[], int argc);
int is_mutating(const char *verb);

void history_clear(History *history);
void history_record(History *history, const GameState *state);
void history_drop_last(History *history);
int history_undo(History *history, GameState *out);
void print_undo(const GameState *state);

int cmd_list(GameState *state, char *args[], int argc);
void cmd_stats(GameState *state, char *args[], int argc);

int compare_enemies(const Enemy *left, const Enemy *right);
void rank_enemies(const Enemy *items, int count, Enemy *out);
const Enemy *best_enemy(const Enemy *items, int count);
void top_ids(const Enemy *items, int count, int k, char *out, size_t size);
int top_bounty(const Enemy *items, int count);
int total_hp(const Enemy *items, int count);
int mean_hp(const Enemy *items, int count);
int median_hp(const Enemy *items, int count);

#endif
