#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TERRITORIES 200
#define MAX_EMPIRES 64
#define MAX_TROOPS 999
#define NEUTRAL (-1)
#define HISTORY_CAPACITY 512

typedef struct {
    int tid;
    int terrain;
    int owner;
    int troops;
    int income;
    int defense;
    int neighbors[3];
    int neighbor_count;
} Territory;

typedef struct {
    char name[16];
    long long gold;
} Empire;

typedef struct {
    int count;
    int empire_count;
    int tick;
    int troops[MAX_TERRITORIES];
    int owners[MAX_TERRITORIES];
    long long gold[MAX_EMPIRES];
} Snapshot;

typedef struct {
    bool ready;
    int count;
    int tick;
    int empire_count;
    Territory territories[MAX_TERRITORIES];
    Empire empires[MAX_EMPIRES];
    Snapshot history[HISTORY_CAPACITY];
    int history_count;
} Game;

typedef struct {
    int owned;
    int neutral;
    int water;
} Census;

void game_ctor(Game *game);
void game_reset(Game *game, int size);
int find_empire(const Game *game, const char *name);
int create_empire(Game *game, const char *name);
int owned_count(const Game *game, int owner);
int owned_troops(const Game *game, int owner);
int owned_income(const Game *game, int owner);
bool adjacent(const Game *game, int from_tid, int to_tid);

int tokenize(char *line, char *tokens[], int capacity);
bool parse_int(const char *text, int *value);
bool valid_empire_name(const char *text);
const char *terrain_name(int code);
int defense_bonus(int code);
int clamp_int(int value, int low, int high);
void to_upper(char *text);

void history_clear(Game *game);
void history_push(Game *game);
bool history_undo(Game *game, int steps);

void cmd_init(Game *game, char *args[], int argc);
void cmd_claim(Game *game, char *args[], int argc);
void cmd_move(Game *game, char *args[], int argc);
void cmd_tick(Game *game, char *args[], int argc);
void cmd_undo(Game *game, char *args[], int argc);

const char *owner_label(const Game *game, int owner);
Census census(const Game *game);
void cmd_query(Game *game, char *args[], int argc);

void cmd_rank(Game *game, char *args[], int argc);

void terrain_histogram(const Game *game, int counts[5], int troop_sums[5]);
int median_of(int values[], int count);
void cmd_stats(Game *game, char *args[], int argc);

void handle(Game *game, char *tokens[], int count);
void run(void);

#endif
