#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_UNITS 512
#define MAX_TOKEN 32
#define MAX_TOKENS 8
#define HISTORY_LIMIT 256
#define MAX_LINE 1024

typedef struct {
    char text[MAX_TOKENS][MAX_TOKEN];
    int count;
} Tokens;

typedef struct {
    char uid[24];
    char team;
    int hp;
    int max_hp;
    int atk;
    int kills;
    bool alive;
} Unit;

typedef struct {
    Unit units[MAX_UNITS];
    int count;
    int damage_total;
    int capacity;
} Snapshot;

typedef struct {
    int capacity;
    Unit units[MAX_UNITS];
    int count;
    int damage_total;
    bool initialized;
} Arena;

typedef struct {
    Snapshot *slots;
    int limit;
    int head;
    int depth;
} History;

int parse_line(const char *line, Tokens *tokens);
bool parse_int(const char *text, long *out);
bool parse_ranged(const char *text, int low, int high, int *out);
char parse_team(const char *text);
bool valid_id(const char *text);
void to_upper(char *dst, const char *src);

void arena_reset(Arena *arena, int capacity);
Unit *find_unit(Arena *arena, const char *uid);
bool is_alive(const Unit *unit);
bool insert_unit(Arena *arena, const Unit *unit);
void take_snapshot(const Arena *arena, Snapshot *snap);
void apply_snapshot(Arena *arena, const Snapshot *snap);
void cmd_init(Arena *arena, History *history, const Tokens *tokens);

void history_init(History *history);
void history_record(History *history, const Arena *arena);
int history_depth(const History *history);
void history_clear(History *history);
int history_undo(History *history, Arena *arena, int count);
void cmd_undo(Arena *arena, History *history, const Tokens *tokens);

int damage_of(const Unit *unit);
Unit *pick_target(Arena *arena, const Unit *attacker);
int apply_attack(Arena *arena, Unit *attacker, Unit *target);
void cmd_add(Arena *arena, History *history, const Tokens *tokens);
void cmd_act(Arena *arena, History *history, const Tokens *tokens);
void cmd_step(Arena *arena, History *history, const Tokens *tokens);

void cmd_list(Arena *arena, const Tokens *tokens);
void cmd_state(Arena *arena, const Tokens *tokens);

int rank_before(const Unit *left, const Unit *right);
void cmd_rank(Arena *arena, const Tokens *tokens);

int mean_hp(const Unit **units, int count);
int median_hp(const Unit **units, int count);
const Unit *top_killer(const Arena *arena);
void team_line(const Arena *arena, char team);
void cmd_stats(Arena *arena, const Tokens *tokens);

#endif
