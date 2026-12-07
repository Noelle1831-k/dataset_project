#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTITIES 128
#define MAX_HISTORY 1024
#define MAX_TOKENS 32

typedef struct {
    char id[17];
    char kind;
    int x;
    int y;
    int hp;
    int atk;
    int gold;
    int alive;
} Entity;

typedef struct {
    int inited;
    int width;
    int height;
    int hero_hp;
    int hero_max;
    int hero_atk;
    int pos_x;
    int pos_y;
    int gold;
    int turns;
    int kills;
    Entity entities[MAX_ENTITIES];
    int count;
} Game;

typedef struct {
    Game game;
    Game history[MAX_HISTORY];
    int history_count;
} App;

extern App app;

int split_line(char *line, char *tokens[], int max_tokens);
int parse_int(const char *token, int *value);
int in_range(int value, int low, int high);
int valid_id(const char *token);
void emit_err(const char *code);

void reset_game(Game *game, int width, int height, int hp, int atk);
Entity *find_entity(Game *game, const char *id);
int count_alive(Game *game, char kind);
int sorted_entities(Game *game, char kind, int alive_only, Entity **out);

void push_history(App *state);
void cmd_undo(App *state, char *tokens[], int count);

void cmd_add(App *state, char *tokens[], int count);
void cmd_move(App *state, char *tokens[], int count);
void cmd_attack(App *state, char *tokens[], int count);

long long threat_score(const Entity *entity);
void top_monsters(Game *game, int amount);

void cmd_query(Game *game, char *tokens[], int count);
void cmd_stats(Game *game);

void cmd_init(App *state, char *tokens[], int count);

#endif
