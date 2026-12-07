#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#define MAX_FIGHTERS 128
#define MAX_SNAPSHOTS 48
#define MAX_TOKENS 8
#define MAX_TOKEN 24
#define MAX_ID_LEN 16
#define MAX_WEAPONS 8
#define OUT_SIZE 8192

typedef struct {
    char fid[MAX_TOKEN];
    long long hp;
    long long max_hp;
    long long atk;
    long long defense;
    long long energy;
    long long score;
    long long kills;
    int alive;
} Fighter;

typedef struct {
    Fighter fighters[MAX_FIGHTERS];
    int count;
    long long points;
    char unlocked[MAX_WEAPONS][MAX_TOKEN];
    int unlocked_count;
} Snapshot;

typedef struct {
    Fighter fighters[MAX_FIGHTERS];
    int count;
    long long points;
    char unlocked[MAX_WEAPONS][MAX_TOKEN];
    int unlocked_count;
    Snapshot snapshots[MAX_SNAPSHOTS];
    int snap_count;
} World;

Fighter fighter_make(const char *fid, long long hp, long long atk, long long defense);
void fighter_copy(Fighter *dst, const Fighter *src);
void world_reset(World *world);
Fighter *world_find(World *world, const char *fid);
int world_add(World *world, const Fighter *fighter);
int world_owns(const World *world, const char *weapon);
int world_unlock(World *world, const char *weapon);
int weapon_lookup(const char *name, long long *mult, long long *cost, long long *unlock_cost);

int tokenize_line(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
int parse_integer(const char *token, long long *out);
int valid_id(const char *token);
int in_range(long long value, long long low, long long high);
void lowercase_copy(char *dst, const char *src, size_t cap);

int history_push(World *world);
long long history_undo(World *world, long long steps);

void cmd_init(World *world, long long seed, long long count, char *out);
void cmd_add(World *world, const char *fid, long long hp, long long atk,
             long long defense, char *out);
void cmd_act(World *world, const char *attacker, const char *target,
             const char *weapon, char *out);
void cmd_step(World *world, long long ticks, char *out);
void cmd_unlock(World *world, const char *weapon, char *out);

void format_state(const Fighter *fighter, char *out);
int query_known_mode(const char *mode);
void cmd_query(World *world, const char *mode, long long low, long long high,
               int has_range, char *out);

void cmd_rank(World *world, long long limit, char *out);
long long best_score(const World *world);

void cmd_stats(World *world, char *out);
long long median_of(long long *values, int count);

int dispatch_line(World *world, char tokens[][MAX_TOKEN], int count, char *out);

#endif
