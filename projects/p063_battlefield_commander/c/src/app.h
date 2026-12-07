#ifndef BATTLEFIELD_APP_H
#define BATTLEFIELD_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SECTOR_COUNT 9
#define MAX_UNITS 128
#define MAX_HISTORY 128
#define ID_CAP 17
#define OUT_CAP 32768

typedef struct {
    char id[ID_CAP];
    char kind[4];
    int attack;
    int defense;
    int troops;
    int sector;
    bool active;
} Unit;

typedef struct {
    bool initialized;
    long long gold;
    long long supply;
    int morale;
    int turn;
    int battles;
    int wins;
    int losses;
    Unit units[MAX_UNITS];
    int unit_count;
} Snapshot;

typedef struct {
    bool initialized;
    long long gold;
    long long supply;
    int morale;
    int turn;
    int battles;
    int wins;
    int losses;
    Unit units[MAX_UNITS];
    int unit_count;
    Snapshot history[MAX_HISTORY];
    int history_count;
} GameState;

void app_fail(char *out, const char *code);
void append_str(char *out, size_t cap, size_t *used, const char *text);
void append_int(char *out, size_t cap, size_t *used, long long value);
int tokenize_line(char *line, char *tokens[], int capacity);
bool parse_integer(const char *token, long long low, long long high, long long *out);
bool parse_id(const char *token);
bool parse_kind(const char *token);
bool parse_sector(const char *token, int *out);

void new_state(GameState *state);
const char *terrain_of(int sector);
int terrain_factor(int sector, const char *kind);
Unit *find_unit(GameState *state, const char *unit_id);
bool unit_is_active(const Unit *unit);
long long unit_power(const Unit *unit);
long long army_power(GameState *state, int sector);

void push_snapshot(GameState *state);
void undo_state(GameState *state, int count, char *out, size_t cap);

void init_game(GameState *state, int argc, char *args[], char *out, size_t cap);
void recruit(GameState *state, int argc, char *args[], char *out, size_t cap);
void move_unit(GameState *state, int argc, char *args[], char *out, size_t cap);
void engage(GameState *state, int argc, char *args[], char *out, size_t cap);

void query_unit_line(const Unit *unit, char *out, size_t cap, size_t *used);
void run_query(GameState *state, int argc, char *args[], char *out, size_t cap);
void run_top(GameState *state, int argc, char *args[], char *out, size_t cap);
void run_stats(GameState *state, int argc, char *args[], char *out, size_t cap);
void dispatch(GameState *state, int argc, char *tokens[], char *out, size_t cap);

#endif
