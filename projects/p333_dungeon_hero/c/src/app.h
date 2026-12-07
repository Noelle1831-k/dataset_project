#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID_LEN 16
#define MAX_TOKEN_LEN 64
#define MAX_TOKENS 24
#define MAX_ROOMS 128
#define MAX_LINKS 16
#define MAX_HISTORY 128
#define OUT_CAP 65536

typedef struct {
    char id[MAX_ID_LEN + 1];
    int depth;
    int ehp;
    int emax;
    int eatk;
    int gold;
    int key;
    int hidden;
    int cleared;
    int nlinks;
    char links[MAX_LINKS][MAX_ID_LEN + 1];
} Room;

typedef struct {
    int maxhp;
    int hp;
    int atk;
    int def;
    int gold;
    int keys;
    int potions;
    int alive;
    char room[MAX_ID_LEN + 1];
} Hero;

typedef struct {
    Hero hero;
    Room rooms[MAX_ROOMS];
    int nrooms;
} Snapshot;

typedef struct {
    Hero hero;
    int has_hero;
    Room rooms[MAX_ROOMS];
    int nrooms;
    Snapshot *history;
    int hstart;
    int nhistory;
} State;

int split_tokens(const char *line, char tokens[][MAX_TOKEN_LEN], int max_tokens);
void upper_copy(const char *src, char *dst, size_t cap);
int parse_int(const char *text, int *out);
int in_range(const char *text, int low, int high, int *out);
int valid_id(const char *text);

void state_init(State *state);
void hero_init(Hero *hero, int maxhp, int atk, int def, int potions);
void state_reset(State *state, int maxhp, int atk, int def, int potions);
Room *find_room(State *state, const char *rid);
int room_exists(State *state, const char *rid);
int room_count(State *state);
void sorted_ids(State *state, char ids[][MAX_ID_LEN + 1], int *count);
int can_add_room(State *state);
void add_room(State *state, const Room *room);
int remove_room(State *state, const char *rid);
int linked(const Room *room, const char *rid);
void link_rooms(State *state, const char *left, const char *right);
int link_capacity_ok(State *state, const char *rid);
void snapshot_state(const State *state, Snapshot *snap);
void restore_state(State *state, const Snapshot *snap);

void history_push(State *state);
int history_undo(State *state, int steps);
int history_depth(const State *state);

void run_room(State *state, char args[][MAX_TOKEN_LEN], int nargs, char *out, size_t cap);
void move_hero(State *state, char args[][MAX_TOKEN_LEN], int nargs, char *out, size_t cap);
void fight(State *state, char args[][MAX_TOKEN_LEN], int nargs, char *out, size_t cap);

void format_room(const Room *room, char *out, size_t cap);
void state_line(const State *state, char *out, size_t cap);
void run_query(State *state, char args[][MAX_TOKEN_LEN], int nargs, char *out, size_t cap);

int score_room(const Room *room);
void ranked_rows(State *state, char ids[][MAX_ID_LEN + 1], int *scores, int *count);
void top_line(State *state, int limit, char *out, size_t cap);

int lower_median(int *values, int count);
void stats_line(State *state, char *out, size_t cap);

#endif
