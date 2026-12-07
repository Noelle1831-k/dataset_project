#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENEMIES 256
#define MAX_HISTORY 64
#define MAX_ID 16
#define MAX_TOKENS 8
#define MAX_TOKEN_LEN 64

typedef struct {
    char id[MAX_ID + 1];
    int kind;
    int x;
    int y;
    int hp;
    int bounty;
    bool alive;
} Enemy;

typedef struct {
    bool initialized;
    int level;
    int hp;
    int max_hp;
    int weapon;
    int shield;
    int engine;
    int credits;
    int kills;
    int shots;
    int enemy_count;
    Enemy enemies[MAX_ENEMIES];
} Game;

typedef struct {
    Game snaps[MAX_HISTORY];
    int head;
    int count;
} History;

typedef struct {
    char items[MAX_TOKENS][MAX_TOKEN_LEN];
    int count;
    bool overflow;
} Tokens;

extern const int KIND_WEIGHT[3];
extern const char *const KIND_NAMES[3];

void split_tokens(const char *line, Tokens *tokens);
bool parse_int(const char *tok, int *out);
bool in_range(int value, int lo, int hi);
bool valid_id(const char *tok);
int kind_index(const char *tok);
int module_index(const char *tok);
void print_err(const char *code);

void game_init_empty(Game *game);
int base_hp(int kind, int level);
int base_bounty(int kind, int level);
int setup_level(Game *game, int level);
Enemy *find_enemy(Game *game, const char *eid);
int alive_count(const Game *game);
int threat(const Enemy *enemy);
void take_snapshot(const Game *game, Game *out);
void load_snapshot(Game *game, const Game *snap);

void history_clear(History *history);
int history_depth(const History *history);
void history_record(History *history, const Game *game);
bool history_undo(History *history, Game *game);

void handle_init(Game *game, History *history, const Tokens *tokens);
void handle_spawn(Game *game, History *history, const Tokens *tokens);
void handle_move(Game *game, History *history, const Tokens *tokens);
void handle_fire(Game *game, History *history, const Tokens *tokens);
void handle_upgrade(Game *game, History *history, const Tokens *tokens);
void handle_undo(Game *game, History *history, const Tokens *tokens);
void handle_list(Game *game, const Tokens *tokens);
void handle_state(Game *game, History *history, const Tokens *tokens);
void handle_rank(Game *game, const Tokens *tokens);
void handle_stats(Game *game, const Tokens *tokens);
void dispatch(Game *game, History *history, const Tokens *tokens);

#endif
