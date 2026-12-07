#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TARGET_COUNT 8
#define MAX_HISTORY 64
#define MAX_TOKEN 64
#define MAX_TOKENS 8

enum CommandKind {
    CMD_NONE = -1,
    CMD_INIT = 0,
    CMD_BUILD,
    CMD_TRAIN,
    CMD_TICK,
    CMD_RAID,
    CMD_UNDO,
    CMD_QUERY,
    CMD_RANK,
    CMD_STATS,
    CMD_QUIT
};

typedef struct {
    int id;
    char name[24];
    int defense;
    int loot;
    int food;
    int conquered;
} Target;

typedef struct {
    int gold;
    int food;
    int wood;
    int tick;
    int farm;
    int mine;
    int barracks;
    int wall;
    int infantry;
    int archer;
    int cavalry;
    int conquered[TARGET_COUNT];
} Snapshot;

typedef struct {
    int gold;
    int food;
    int wood;
    int tick;
    int farm;
    int mine;
    int barracks;
    int wall;
    int infantry;
    int archer;
    int cavalry;
    Target targets[TARGET_COUNT];
    int initialized;
} Kingdom;

typedef struct {
    Snapshot items[MAX_HISTORY];
    int count;
} History;

/* parser.c */
void trim_line(char *text);
int tokenize_line(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
int is_unsigned_token(const char *token);
int parse_int(const char *token, int low, int high, int *out);
int parse_command(const char *token);
void lower_token(const char *src, char *dst, int cap);

/* store.c */
void kingdom_init(Kingdom *k);
void kingdom_clear(Kingdom *k);
void kingdom_reset(Kingdom *k, int gold, int food, int wood);
int army_total(const Kingdom *k);
int army_cap(const Kingdom *k);
int combat_power(const Kingdom *k);
int wall_defense(const Kingdom *k);
int building_total(const Kingdom *k);
int conquered_total(const Kingdom *k);
Target *find_target(Kingdom *k, int target_id);
int build_index(const char *token);
int unit_index(const char *token);
const char *build_name(int index);
const char *unit_name(int index);
void build_cost(int index, int *gold, int *wood);
void unit_cost(int index, int *gold, int *food);
void kingdom_snapshot(const Kingdom *k, Snapshot *out);
void kingdom_restore(Kingdom *k, const Snapshot *snap);

/* mutations.c */
void mutation_build(Kingdom *k, History *h, int kind, int count);
void mutation_train(Kingdom *k, History *h, int unit, int count);
int remove_units(Kingdom *k, int casualties);
void mutation_tick(Kingdom *k, History *h, int ticks);
void mutation_raid(Kingdom *k, History *h, int target_id);

/* history.c */
void history_clear(History *h);
void history_push(History *h, const Kingdom *k);
int history_depth(const History *h);
int history_undo(History *h, Kingdom *k, int steps);

/* query.c */
void query_resources(Kingdom *k);
void query_army(Kingdom *k);
void query_buildings(Kingdom *k);
void query_state(Kingdom *k);
void query_target(Kingdom *k, int target_id);
void query_dispatch(Kingdom *k, char tokens[][MAX_TOKEN], int count);

/* ranking.c */
int target_score(const Target *target);
int collect_rows(Kingdom *k, Target *rows);
void sort_rows(Target *rows, int n);
void ranking_rank(Kingdom *k, int limit);

/* analytics.c */
int mean_defense(Kingdom *k);
int median_defense(Kingdom *k);
void analytics_stats(Kingdom *k);

#endif
