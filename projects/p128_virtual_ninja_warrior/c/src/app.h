#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENEMIES 16
#define MAX_HISTORY 64
#define MAX_TOKENS 8
#define TOKEN_LEN 64
#define LINE_LEN 192

typedef struct {
    int id;
    int hp;
    int max_hp;
    int armor;
    int threat;
    int alive;
} Enemy;

typedef struct {
    int level;
    int energy;
    int max_energy;
    int stealth;
    int position;
    int score;
    int tick;
    int defeated;
    int down;
    Enemy enemies[MAX_ENEMIES];
    int enemy_count;
} Snapshot;

typedef struct {
    int level;
    int energy;
    int max_energy;
    int stealth;
    int position;
    int score;
    int tick;
    int defeated;
    int down;
    Enemy enemies[MAX_ENEMIES];
    int enemy_count;
    Snapshot history[MAX_HISTORY];
    int history_count;
} GameState;

typedef struct {
    int alive;
    int threat_total;
    int avg_hp;
    int max_threat;
} Summary;

typedef struct {
    char tokens[MAX_TOKENS][TOKEN_LEN];
    int count;
} Tokens;

typedef struct {
    char lines[MAX_ENEMIES + 4][LINE_LEN];
    int count;
} LineBuf;

void tokens_init(Tokens *tokens);
void tokenize_line(const char *line, Tokens *tokens);
bool parse_int(const char *text, int *value);
bool in_range(int value, int low, int high);

void lb_push(LineBuf *buf, const char *text);

GameState new_state(void);
void state_reset(GameState *state, int level, int energy, int stealth);
int rooms_for(int level);
void generate_enemies(GameState *state, int level);
Enemy *find_enemy(GameState *state, int enemy_id);
void collect_alive(const GameState *state, Enemy *out, int *count);
void make_snapshot(const GameState *state, Snapshot *snap);
int weapon_damage(const char *name);

void engage(GameState *state, int enemy_id, const char *weapon, LineBuf *out);
void move_step(GameState *state, int steps, LineBuf *out);

void record_history(GameState *state);
int history_depth(const GameState *state);
bool undo_state(GameState *state, int *tick_out);
void clear_history(GameState *state);

int comes_after(const Enemy *left, const Enemy *right);
void rank_enemies(const Enemy *items, int count, Enemy *out);
int top_k(GameState *state, int k, Enemy *out);

void query_dispatch(GameState *state, const Tokens *tokens, LineBuf *out);

Summary summarize(const GameState *state);
void stats_line(const GameState *state, char *out, size_t cap);
void state_line(const GameState *state, char *out, size_t cap);

#endif
