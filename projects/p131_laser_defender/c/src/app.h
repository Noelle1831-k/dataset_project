#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTITIES 64
#define MAX_HISTORY 64
#define SHIELD_CAP 50
#define LASER_CAP 10
#define MAX_COORD 100
#define MAX_STEP 5
#define MAX_TOKEN 48
#define MAX_TOKENS 8
#define MAX_ID 12

typedef struct {
    char id[MAX_ID + 1];
    char kind;
    int x;
    int y;
    int hp;
    int max_hp;
    int threat;
} Entity;

typedef struct {
    int hull;
    int max_hull;
    int energy;
    int max_energy;
    int shield;
    int laser;
    int x;
    int y;
} Ship;

typedef struct {
    Ship ship;
    Entity entities[MAX_ENTITIES];
    int entity_count;
    int tick;
    int score;
    int kills;
    int damage;
} Snapshot;

typedef struct {
    Ship ship;
    Entity entities[MAX_ENTITIES];
    int entity_count;
    int tick;
    int score;
    int kills;
    int damage;
    Snapshot history[MAX_HISTORY];
    int history_count;
} GameState;

typedef struct {
    int ok;
    char err[16];
    int damage;
    int hp;
    int killed;
} FireResult;

typedef struct {
    int ok;
    char err[16];
    int collected;
    char collected_id[MAX_ID + 1];
    int x;
    int y;
} MoveResult;

typedef struct {
    int total;
    int average;
    int median;
    int high;
    int maximum;
} ThreatSummary;

int parser_tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
int parser_parse_bounded(const char *text, int low, int high, int *value);
int parser_parse_id(const char *text, char *value);
int parser_parse_kind(const char *text, char *value);
int parser_parse_coord(const char *text, int *value);
int parser_parse_step(const char *text, int *value);

void store_make_state(GameState *state, int hull, int energy, int shield_value, int laser);
int store_find_index(const GameState *state, const char *entity_id);
Entity *store_find_at(GameState *state, int x_value, int y_value);
int store_add_entity(GameState *state, char kind, const char *entity_id,
                     int x_value, int y_value, int hp, int threat);
int store_remove_index(GameState *state, int index);
int store_count_kind(const GameState *state, char kind);
int store_ship_down(const GameState *state);

void history_capture(const GameState *state, Snapshot *snapshot);
void history_push(GameState *state);
int history_depth(const GameState *state);
const char *history_undo(GameState *state, int amount);

void mutations_init_game(GameState *state, int hull, int energy, int shield_value, int laser);
const char *mutations_spawn(GameState *state, char kind, const char *entity_id,
                            int x_value, int y_value, int hp, int threat);
int mutations_fire(GameState *state, const char *entity_id, int power, FireResult *result);
int mutations_move(GameState *state, int dx, int dy, MoveResult *result);
const char *mutations_raise_shield(GameState *state, int amount);

int ranking_chebyshev(int x1, int y1, int x2, int y2);
void ranking_top_enemies(const GameState *state, Entity *selected, int *count, int limit);
int ranking_nearest_enemy(const GameState *state);
ThreatSummary ranking_threat_summary(const GameState *state);

void analytics_print_state(const GameState *state);
void analytics_print_stats(const GameState *state);

void query_state(const GameState *state);
void query_list(const GameState *state);
void query_rank(const GameState *state);
void query_near(const GameState *state, int x_value, int y_value, int radius);
void query_stats(const GameState *state);

#endif
