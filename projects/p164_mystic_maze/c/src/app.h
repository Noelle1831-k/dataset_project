#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAMBERS 64
#define MAX_HEROES 8
#define MAX_HISTORY 64
#define ITEM_COUNT 3
#define INT_CAP 1000000000
#define MAX_TOKENS 10
#define TOKEN_LEN 64

typedef struct {
    int id;
    int atk;
    int def;
    int hp;
    int maxhp;
    int pos;
    int score;
    int alive;
    int bag[ITEM_COUNT];
} Hero;

typedef struct {
    int danger;
    int loot;
    int item;
    int cleared;
} Chamber;

typedef struct {
    bool inited;
    int n;
    Chamber chambers[MAX_CHAMBERS];
    Hero heroes[MAX_HEROES];
    int hero_count;
    int loot_total;
    int moves;
} GameState;

typedef struct {
    GameState slots[MAX_HISTORY];
    int count;
} History;

typedef struct {
    int argc;
    char argv[MAX_TOKENS][TOKEN_LEN];
} Command;

void split_tokens(const char *line, Command *cmd);
bool parse_command(Command *cmd);
bool parse_integer(const char *text, int *value);
bool arity_ok(const Command *cmd, int expected);
const char *arg_at(const Command *cmd, int index);
bool item_lookup(const char *text, int *slot);
const char *item_label(int slot);

void init_state(GameState *state);
bool init_maze(GameState *state, int n);
Hero *find_hero(GameState *state, int hero_id);
bool add_hero(GameState *state, int hero_id, int atk, int def, int hp);
int clamp_position(const GameState *state, int pos);
int count_cleared(const GameState *state);
int living_hp(const GameState *state);

void push_history(History *hist, const GameState *state);
int rollback(History *hist, GameState *state, int count);

int chamber_at(const GameState *state, int pos);
int trap_damage(const GameState *state, int pos, int def);
int danger_sum(const GameState *state);
int median_danger(const GameState *state);
int alive_count(const GameState *state);
int top_hero_id(const GameState *state);

int order_heroes(const GameState *state, const Hero *out[]);
void cmd_rank(const GameState *state, const Command *cmd);

void cmd_init(GameState *state, const Command *cmd);
void cmd_spawn(GameState *state, History *hist, const Command *cmd);
void cmd_move(GameState *state, History *hist, const Command *cmd);
void cmd_fight(GameState *state, History *hist, const Command *cmd);
void cmd_use(GameState *state, History *hist, const Command *cmd);
void cmd_stats(const GameState *state, const Command *cmd);

void cmd_undo(GameState *state, History *hist, const Command *cmd);
void dispatch(GameState *state, History *hist, const Command *cmd);

#endif
