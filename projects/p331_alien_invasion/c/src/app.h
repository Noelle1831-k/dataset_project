#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ALIENS 50
#define MAX_SNAPSHOTS 32
#define TOKEN_COUNT 12
#define TOKEN_SIZE 64
#define OUTPUT_SIZE 8192

typedef struct {
    char ident[17];
    int lane;
    int distance;
    int hp;
    int threat;
    int speed;
} Alien;

typedef struct {
    bool initialized;
    int base;
    int energy;
    int ammo;
    int capacity;
    Alien aliens[MAX_ALIENS];
    int active;
    int kills;
    int breaches;
    int score;
    bool over;
} Game;

typedef struct {
    int base;
    int energy;
    int ammo;
    int capacity;
    Alien aliens[MAX_ALIENS];
    int active;
    int kills;
    int breaches;
    int score;
    bool over;
} Snapshot;

typedef struct {
    int count;
    Snapshot items[MAX_SNAPSHOTS];
} UndoStack;

int split_line(char *line, char tokens[][TOKEN_SIZE], int max_tokens);
bool parse_integer(const char *token, int low, int high, int *out);
bool parse_power(const char *token, int *out);
bool valid_id(const char *token);
void uppercase_copy(const char *source, char *dest, size_t size);
bool exact_count(int count, int expected);

void game_default(Game *game);
void game_reset(Game *game, int energy, int ammo, int capacity);
int game_find_index(const Game *game, const char *ident);
bool game_add(Game *game, const Alien *alien);
bool game_remove(Game *game, const char *ident);
int active_count(const Game *game);
int lane_count(const Game *game, int lane, const Alien **out);

bool initialize_cmd(Game *game, char tokens[][TOKEN_SIZE], int count,
                    char *out, size_t out_size);
bool deploy_cmd(Game *game, char tokens[][TOKEN_SIZE], int count,
                char *out, size_t out_size);
bool fire_cmd(Game *game, char tokens[][TOKEN_SIZE], int count,
              char *out, size_t out_size);
bool advance_cmd(Game *game, char tokens[][TOKEN_SIZE], int count,
                 char *out, size_t out_size);

void stack_init(UndoStack *stack);
void stack_clear(UndoStack *stack);
void stack_capture(const Game *game, Snapshot *snapshot);
void stack_push(UndoStack *stack, const Snapshot *snapshot);
bool stack_undo(UndoStack *stack, Game *game);
int stack_depth(const UndoStack *stack);
bool undo_cmd(UndoStack *stack, Game *game, char *out, size_t out_size);

int order_by_id(const Game *game, const Alien **out);
int rank_top(const Game *game, int limit, const Alien **out);
int threat_band(const Alien *alien);
int highest_threat(const Game *game);

void query_cmd(const Game *game, char tokens[][TOKEN_SIZE], int count,
               char *out, size_t out_size);

int mean_distance(const Game *game);
int median_distance(const Game *game);
void build_stats(const Game *game, char *out, size_t out_size);

#endif
