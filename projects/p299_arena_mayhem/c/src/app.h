#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FIGHTERS 128
#define MAX_HP 100
#define MAX_ARMOR 50
#define START_HP 100
#define HISTORY_LIMIT 64
#define MAX_UNDO 16
#define MAX_TOKENS 10
#define TOKEN_LEN 20
#define MAX_LINE 4096
#define RESULT_LINES 2

typedef struct {
    char id[9];
    int x;
    int y;
    int hp;
    int armor;
    int kills;
    int alive;
    char weapon[8];
} Fighter;

typedef struct {
    int width;
    int height;
    int tick;
    int moves;
    int attacks;
    int pickups;
    int damage;
    int kills;
    int count;
    Fighter fighters[MAX_FIGHTERS];
} Snapshot;

typedef struct {
    int ready;
    int width;
    int height;
    int tick;
    int moves;
    int attacks;
    int pickups;
    int damage;
    int kills;
    int count;
    Fighter fighters[MAX_FIGHTERS];
} Arena;

typedef struct {
    Snapshot *items[HISTORY_LIMIT];
    int depth;
} History;

typedef struct {
    char items[MAX_TOKENS][TOKEN_LEN];
    int count;
} Tokens;

typedef struct {
    char lines[RESULT_LINES][MAX_LINE];
    int count;
} Result;

int weapon_range(const char *name);
int weapon_damage(const char *name);
int is_weapon_name(const char *name);
int manhattan(int x1, int y1, int x2, int y2);

void arena_init(Arena *arena);
void arena_reset(Arena *arena, int width, int height);
Fighter *arena_find(Arena *arena, const char *fid);
int arena_alive_count(const Arena *arena);
int arena_sum_hp(const Arena *arena);
int arena_sum_armor(const Arena *arena);
void arena_add(Arena *arena, const char *fid, int x, int y);
void arena_snapshot(const Arena *arena, Snapshot *snap);
void arena_restore(Arena *arena, const Snapshot *snap);

void history_init(History *history);
void history_clear(History *history);
void history_push(History *history, const Arena *arena);
int history_undo(History *history, Arena *arena, int n);

int split_tokens(const char *line, Tokens *tokens);
const char *parse_int_strict(const char *tok, int *value);
const char *parse_bounded(const char *tok, int low, int high, int *value);
const char *parse_uint(const char *tok, int *value);
const char *parse_id(const char *tok, char *out);
const char *require_arity(const Tokens *tokens, int expected);
void append_text(char *buf, size_t cap, int *len, const char *text);
void append_int(char *buf, size_t cap, int *len, int value);
int result_error(Result *res, const char *code);

int do_add(Arena *arena, History *history, const Tokens *args, Result *res);
int do_move(Arena *arena, History *history, const Tokens *args, Result *res);
int do_attack(Arena *arena, History *history, const Tokens *args, Result *res);
int do_pickup(Arena *arena, History *history, const Tokens *args, Result *res);
int do_undo(Arena *arena, History *history, const Tokens *args, Result *res);
int do_query(Arena *arena, const Tokens *args, Result *res);
int do_stats(const Arena *arena, Result *res);

int rank_compare_ptr(const void *pa, const void *pb);
const char *weapon_leader(const Arena *arena);

#endif
