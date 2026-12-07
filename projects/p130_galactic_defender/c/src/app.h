#ifndef GALACTIC_DEFENDER_APP_H
#define GALACTIC_DEFENDER_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLANETS 16
#define MAX_SHIPS 512
#define HISTORY_LIMIT 64
#define MAX_TOKENS 16
#define MESSAGE_SIZE 32768

typedef struct {
    int id;
    int planet;
    int attack;
    int hull;
    int fuel;
    int kills;
    int alive;
} Ship;

typedef struct {
    int initialized;
    int planet_count;
    int ship_count;
    Ship ships[MAX_SHIPS];
} GameState;

typedef struct {
    int count;
    GameState snapshots[HISTORY_LIMIT];
} History;

typedef struct {
    int ok;
    char message[MESSAGE_SIZE];
} OpResult;

typedef struct {
    int id;
    int planet;
    int kills;
    int attack;
    int hull;
    int score;
} RankItem;

typedef struct {
    int ships;
    int alive;
    int total_attack;
    int total_hull;
    int total_fuel;
    int kills;
    int mean_attack;
    int median_attack;
    int best_planet;
    int best_score;
} Analytics;

int parser_tokenize(char *line, char *tokens[], int capacity);
void parser_upper(char *token);
int parser_parse_int(const char *token, int *value);
int parser_parse_bounded(const char *token, int low, int high, int *value);
int parser_known_command(const char *name);

void store_create(GameState *state, int planets);
int store_capacity(const GameState *state);
int store_planet_value(int planet, int planet_count);
Ship *store_find(GameState *state, int ship_id);
const Ship *store_find_const(const GameState *state, int ship_id);
int store_alive_count(const GameState *state);
void store_add_ship(GameState *state, const Ship *ship);
int store_ship_ids_at(const GameState *state, int planet, int *ids, int capacity);

void history_reset(History *history);
void history_record(History *history, const GameState *state);
int history_undo(History *history, int steps, GameState *restored);

OpResult op_deploy(GameState *state, History *history, char *args[], int argc);
OpResult op_move(GameState *state, History *history, char *args[], int argc);
OpResult op_engage(GameState *state, History *history, char *args[], int argc);

OpResult handle_query(GameState *state, char *args[], int argc);
OpResult query_ship(const GameState *state, char *args[], int argc);
OpResult query_planet(const GameState *state, char *args[], int argc);
OpResult query_top(const GameState *state, char *args[], int argc);
OpResult query_stats(const GameState *state, char *args[], int argc);

int ship_score(const Ship *ship);
int ranking_build(const GameState *state, RankItem *entries, int capacity);
int median_attack(const int *values, int count);
Analytics compute_stats(const GameState *state);

#endif
