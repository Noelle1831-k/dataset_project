#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SECTOR_COUNT 5
#define MAX_HISTORY 200
#define MAX_GOLD 1000000
#define MAX_SUPPLY 1000000
#define MAX_ENEMY 999

typedef struct Sector {
    int id;
    int enemy;
    int own;
} Sector;

typedef struct Snapshot {
    int gold;
    int supply;
    int turn;
    int reserve;
    Sector sectors[SECTOR_COUNT];
} Snapshot;

typedef struct World {
    bool initialized;
    int gold;
    int supply;
    int turn;
    int turn_limit;
    int reserve;
    Sector sectors[SECTOR_COUNT];
    Snapshot history[MAX_HISTORY];
    int hist_count;
} World;

int tokenize_line(char *line, char *out[], int max_tokens);
bool parse_int(const char *text, int *out);
bool parse_args(char *tokens[], int ntok, int count, int out[]);
bool in_range(int value, int low, int high);
int clamp_int(int value, int low, int high);

void store_init(World *world);
void store_reset(World *world, int gold, int supply, int turn_limit);
Sector *sector_at(World *world, int sid);
int total_own(const World *world);
int total_enemy(const World *world);
int controlled_count(const World *world);
const char *status_of(const Sector *sec);
int power_of(const Sector *sec);
int threat_of(const Sector *sec);

Snapshot history_capture(const World *world);
void history_apply(World *world, const Snapshot *snap);
int history_record(World *world);
bool history_undo(World *world, int *depth, int *turn);

void cmd_recruit(World *world, int n);
void cmd_deploy(World *world, int sid, int troops);
void resolve_sector(Sector *sec);
void apply_upkeep(World *world);
void cmd_step(World *world);

void print_state(const World *world);
void print_sector(const World *world, int sid);
void print_top(const World *world, int k);
void print_query(World *world, const char *kind, int value);
void print_stats(const World *world);

#endif
