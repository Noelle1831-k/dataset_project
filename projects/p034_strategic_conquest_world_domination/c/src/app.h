#ifndef APP_H
#define APP_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define REGION_COUNT 7
#define OWNER_COUNT 3
#define MAX_NEIGHBORS 4
#define MAX_HISTORY 40
#define NAME_LEN 24
#define OWNER_LEN 8
#define TERRAIN_LEN 16
#define RESULT_LEN 16
#define LINE_LEN 256
#define TOKEN_LIMIT 12

typedef struct {
    int id;
    char name[NAME_LEN];
    char terrain[TERRAIN_LEN];
    char owner[OWNER_LEN];
    int troops;
    int defense;
    int income;
    int neighbors[MAX_NEIGHBORS];
    int neighbor_count;
} Region;

typedef struct {
    char name[OWNER_LEN];
    int gold;
    int territories;
    int troops;
    int income;
} Faction;

typedef struct {
    int scenario;
    int turn;
    int max_turns;
    Region regions[REGION_COUNT];
    Faction factions[OWNER_COUNT];
} Game;

typedef struct {
    Game states[MAX_HISTORY];
    int size;
} History;

typedef struct {
    int from;
    int to;
    char result[RESULT_LEN];
    char owner[OWNER_LEN];
    int troops;
    int attacker;
    int turn;
    char previous[OWNER_LEN];
} MarchResult;

typedef struct {
    int valid;
    char owner[OWNER_LEN];
    int gold;
    int territories;
    int troops;
    int income;
    int defense;
    int score;
} OwnerTotals;

typedef struct {
    int found;
    int priority;
    int source_id;
    int target_id;
} AiChoice;

int split_tokens(char *line, char **tokens, int max_tokens);
int parse_int(const char *text, int *value);
int arg_count(int count, int expected);
int owner_exists(const char *name);
int valid_limit(const char *text, int low, int high, int *value);
void csv_ids(char *out, size_t capacity, const int *values, int count);

int terrain_bonus(const char *name);
void init_game(Game *game, int scenario);
Region *find_region(Game *game, int region_id);
Faction *get_faction(Game *game, const char *name);
void recount(Game *game);

bool battle(Game *game, Region *source, Region *target, int sent, char *previous_owner);
void march_text(char *out, size_t capacity, const char *prefix, const MarchResult *payload);
const char *do_march(Game *game, int source_id, int target_id, int sent, MarchResult *out);
const char *do_recruit(Game *game, int territory_id, int amount, int *new_troops, int *gold);
const char *do_fortify(Game *game, int territory_id, int points, int *new_defense, int *gold);
AiChoice choose_ai_move(Game *game, const char *owner);
int ai_phase(Game *game, char lines[][LINE_LEN], int max_lines);
const char *do_step(Game *game, int *gained, char lines[][LINE_LEN], int max_lines, int *actions);

void history_init(History *history);
void history_clear(History *history);
void history_push(History *history, const Game *game);
int history_undo(History *history, Game *restored);
int history_discard(History *history);
int history_size(const History *history);

void territory_line(char *out, size_t capacity, const Region *region);
void faction_line(char *out, size_t capacity, const Faction *faction);
int report_state(Game *game, const char *owner, char lines[][LINE_LEN], int max_lines);
int report_territory(Game *game, int region_id, char lines[][LINE_LEN], int max_lines);
int report_owner(Game *game, const char *owner, char lines[][LINE_LEN], int max_lines);
int report_adjacent(Game *game, int region_id, char lines[][LINE_LEN], int max_lines);
int shortest_path(Game *game, int start_id, int end_id, int *route);
int report_path(char *out, size_t capacity, Game *game, int start_id, int end_id);

int owner_totals(Game *game, const char *owner, OwnerTotals *out);
int ranked_owners(Game *game, OwnerTotals *rows);
int ranking_lines(Game *game, int limit, char lines[][LINE_LEN], int max_lines);
int score_line(char *out, size_t capacity, Game *game, const char *owner);

int median(int *values, int count);
void global_stats(char *out, size_t capacity, Game *game);
void evaluation_line(char *out, size_t capacity, Game *game, const char *owner);

int dispatch(int argc, char **argv, Game *game, int *initialized, History *history,
             char lines[][LINE_LEN], int max_lines, int *done);

#endif
