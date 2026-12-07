#ifndef P109_APP_H
#define P109_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 8
#define MAX_TOKEN_LEN 32
#define MAX_SHIPS 256
#define MAX_COLONIES 6
#define MAX_UNDO 512
#define OUT_CAP 32768

typedef struct {
    int id;
    const char *name;
    int dist;
    int def;
    int yield;
} Planet;

typedef struct {
    const char *name;
    int cost;
    int hull;
    int power;
} ShipClass;

typedef struct {
    const char *name;
    int cost;
    int bonus;
} Tech;

typedef struct {
    int id;
    int cls;
    int hull;
} Ship;

typedef struct {
    int pid;
    int sid;
    int pop;
} Colony;

typedef struct {
    long long credits;
    long long fuel;
    int tick;
    int tech[4];
    Ship ships[MAX_SHIPS];
    int ship_count;
    Colony colonies[MAX_COLONIES];
    int colony_count;
} Snapshot;

typedef struct {
    bool ready;
    long long credits;
    long long fuel;
    int tick;
    int tech[4];
    Ship ships[MAX_SHIPS];
    int ship_count;
    Colony colonies[MAX_COLONIES];
    int colony_count;
    Snapshot *past;
    int past_count;
    int past_cap;
} Game;

void reset_game(Game *game, long long credits, long long fuel);
int tech_level(const Game *game, int tid);
int ship_power(const Game *game, const Ship *ship);
long long colony_income(const Colony *colony);
long long total_income(const Game *game);
long long total_pop(const Game *game);
long long total_power(const Game *game);
const Planet *planet_table(void);
int planet_count(void);
const ShipClass *ship_table(void);
const Tech *tech_table(void);
const Planet *find_planet(int pid);
Ship *find_ship(Game *game, int sid);
Colony *find_colony(Game *game, int pid);
void take_snapshot(const Game *game, Snapshot *snap);
void restore_snapshot(Game *game, const Snapshot *snap);

int tokenize_line(const char *line, char tokens[][MAX_TOKEN_LEN], int max_tokens);
void to_upper(char *text);
bool parse_int(const char *token, int low, int high, int *out);
int class_index(const char *token);

void push_history(Game *game);
void cmd_undo(Game *game, char *out, size_t cap);

void cmd_build(Game *game, char tokens[][MAX_TOKEN_LEN], int count, char *out, size_t cap);
void cmd_research(Game *game, char tokens[][MAX_TOKEN_LEN], int count, char *out, size_t cap);
void cmd_colony(Game *game, char tokens[][MAX_TOKEN_LEN], int count, char *out, size_t cap);
void cmd_raid(Game *game, char tokens[][MAX_TOKEN_LEN], int count, char *out, size_t cap);

void rank_ships(const Game *game, const Ship *input, int count, Ship *out);
int top_ships(const Game *game, const Ship *input, int count, int limit, Ship *out);
void rank_colonies(const Colony *input, int count, Colony *out);
void tech_rows(const Game *game, int rows[3][4]);

void cmd_query(Game *game, char tokens[][MAX_TOKEN_LEN], int count, char *out, size_t cap);
long long empire_score(const Game *game);
int peak_power(const Game *game);
void stats_line(const Game *game, char *out, size_t cap);

#endif
