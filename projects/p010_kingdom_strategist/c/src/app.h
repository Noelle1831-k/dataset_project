#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KINGDOM_COUNT 6
#define UNIT_COUNT 4
#define BUILDING_COUNT 5
#define MAX_HISTORY 64
#define MAX_TOKENS 12

typedef struct {
    char kid[8];
    int gold;
    int food;
    int wood;
    int stone;
    int army[UNIT_COUNT];
    int buildings[BUILDING_COUNT];
    int lands;
    int terrain;
    bool vassal;
} Kingdom;

typedef struct {
    int tick;
    Kingdom kingdoms[KINGDOM_COUNT];
} Snapshot;

typedef struct {
    Kingdom kingdoms[KINGDOM_COUNT];
    int count;
    int tick;
    bool initialized;
    Snapshot history[MAX_HISTORY];
    int history_len;
} App;

typedef struct {
    bool win;
    int lost;
    int defender_lost;
    int lands;
} MarchResult;

typedef struct {
    int mean;
    int median;
    int high;
    int low;
} StatsSummary;

extern const int UNIT_ATK[UNIT_COUNT];
extern const int UNIT_COST[UNIT_COUNT][4];
extern const int BUILD_COST[BUILDING_COUNT][4];
extern const int BUILD_SCORE[BUILDING_COUNT];

int split_tokens(char *line, char **tokens, int max_tokens);
bool parse_int(const char *text, int *value);
int unit_index(const char *name);
int building_index(const char *name);
bool is_quit(char **tokens, int count);

void reset_world(App *app, int gold, int food, int wood, int stone);
Kingdom *kingdom_by_id(App *app, const char *kid);
int army_total(const Kingdom *kingdom);
int building_total(const Kingdom *kingdom);
int resource_total(const Kingdom *kingdom);
int army_points(const Kingdom *kingdom);

int total_buildings(const Kingdom *kingdom);
int unit_capacity(const Kingdom *kingdom);
bool can_afford(const Kingdom *kingdom, const int costs[4], int count);
void pay(Kingdom *kingdom, const int costs[4], int count);
Kingdom *find_target(App *app, const char *kid);
int unit_headcount(const Kingdom *kingdom, int unit);

void snapshot(App *app);
bool undo(App *app);
void clear_history(App *app);
int history_depth(const App *app);

const char *do_build(App *app, int building, int count);
const char *do_train(App *app, int unit, int count);
void do_turn(App *app, int ticks);
const char *do_march(App *app, const char *kid, int unit, int count,
                     MarchResult *outcome);

int score(const Kingdom *kingdom);
int rank_order(App *app, Kingdom **ranked);

int player_army(const App *app, int out[4]);
int score_board(const App *app, int out[KINGDOM_COUNT]);
StatsSummary summary(const App *app);
int stats_lines(const App *app, char *lines[2]);

#endif
